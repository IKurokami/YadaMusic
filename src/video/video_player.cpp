// SPDX-License-Identifier: GPL-3.0-only
#include "video/video_player.h"
#include "audio/decoder.h"
#include "audio/stream.h"
#include <mfapi.h>
#include <mfidl.h>
#include <mferror.h>
#include <algorithm>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

namespace pm {
namespace {

constexpr UINT maxVideoDim = 1920;
constexpr uint64_t maxBoxBytes = 8 * 1024 * 1024;
constexpr uint64_t maxSampleBytes = 8 * 1024 * 1024;

inline uint16_t be16(const uint8_t* p) noexcept {
    return (uint16_t(p[0]) << 8) | p[1];
}
inline uint32_t be32(const uint8_t* p) noexcept {
    return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
}
inline uint64_t be64(const uint8_t* p) noexcept {
    return (uint64_t(be32(p)) << 32) | be32(p + 4);
}
inline bool isTag(const uint8_t* p, const char (&tag)[5]) noexcept {
    return p[0] == tag[0] && p[1] == tag[1] && p[2] == tag[2] && p[3] == tag[3];
}

struct BoxView {
    uint8_t type[4]{};
    const uint8_t* body{};
    size_t bodySize{};
    size_t totalSize{};
};

bool nextBox(const uint8_t* data, size_t len, size_t& offset, BoxView& out) {
    if (offset + 8 > len) return false;
    uint64_t size = be32(data + offset);
    size_t hdr = 8;
    std::memcpy(out.type, data + offset + 4, 4);
    if (size == 1) {
        if (offset + 16 > len) return false;
        size = be64(data + offset + 8);
        hdr = 16;
    } else if (size == 0) {
        size = len - offset;
    }
    if (size < hdr || size > len - offset) return false;
    out.body = data + offset + hdr;
    out.bodySize = size_t(size - hdr);
    out.totalSize = size_t(size);
    offset += size_t(size);
    return true;
}

struct SegmentRef {
    uint64_t offset{};
    uint64_t size{};
    double startSec{};
    double endSec{};
};

struct TrackDefaults {
    uint32_t timescale{1};
    uint32_t trackId{1};
    uint32_t width{};
    uint32_t height{};
    uint32_t defaultSampleDuration{};
    uint32_t defaultSampleSize{};
    uint32_t defaultSampleFlags{};
    uint8_t nalLengthSize{4};
    std::vector<uint8_t> spsPpsAnnexB; // 00 00 00 01 + SPS/PPS
    int64_t editMediaTime{};
};

struct FragmentSample {
    uint64_t fileOffset{};
    uint32_t size{};
    double ptsSec{};
    double durSec{};
    bool keyframe{};
};

// Lightweight fragmented ISO BMFF (fMP4 / YouTube DASH) reader backed solely by
// StreamWindow. Avoids MFCreateSourceReaderFromByteStream because Windows'
// legacy MP4 source does not play ftypdash / sidx / moof+mdat streams.
class DashMp4Reader {
    std::shared_ptr<StreamWindow> window;
    uint64_t fileSize{};
    TrackDefaults track;
    std::vector<SegmentRef> segments;
    uint64_t firstMoofOffset{};
    uint64_t nextMoofOffset{};
    size_t segIndex{};
    std::vector<FragmentSample> samples;
    size_t sampleIndex{};
    std::vector<uint8_t> rawSample;
    double durationSec{};
    bool eof{};

    void readExact(uint64_t pos, uint8_t* dest, size_t count) {
        if (pos > fileSize || count > fileSize - pos) throw MediaError{MF_E_INVALID_FILE_FORMAT};
        size_t got = 0;
        while (got < count) {
            auto n = window->read(pos + got, {reinterpret_cast<char*>(dest + got), count - got});
            if (!n) throw MediaError{MF_E_INVALID_FILE_FORMAT};
            got += n;
        }
    }

    bool readBoxHeader(uint64_t pos, uint8_t type[4], uint64_t& headerSize, uint64_t& boxSize) {
        if (pos + 8 > fileSize) return false;
        uint8_t hdr[16]{};
        readExact(pos, hdr, 8);
        uint64_t sz = be32(hdr);
        std::memcpy(type, hdr + 4, 4);
        headerSize = 8;
        if (sz == 1) {
            if (pos + 16 > fileSize) return false;
            readExact(pos + 8, hdr + 8, 8);
            sz = be64(hdr + 8);
            headerSize = 16;
        } else if (sz == 0) {
            sz = fileSize - pos;
        }
        if (sz < headerSize || sz > fileSize - pos) return false;
        boxSize = sz;
        return true;
    }

    void parseAvcC(const uint8_t* p, size_t len) {
        if (len < 7) throw MediaError{MF_E_INVALID_FILE_FORMAT};
        track.nalLengthSize = uint8_t((p[4] & 0x03) + 1);
        track.spsPpsAnnexB.clear();
        size_t pos = 5;
        auto appendNalList = [&](uint8_t count) {
            for (uint8_t i = 0; i < count; ++i) {
                if (pos + 2 > len) return false;
                uint16_t n = be16(p + pos);
                pos += 2;
                if (!n || pos + n > len) return false;
                static constexpr uint8_t startCode[4]{0, 0, 0, 1};
                track.spsPpsAnnexB.insert(track.spsPpsAnnexB.end(), startCode, startCode + 4);
                track.spsPpsAnnexB.insert(track.spsPpsAnnexB.end(), p + pos, p + pos + n);
                pos += n;
            }
            return true;
        };
        uint8_t numSps = uint8_t(p[pos++] & 0x1F);
        if (!appendNalList(numSps) || pos >= len) throw MediaError{MF_E_INVALID_FILE_FORMAT};
        uint8_t numPps = p[pos++];
        if (!appendNalList(numPps) || track.spsPpsAnnexB.empty()) throw MediaError{MF_E_INVALID_FILE_FORMAT};
    }

    void parseStsd(const uint8_t* p, size_t len) {
        if (len < 8) return;
        size_t off = 8; // version+flags + entry_count
        BoxView entry;
        while (nextBox(p, len, off, entry)) {
            if (!isTag(entry.type, "avc1") && !isTag(entry.type, "avc3")) continue;
            if (entry.bodySize < 78) continue;
            track.width = be16(entry.body + 24);
            track.height = be16(entry.body + 26);
            size_t subOff = 78;
            BoxView sub;
            while (nextBox(entry.body, entry.bodySize, subOff, sub)) {
                if (isTag(sub.type, "avcC")) {
                    parseAvcC(sub.body, sub.bodySize);
                    break;
                }
            }
            break;
        }
    }

    void parseMoov(const uint8_t* p, size_t len) {
        size_t off = 0;
        BoxView b;
        uint32_t mvhdTs = 1;
        uint64_t mvhdDur = 0;
        while (nextBox(p, len, off, b)) {
            if (isTag(b.type, "mvhd") && b.bodySize >= 20) {
                uint8_t ver = b.body[0];
                if (ver == 1 && b.bodySize >= 32) {
                    mvhdTs = std::max(1u, be32(b.body + 20));
                    mvhdDur = be64(b.body + 24);
                } else if (ver == 0) {
                    mvhdTs = std::max(1u, be32(b.body + 12));
                    mvhdDur = be32(b.body + 16);
                }
            } else if (isTag(b.type, "mvex")) {
                size_t mo = 0;
                BoxView mb;
                while (nextBox(b.body, b.bodySize, mo, mb)) {
                    if (isTag(mb.type, "trex") && mb.bodySize >= 24) {
                        track.defaultSampleDuration = be32(mb.body + 12);
                        track.defaultSampleSize = be32(mb.body + 16);
                        track.defaultSampleFlags = be32(mb.body + 20);
                    }
                }
            } else if (isTag(b.type, "trak")) {
                size_t to = 0;
                BoxView tb;
                while (nextBox(b.body, b.bodySize, to, tb)) {
                    if (isTag(tb.type, "tkhd") && tb.bodySize >= 24) {
                        uint8_t ver = tb.body[0];
                        size_t idOff = ver == 1 ? 20 : 12;
                        if (idOff + 4 <= tb.bodySize) track.trackId = be32(tb.body + idOff);
                    } else if (isTag(tb.type, "edts")) {
                        size_t eo = 0;
                        BoxView eb;
                        while (nextBox(tb.body, tb.bodySize, eo, eb)) {
                            if (isTag(eb.type, "elst") && eb.bodySize >= 8) {
                                uint8_t ver = eb.body[0];
                                uint32_t cnt = be32(eb.body + 4);
                                if (cnt >= 1) {
                                    if (ver == 1 && eb.bodySize >= 28) {
                                        int64_t mt = int64_t(be64(eb.body + 16));
                                        if (mt >= 0) track.editMediaTime = mt;
                                    } else if (ver == 0 && eb.bodySize >= 20) {
                                        int32_t mt = int32_t(be32(eb.body + 12));
                                        if (mt >= 0) track.editMediaTime = mt;
                                    }
                                }
                            }
                        }
                    } else if (isTag(tb.type, "mdia")) {
                        size_t mo = 0;
                        BoxView mb;
                        while (nextBox(tb.body, tb.bodySize, mo, mb)) {
                            if (isTag(mb.type, "mdhd") && mb.bodySize >= 20) {
                                uint8_t ver = mb.body[0];
                                if (ver == 1 && mb.bodySize >= 32) {
                                    track.timescale = std::max(1u, be32(mb.body + 20));
                                } else if (ver == 0) {
                                    track.timescale = std::max(1u, be32(mb.body + 12));
                                }
                            } else if (isTag(mb.type, "minf")) {
                                size_t io = 0;
                                BoxView ib;
                                while (nextBox(mb.body, mb.bodySize, io, ib)) {
                                    if (isTag(ib.type, "stbl")) {
                                        size_t so = 0;
                                        BoxView sb;
                                        while (nextBox(ib.body, ib.bodySize, so, sb)) {
                                            if (isTag(sb.type, "stsd")) parseStsd(sb.body, sb.bodySize);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (mvhdDur > 0 && durationSec <= 0) {
            durationSec = double(mvhdDur) / double(mvhdTs);
        }
    }

    void parseSidx(uint64_t boxEnd, const uint8_t* p, size_t len) {
        if (len < 24) return;
        uint8_t ver = p[0];
        uint32_t ts = std::max(1u, be32(p + 8));
        uint64_t earliest = 0, firstOffset = 0;
        size_t pos = 12;
        if (ver == 0) {
            if (len < 24) return;
            earliest = be32(p + pos);
            firstOffset = be32(p + pos + 4);
            pos += 8;
        } else {
            if (len < 32) return;
            earliest = be64(p + pos);
            firstOffset = be64(p + pos + 8);
            pos += 16;
        }
        if (pos + 4 > len) return;
        pos += 2; // reserved
        uint16_t count = be16(p + pos);
        pos += 2;
        if (count == 0 || pos + size_t(count) * 12 > len) return;

        uint64_t curOff = boxEnd + firstOffset;
        uint64_t curPts = earliest;
        segments.clear();
        segments.reserve(count);
        for (uint16_t i = 0; i < count; ++i) {
            uint32_t w0 = be32(p + pos);
            uint32_t dur = be32(p + pos + 4);
            pos += 12;
            uint32_t refType = (w0 >> 31) & 1;
            uint32_t refSize = w0 & 0x7FFFFFFFu;
            if (refType == 0 && refSize > 0 && curOff + refSize <= fileSize) {
                double s = double(curPts) / double(ts);
                double e = double(curPts + dur) / double(ts);
                segments.push_back({curOff, refSize, s, e});
            }
            curOff += refSize;
            curPts += dur;
        }
        if (!segments.empty() && durationSec <= 0) {
            durationSec = segments.back().endSec;
        }
    }

    bool loadFragmentAt(uint64_t moofPos) {
        samples.clear();
        sampleIndex = 0;
        uint8_t type[4]{};
        uint64_t hdrSize = 0, boxSize = 0;
        while (readBoxHeader(moofPos, type, hdrSize, boxSize)) {
            if (isTag(type, "moof")) break;
            moofPos += boxSize;
        }
        if (!isTag(type, "moof") || boxSize > maxBoxBytes || boxSize < hdrSize + 8) {
            eof = true;
            return false;
        }
        std::vector<uint8_t> moof(size_t(boxSize - hdrSize));
        readExact(moofPos + hdrSize, moof.data(), moof.size());

        uint64_t mdatPos = moofPos + boxSize;
        uint64_t mdatHdr = 0, mdatSize = 0;
        uint8_t mdatType[4]{};
        if (!readBoxHeader(mdatPos, mdatType, mdatHdr, mdatSize) || !isTag(mdatType, "mdat")) {
            eof = true;
            return false;
        }
        nextMoofOffset = mdatPos + mdatSize;

        size_t mo = 0;
        BoxView mb;
        while (nextBox(moof.data(), moof.size(), mo, mb)) {
            if (!isTag(mb.type, "traf")) continue;
            uint64_t baseDataOffset = moofPos;
            uint32_t defDur = track.defaultSampleDuration;
            uint32_t defSize = track.defaultSampleSize;
            uint32_t defFlags = track.defaultSampleFlags;
            uint64_t baseDecodeTime = 0;

            size_t to = 0;
            BoxView tb;
            // First pass: tfhd & tfdt
            while (nextBox(mb.body, mb.bodySize, to, tb)) {
                if (isTag(tb.type, "tfhd") && tb.bodySize >= 8) {
                    uint32_t flags = be32(tb.body) & 0xFFFFFFu;
                    size_t p = 8;
                    if ((flags & 0x01) && p + 8 <= tb.bodySize) { baseDataOffset = be64(tb.body + p); p += 8; }
                    if ((flags & 0x02) && p + 4 <= tb.bodySize) { p += 4; } // sample_description_index
                    if ((flags & 0x08) && p + 4 <= tb.bodySize) { defDur = be32(tb.body + p); p += 4; }
                    if ((flags & 0x10) && p + 4 <= tb.bodySize) { defSize = be32(tb.body + p); p += 4; }
                    if ((flags & 0x20) && p + 4 <= tb.bodySize) { defFlags = be32(tb.body + p); p += 4; }
                } else if (isTag(tb.type, "tfdt") && tb.bodySize >= 8) {
                    uint8_t ver = tb.body[0];
                    if (ver == 1 && tb.bodySize >= 12) baseDecodeTime = be64(tb.body + 4);
                    else if (ver == 0) baseDecodeTime = be32(tb.body + 4);
                }
            }
            // Second pass: trun
            to = 0;
            uint64_t dts = baseDecodeTime;
            uint64_t cursor = baseDataOffset;
            while (nextBox(mb.body, mb.bodySize, to, tb)) {
                if (!isTag(tb.type, "trun") || tb.bodySize < 8) continue;
                uint8_t ver = tb.body[0];
                uint32_t flags = be32(tb.body) & 0xFFFFFFu;
                uint32_t count = be32(tb.body + 4);
                if (count > 20000) continue;
                size_t p = 8;
                if (flags & 0x01) {
                    if (p + 4 > tb.bodySize) break;
                    int32_t dataOff = int32_t(be32(tb.body + p));
                    p += 4;
                    int64_t resolved = int64_t(baseDataOffset) + dataOff;
                    if (resolved < 0 || uint64_t(resolved) > fileSize) break;
                    cursor = uint64_t(resolved);
                }
                uint32_t firstFlags = defFlags;
                bool hasFirstFlags = (flags & 0x04) != 0;
                if (hasFirstFlags) {
                    if (p + 4 > tb.bodySize) break;
                    firstFlags = be32(tb.body + p);
                    p += 4;
                }
                samples.reserve(samples.size() + count);
                for (uint32_t i = 0; i < count; ++i) {
                    uint32_t dur = defDur;
                    uint32_t sz = defSize;
                    uint32_t sFlags = (i == 0 && hasFirstFlags) ? firstFlags : defFlags;
                    int64_t cts = 0;
                    if (flags & 0x100) {
                        if (p + 4 > tb.bodySize) break;
                        dur = be32(tb.body + p); p += 4;
                    }
                    if (flags & 0x200) {
                        if (p + 4 > tb.bodySize) break;
                        sz = be32(tb.body + p); p += 4;
                    }
                    if (flags & 0x400) {
                        if (p + 4 > tb.bodySize) break;
                        sFlags = be32(tb.body + p); p += 4;
                    }
                    if (flags & 0x800) {
                        if (p + 4 > tb.bodySize) break;
                        cts = ver == 0 ? int64_t(be32(tb.body + p)) : int64_t(int32_t(be32(tb.body + p)));
                        p += 4;
                    }
                    if (!sz || sz > maxSampleBytes || cursor + sz > fileSize) break;
                    bool isNonSync = (sFlags & 0x00010000u) != 0;
                    bool key = (i == 0 && !isNonSync) || (!isNonSync && (sFlags & 0x02000000u) != 0);
                    int64_t ptsTick = int64_t(dts) + cts - track.editMediaTime;
                    double pts = double(ptsTick) / double(track.timescale);
                    double durS = double(dur) / double(track.timescale);
                    samples.push_back({cursor, sz, pts, durS, key});
                    cursor += sz;
                    dts += dur;
                }
            }
            break;
        }
        return !samples.empty();
    }

public:
    DashMp4Reader(std::shared_ptr<StreamWindow> w, double hintDuration)
        : window(std::move(w)), fileSize(window->size()), durationSec(hintDuration) {
        if (!fileSize) throw MediaError{MF_E_INVALID_FILE_FORMAT};
        uint64_t pos = 0;
        bool sawMoov = false;
        while (pos < fileSize && pos < maxBoxBytes) {
            uint8_t type[4]{};
            uint64_t hdrSize = 0, boxSize = 0;
            if (!readBoxHeader(pos, type, hdrSize, boxSize)) break;
            if (isTag(type, "moof")) {
                firstMoofOffset = pos;
                break;
            }
            if (isTag(type, "moov")) {
                if (boxSize > maxBoxBytes) throw MediaError{MF_E_INVALID_FILE_FORMAT};
                std::vector<uint8_t> body(size_t(boxSize - hdrSize));
                readExact(pos + hdrSize, body.data(), body.size());
                parseMoov(body.data(), body.size());
                sawMoov = true;
            } else if (isTag(type, "sidx")) {
                if (boxSize <= maxBoxBytes) {
                    std::vector<uint8_t> body(size_t(boxSize - hdrSize));
                    readExact(pos + hdrSize, body.data(), body.size());
                    parseSidx(pos + boxSize, body.data(), body.size());
                }
            }
            pos += boxSize;
        }
        if (!sawMoov || !firstMoofOffset || track.spsPpsAnnexB.empty() || !track.nalLengthSize || track.nalLengthSize > 4) {
            throw MediaError{MF_E_INVALID_FILE_FORMAT};
        }
        nextMoofOffset = firstMoofOffset;
    }

    uint32_t width() const noexcept { return track.width; }
    uint32_t height() const noexcept { return track.height; }
    double duration() const noexcept { return durationSec; }

    void seek(double sec) {
        eof = false;
        samples.clear();
        sampleIndex = 0;
        if (segments.empty()) {
            nextMoofOffset = firstMoofOffset;
            segIndex = 0;
            return;
        }
        sec = std::max(0.0, sec);
        size_t chosen = 0;
        for (size_t i = 0; i < segments.size(); ++i) {
            if (segments[i].startSec <= sec + 0.001) chosen = i;
            else break;
        }
        segIndex = chosen;
        nextMoofOffset = segments[chosen].offset;
    }

    bool readSample(std::vector<uint8_t>& annexB, double& ptsSec, double& durSec, bool& keyframe) {
        for (;;) {
            if (sampleIndex < samples.size()) {
                const auto& s = samples[sampleIndex++];
                rawSample.resize(s.size);
                readExact(s.fileOffset, rawSample.data(), s.size);

                annexB.clear();
                annexB.reserve(s.size + (s.keyframe ? track.spsPpsAnnexB.size() : 0) + 16);
                static constexpr uint8_t startCode[4]{0, 0, 0, 1};
                if (s.keyframe) {
                    annexB.insert(annexB.end(), track.spsPpsAnnexB.begin(), track.spsPpsAnnexB.end());
                }
                size_t p = 0;
                while (p + track.nalLengthSize <= rawSample.size()) {
                    uint32_t n = 0;
                    for (uint8_t b = 0; b < track.nalLengthSize; ++b) {
                        n = (n << 8) | rawSample[p + b];
                    }
                    p += track.nalLengthSize;
                    if (!n || p + n > rawSample.size()) break;
                    annexB.insert(annexB.end(), startCode, startCode + 4);
                    annexB.insert(annexB.end(), rawSample.data() + p, rawSample.data() + p + n);
                    p += n;
                }
                if (annexB.empty()) continue;
                ptsSec = s.ptsSec;
                durSec = s.durSec;
                keyframe = s.keyframe;
                return true;
            }
            if (eof) return false;
            if (!segments.empty()) {
                if (segIndex >= segments.size()) { eof = true; return false; }
                uint64_t off = segments[segIndex++].offset;
                if (!loadFragmentAt(off)) continue;
            } else {
                if (nextMoofOffset >= fileSize) { eof = true; return false; }
                if (!loadFragmentAt(nextMoofOffset)) { eof = true; return false; }
            }
        }
    }
};

struct FrameFormat {
    UINT rawW{}, rawH{};
    UINT cropX{}, cropY{}, cropW{}, cropH{};
    int32_t stride{};
    float aspect{16.f / 9.f};
    bool isNv12{};
    bool valid() const { return cropW > 0 && cropH > 0 && cropW <= maxVideoDim && cropH <= maxVideoDim; }
};

FrameFormat readFormat(IMFMediaType* type, UINT hintW, UINT hintH) {
    FrameFormat fmt;
    if (!type) return fmt;
    UINT32 w = 0, h = 0;
    if (FAILED(MFGetAttributeSize(type, MF_MT_FRAME_SIZE, &w, &h)) || !w || !h) {
        w = hintW;
        h = hintH;
    }
    fmt.rawW = w;
    fmt.rawH = h;
    fmt.cropX = 0;
    fmt.cropY = 0;
    fmt.cropW = w;
    fmt.cropH = h;

    GUID sub{};
    if (SUCCEEDED(type->GetGUID(MF_MT_SUBTYPE, &sub))) {
        fmt.isNv12 = (sub == MFVideoFormat_NV12);
    }

    MFVideoArea aperture{};
    UINT32 blobSize = 0;
    if (SUCCEEDED(type->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&aperture),
                                sizeof(aperture), &blobSize)) && blobSize == sizeof(aperture)) {
        UINT ax = aperture.OffsetX.value > 0 ? UINT(aperture.OffsetX.value) : 0;
        UINT ay = aperture.OffsetY.value > 0 ? UINT(aperture.OffsetY.value) : 0;
        if (aperture.Area.cx > 0 && aperture.Area.cy > 0 &&
            ax + UINT(aperture.Area.cx) <= w && ay + UINT(aperture.Area.cy) <= h) {
            fmt.cropX = ax;
            fmt.cropY = ay;
            fmt.cropW = UINT(aperture.Area.cx);
            fmt.cropH = UINT(aperture.Area.cy);
        }
    }

    UINT32 rawStride = 0;
    if (SUCCEEDED(type->GetUINT32(MF_MT_DEFAULT_STRIDE, &rawStride)) && rawStride != 0) {
        fmt.stride = int32_t(rawStride);
    } else {
        fmt.stride = fmt.isNv12 ? int32_t(w) : int32_t(w * 4);
    }

    UINT32 parN = 1, parD = 1;
    if (FAILED(MFGetAttributeRatio(type, MF_MT_PIXEL_ASPECT_RATIO, &parN, &parD)) || !parN || !parD) {
        parN = parD = 1;
    }
    if (fmt.cropW && fmt.cropH) {
        float ar = (float(fmt.cropW) * float(parN)) / (float(fmt.cropH) * float(parD));
        fmt.aspect = std::clamp(ar, 0.25f, 4.f);
    }
    return fmt;
}

inline uint8_t clampByte(int v) noexcept {
    return uint8_t(v < 0 ? 0 : (v > 255 ? 255 : v));
}

// Fast BT.709 limited-range NV12 -> BGRA (alpha = 255) converter with display
// aperture crop and optional downscale to keep CPU/GPU frame buffers compact.
void convertNv12ToBgra(const uint8_t* yPlane, ptrdiff_t yPitch,
                       const uint8_t* uvPlane, ptrdiff_t uvPitch,
                       const FrameFormat& fmt, UINT maxWidth,
                       std::vector<uint8_t>& out, UINT& outW, UINT& outH) {
    UINT dstW = fmt.cropW;
    UINT dstH = fmt.cropH;
    if (maxWidth > 0 && dstW > maxWidth) {
        dstW = maxWidth;
        dstH = std::max(1u, UINT((uint64_t(fmt.cropH) * dstW + fmt.cropW / 2) / fmt.cropW));
    }
    const size_t need = size_t(dstW) * size_t(dstH) * 4;
    out.resize(need);
    if (out.capacity() > need * 2 && out.capacity() > 2 * 1024 * 1024) {
        out.shrink_to_fit();
    }
    outW = dstW;
    outH = dstH;
    const bool sameSize = (dstW == fmt.cropW && dstH == fmt.cropH);
    const bool box2 = !sameSize && fmt.cropW >= dstW * 3 / 2 && fmt.cropH >= dstH * 3 / 2;
    for (UINT row = 0; row < dstH; ++row) {
        UINT ry = sameSize ? row : UINT((uint64_t(row) * fmt.cropH) / dstH);
        UINT sy = fmt.cropY + ry;
        const uint8_t* yRow = yPlane + ptrdiff_t(sy) * yPitch + fmt.cropX;
        const uint8_t* yRow2 = (box2 && ry + 1 < fmt.cropH) ? (yRow + yPitch) : yRow;
        const uint8_t* uvRow = uvPlane + ptrdiff_t(sy >> 1) * uvPitch + (fmt.cropX & ~1u);
        uint8_t* dst = out.data() + size_t(row) * size_t(dstW) * 4;
        for (UINT col = 0; col < dstW; ++col) {
            UINT rx = sameSize ? col : UINT((uint64_t(col) * fmt.cropW) / dstW);
            UINT uvCol = (rx & ~1u);
            if ((fmt.cropX & 1u) && (rx & 1u)) uvCol += 2;
            int ySample = int(yRow[rx]);
            if (box2 && rx + 1 < fmt.cropW) {
                ySample = (ySample + int(yRow[rx + 1]) + int(yRow2[rx]) + int(yRow2[rx + 1]) + 2) >> 2;
            }
            int y = (ySample - 16) * 298;
            int u = int(uvRow[uvCol]) - 128;
            int v = int(uvRow[uvCol + 1]) - 128;
            // BT.709 integer approximation (matches HD YouTube H.264 streams)
            int r = (y + 459 * v + 128) >> 8;
            int g = (y - 55 * u - 136 * v + 128) >> 8;
            int b = (y + 541 * u + 128) >> 8;
            dst[col * 4 + 0] = clampByte(b);
            dst[col * 4 + 1] = clampByte(g);
            dst[col * 4 + 2] = clampByte(r);
            dst[col * 4 + 3] = 255;
        }
    }
}

bool extractBgra(IMFSample* sample, const FrameFormat& fmt, UINT maxWidth,
                 std::vector<uint8_t>& out, UINT& outW, UINT& outH) {
    if (!sample || !fmt.valid()) return false;
    ComPtr<IMFMediaBuffer> buf;
    if (FAILED(sample->ConvertToContiguousBuffer(&buf)) || !buf) return false;

    if (fmt.isNv12) {
        ComPtr<IMF2DBuffer> buf2d;
        if (SUCCEEDED(buf.As(&buf2d)) && buf2d) {
            BYTE* scan0 = nullptr;
            LONG pitch = 0;
            if (SUCCEEDED(buf2d->Lock2D(&scan0, &pitch)) && scan0 && pitch != 0) {
                const uint8_t* uv = scan0 + ptrdiff_t(fmt.rawH) * pitch;
                convertNv12ToBgra(scan0, pitch, uv, pitch, fmt, maxWidth, out, outW, outH);
                buf2d->Unlock2D();
                return true;
            }
            if (buf2d && scan0) buf2d->Unlock2D();
        }
        BYTE* ptr = nullptr;
        DWORD len = 0;
        if (FAILED(buf->Lock(&ptr, nullptr, &len)) || !ptr) return false;
        ptrdiff_t pitch = fmt.stride > 0 ? ptrdiff_t(fmt.stride) : ptrdiff_t(fmt.rawW);
        size_t need = size_t(pitch) * (size_t(fmt.rawH) + size_t(fmt.rawH / 2));
        bool ok = false;
        if (need <= len) {
            convertNv12ToBgra(ptr, pitch, ptr + pitch * ptrdiff_t(fmt.rawH), pitch, fmt, maxWidth, out, outW, outH);
            ok = true;
        }
        buf->Unlock();
        return ok;
    }

    UINT dstW = fmt.cropW, dstH = fmt.cropH;
    if (maxWidth > 0 && dstW > maxWidth) {
        dstW = maxWidth;
        dstH = std::max(1u, UINT((uint64_t(fmt.cropH) * dstW + fmt.cropW / 2) / fmt.cropW));
    }
    const size_t rowBytes = size_t(dstW) * 4;
    const size_t need = rowBytes * dstH;
    out.resize(need);
    if (out.capacity() > need * 2 && out.capacity() > 2 * 1024 * 1024) {
        out.shrink_to_fit();
    }
    outW = dstW;
    outH = dstH;
    BYTE* ptr = nullptr;
    DWORD len = 0;
    if (FAILED(buf->Lock(&ptr, nullptr, &len)) || !ptr) return false;
    bool ok = false;
    const int64_t stride = fmt.stride ? fmt.stride : int64_t(fmt.rawW) * 4;
    const size_t absStride = size_t(stride < 0 ? -stride : stride);
    const size_t copyX = size_t(fmt.cropX) * 4;
    if (copyX + size_t(fmt.cropW) * 4 <= absStride && absStride * fmt.rawH <= len) {
        for (UINT y = 0; y < dstH; ++y) {
            UINT ry = (dstH == fmt.cropH) ? y : UINT((uint64_t(y) * fmt.cropH) / dstH);
            UINT srcRow = stride < 0 ? (fmt.rawH - 1 - (fmt.cropY + ry)) : (fmt.cropY + ry);
            const BYTE* src = ptr + size_t(srcRow) * absStride + copyX;
            uint8_t* dst = out.data() + size_t(y) * rowBytes;
            if (dstW == fmt.cropW) {
                std::memcpy(dst, src, rowBytes);
            } else {
                for (UINT x = 0; x < dstW; ++x) {
                    UINT rx = UINT((uint64_t(x) * fmt.cropW) / dstW);
                    std::memcpy(dst + size_t(x) * 4, src + size_t(rx) * 4, 4);
                }
            }
        }
        ok = true;
    }
    buf->Unlock();
    return ok;
}

ComPtr<IMFTransform> createH264Decoder(UINT width, UINT height) {
    MFT_REGISTER_TYPE_INFO inInfo{MFMediaType_Video, MFVideoFormat_H264};
    MFT_REGISTER_TYPE_INFO outInfo{MFMediaType_Video, MFVideoFormat_NV12};
    IMFActivate** activates = nullptr;
    UINT32 count = 0;
    mfcheck(MFTEnumEx(MFT_CATEGORY_VIDEO_DECODER,
                      MFT_ENUM_FLAG_SYNCMFT | MFT_ENUM_FLAG_LOCALMFT | MFT_ENUM_FLAG_SORTANDFILTER,
                      &inInfo, &outInfo, &activates, &count));
    struct Guard {
        IMFActivate** list;
        UINT32 n;
        ~Guard() {
            for (UINT32 i = 0; i < n; ++i) if (list[i]) list[i]->Release();
            if (list) CoTaskMemFree(list);
        }
    } guard{activates, count};

    for (UINT32 i = 0; i < count; ++i) {
        ComPtr<IMFTransform> mft;
        if (FAILED(activates[i]->ActivateObject(IID_PPV_ARGS(&mft))) || !mft) continue;

        ComPtr<IMFMediaType> inType;
        if (FAILED(MFCreateMediaType(&inType))) continue;
        inType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
        inType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
        inType->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
        if (width && height) MFSetAttributeSize(inType.Get(), MF_MT_FRAME_SIZE, width, height);
        MFSetAttributeRatio(inType.Get(), MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
        if (FAILED(mft->SetInputType(0, inType.Get(), 0))) continue;

        bool outOk = false;
        for (DWORD idx = 0; idx < 16; ++idx) {
            ComPtr<IMFMediaType> candidate;
            if (FAILED(mft->GetOutputAvailableType(0, idx, &candidate))) break;
            GUID sub{};
            if (SUCCEEDED(candidate->GetGUID(MF_MT_SUBTYPE, &sub)) && sub == MFVideoFormat_NV12) {
                if (SUCCEEDED(mft->SetOutputType(0, candidate.Get(), 0))) {
                    outOk = true;
                    break;
                }
            }
        }
        if (!outOk) continue;
        mft->ProcessMessage(MFT_MESSAGE_NOTIFY_BEGIN_STREAMING, 0);
        mft->ProcessMessage(MFT_MESSAGE_NOTIFY_START_OF_STREAM, 0);
        return mft;
    }
    throw MediaError{MF_E_TOPO_CODEC_NOT_FOUND};
}

} // namespace

struct VideoPlayer::Impl {
    Probe probe;
    Resolve resolve;
    Notify notify;

    mutable std::mutex mutex;
    std::condition_variable cv;
    bool quit{};

    Id trackId{};
    Str sourceVideoId;
    yt::Quality quality = yt::Quality::Automatic;
    uint64_t generation{};

    std::atomic<double> audioPos{};
    std::atomic<bool> playing{};
    std::atomic<double> rate{1.0};
    std::atomic<bool> wantVideo{};
    std::atomic<bool> seekSignal{};
    std::atomic<UINT> maxWidth{640};

    Snapshot snap;
    bool frameDirty{};
    std::vector<uint8_t> frameBytes;

    std::stop_source activeStop;
    std::jthread worker;

    Impl(Probe p, Resolve r, Notify n)
        : probe(std::move(p)), resolve(std::move(r)), notify(std::move(n)) {
        worker = std::jthread([this] { run(); });
    }
    ~Impl() { stop(); }

    void stop() {
        {
            std::scoped_lock lock(mutex);
            if (quit) return;
            quit = true;
            activeStop.request_stop();
        }
        cv.notify_all();
        if (worker.joinable()) worker.join();
    }

    void ping() {
        if (notify) notify();
    }

    bool interrupted(uint64_t gen, const std::stop_token& st) {
        std::scoped_lock lock(mutex);
        return quit || gen != generation || st.stop_requested();
    }

    struct OpenVideo {
        std::shared_ptr<StreamWindow> window;
        std::unique_ptr<DashMp4Reader> demux;
        ComPtr<IMFTransform> decoder;
        FrameFormat format;
        double duration{};
        bool inputEof{};
        bool drained{};
        bool skipUntilTarget{};
        double targetSeekSec{};
        std::vector<uint8_t> annexB;
        ComPtr<IMFSample> reusableOutSample;
        ComPtr<IMFMediaBuffer> reusableOutBuf;
        DWORD reusableOutCap{};

        ~OpenVideo() {
            reusableOutSample.Reset();
            reusableOutBuf.Reset();
            reusableOutCap = 0;
            if (decoder) {
                decoder->ProcessMessage(MFT_MESSAGE_NOTIFY_END_OF_STREAM, 0);
                decoder->ProcessMessage(MFT_MESSAGE_COMMAND_FLUSH, 0);
            }
            decoder.Reset();
            demux.reset();
            if (window) window->cancel();
            window.reset();
        }

        void reconfigureOutput() {
            for (DWORD idx = 0; idx < 16; ++idx) {
                ComPtr<IMFMediaType> candidate;
                if (FAILED(decoder->GetOutputAvailableType(0, idx, &candidate))) break;
                GUID sub{};
                if (SUCCEEDED(candidate->GetGUID(MF_MT_SUBTYPE, &sub)) && sub == MFVideoFormat_NV12) {
                    if (SUCCEEDED(decoder->SetOutputType(0, candidate.Get(), 0))) {
                        auto next = readFormat(candidate.Get(), demux->width(), demux->height());
                        if (next.valid()) format = next;
                        return;
                    }
                }
            }
            ComPtr<IMFMediaType> cur;
            if (SUCCEEDED(decoder->GetOutputCurrentType(0, &cur))) {
                auto next = readFormat(cur.Get(), demux->width(), demux->height());
                if (next.valid()) format = next;
            }
        }

        void seek(double sec) {
            if (duration > 0) sec = std::clamp(sec, 0., std::max(0., duration - 0.05));
            else sec = std::max(0., sec);
            demux->seek(sec);
            decoder->ProcessMessage(MFT_MESSAGE_COMMAND_FLUSH, 0);
            decoder->ProcessMessage(MFT_MESSAGE_NOTIFY_START_OF_STREAM, 0);
            inputEof = false;
            drained = false;
            skipUntilTarget = true;
            targetSeekSec = sec;
        }

        bool pullFrame(ComPtr<IMFSample>& outSample, double& outPtsSec, bool& outEof, const std::stop_token& st) {
            outSample.Reset();
            outEof = false;
            for (int iter = 0; iter < 1200; ++iter) {
                if (st.stop_requested()) return false;

                MFT_OUTPUT_STREAM_INFO info{};
                mfcheck(decoder->GetOutputStreamInfo(0, &info));
                MFT_OUTPUT_DATA_BUFFER outBuf{};
                bool provided = (info.dwFlags & MFT_OUTPUT_STREAM_PROVIDES_SAMPLES) != 0;
                if (!provided) {
                    DWORD fallback = std::max<DWORD>(64 * 64 * 2, DWORD(size_t(format.rawW) * size_t(format.rawH) * 3 / 2));
                    DWORD needBytes = std::max<DWORD>(info.cbSize, fallback);
                    if (!reusableOutSample || !reusableOutBuf || reusableOutCap < needBytes) {
                        reusableOutSample.Reset();
                        reusableOutBuf.Reset();
                        mfcheck(MFCreateSample(&reusableOutSample));
                        mfcheck(MFCreateMemoryBuffer(needBytes, &reusableOutBuf));
                        mfcheck(reusableOutSample->AddBuffer(reusableOutBuf.Get()));
                        reusableOutCap = needBytes;
                    }
                    reusableOutBuf->SetCurrentLength(0);
                    outBuf.pSample = reusableOutSample.Get();
                }

                DWORD status = 0;
                HRESULT hr = decoder->ProcessOutput(0, 1, &outBuf, &status);
                if (outBuf.pEvents) outBuf.pEvents->Release();

                if (hr == S_OK) {
                    ComPtr<IMFSample> decoded;
                    if (!provided) decoded = reusableOutSample;
                    else if (outBuf.pSample) decoded.Attach(outBuf.pSample);
                    if (!decoded) continue;
                    LONGLONG tick = 0;
                    decoded->GetSampleTime(&tick);
                    outPtsSec = tick / 1.e7;
                    outSample = std::move(decoded);
                    return true;
                }
                if (outBuf.pSample && provided) outBuf.pSample->Release();

                if (hr == MF_E_TRANSFORM_STREAM_CHANGE) {
                    reconfigureOutput();
                    continue;
                }
                if (hr != MF_E_TRANSFORM_NEED_MORE_INPUT) {
                    mfcheck(hr);
                }

                if (inputEof) {
                    if (!drained) {
                        drained = true;
                        decoder->ProcessMessage(MFT_MESSAGE_COMMAND_DRAIN, 0);
                        continue;
                    }
                    outEof = true;
                    return false;
                }

                double pts = 0, dur = 0;
                bool key = false;
                if (!demux->readSample(annexB, pts, dur, key)) {
                    inputEof = true;
                    drained = true;
                    decoder->ProcessMessage(MFT_MESSAGE_COMMAND_DRAIN, 0);
                    continue;
                }

                ComPtr<IMFSample> inSample;
                ComPtr<IMFMediaBuffer> inBuf;
                mfcheck(MFCreateMemoryBuffer(DWORD(annexB.size()), &inBuf));
                BYTE* p = nullptr;
                mfcheck(inBuf->Lock(&p, nullptr, nullptr));
                std::memcpy(p, annexB.data(), annexB.size());
                mfcheck(inBuf->Unlock());
                mfcheck(inBuf->SetCurrentLength(DWORD(annexB.size())));
                mfcheck(MFCreateSample(&inSample));
                mfcheck(inSample->AddBuffer(inBuf.Get()));
                mfcheck(inSample->SetSampleTime(LONGLONG(std::max(0.0, pts) * 1.e7)));
                if (dur > 0) mfcheck(inSample->SetSampleDuration(LONGLONG(dur * 1.e7)));
                if (key) inSample->SetUINT32(MFSampleExtension_CleanPoint, TRUE);

                HRESULT phr = decoder->ProcessInput(0, inSample.Get(), 0);
                if (phr == MF_E_NOTACCEPTING) continue;
                mfcheck(phr);
            }
            return false;
        }
    };

    std::unique_ptr<OpenVideo> openStream(const Str& targetId, yt::Quality q, std::stop_token st) {
        auto resolver = resolve(targetId, q);
        if (!resolver) throw MediaError{E_FAIL};
        auto lease = resolver(st);
        if (st.stop_requested()) throw MediaError{E_ABORT};

        auto out = std::make_unique<OpenVideo>();
        out->window = std::make_shared<StreamWindow>(lease, std::move(resolver), st);
        out->demux = std::make_unique<DashMp4Reader>(out->window, lease.seconds);
        out->duration = out->demux->duration() > 0 ? out->demux->duration() : lease.seconds;
        UINT w = out->demux->width() ? out->demux->width() : lease.width;
        UINT h = out->demux->height() ? out->demux->height() : lease.height;
        out->decoder = createH264Decoder(w, h);
        out->reconfigureOutput();
        if (!out->format.valid()) {
            out->format.rawW = out->format.cropW = w;
            out->format.rawH = out->format.cropH = h;
            out->format.isNv12 = true;
            out->format.stride = int32_t(w);
            out->format.aspect = h ? std::clamp(float(w) / float(h), 0.25f, 4.f) : 16.f / 9.f;
        }
        return out;
    }

    void run() {
        HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        struct Guard {
            bool com, mf;
            ~Guard() {
                if (mf) MFShutdown();
                if (com) CoUninitialize();
            }
        } guard{SUCCEEDED(comHr), false};

        uint64_t probedGen = 0;
        yt::VideoInfo info;
        bool probed = false;
        bool streamFailed = false;
        yt::Quality openQuality = yt::Quality::Automatic;
        std::unique_ptr<OpenVideo> open;
        double lastSampleSec = -1000.;
        bool needSeek = true;
        bool eof = false;

        auto closeStream = [&] {
            open.reset();
            lastSampleSec = -1000.;
            needSeek = true;
            eof = false;
        };

        for (;;) {
            Id tid = 0;
            Str vid;
            yt::Quality q = yt::Quality::Automatic;
            uint64_t gen = 0;
            std::stop_token st;
            {
                std::unique_lock lock(mutex);
                cv.wait(lock, [&] {
                    if (quit) return true;
                    if (open && (!trackId || sourceVideoId.empty())) return true;
                    return trackId != 0 && !sourceVideoId.empty();
                });
                if (quit) break;
                if (!trackId || sourceVideoId.empty()) {
                    closeStream();
                    probed = false;
                    probedGen = generation;
                    continue;
                }
                tid = trackId;
                vid = sourceVideoId;
                q = quality;
                gen = generation;
                if (probedGen != gen) {
                    activeStop = std::stop_source{};
                }
                st = activeStop.get_token();
            }

            if (probedGen != gen) {
                closeStream();
                info = {};
                probed = false;
                streamFailed = false;
                probedGen = gen;

                {
                    std::scoped_lock lock(mutex);
                    if (quit || gen != generation) continue;
                    snap = {};
                    snap.trackId = tid;
                    snap.checking = true;
                    frameDirty = false;
                    frameBytes.clear();
                    frameBytes.shrink_to_fit();
                }
                ping();

                yt::VideoInfo found;
                try {
                    found = probe(vid, st);
                } catch (...) {
                    found = {};
                }
                if (interrupted(gen, st)) continue;

                info = std::move(found);
                probed = true;
                {
                    std::scoped_lock lock(mutex);
                    if (quit || gen != generation) continue;
                    snap.checking = false;
                    snap.available = info.hasVideo && !info.videoId.empty();
                    snap.failed = false;
                }
                ping();
            }

            if (!probed || !info.hasVideo || info.videoId.empty() || streamFailed) {
                closeStream();
                std::unique_lock lock(mutex);
                cv.wait(lock, [&] { return quit || generation != gen; });
                continue;
            }

            if (!wantVideo.load(std::memory_order_relaxed)) {
                // Nothing to retire on a paused restore. Avoid a timer and
                // a redundant redraw while waiting for the first request.
                if (!open) {
                    std::unique_lock lock(mutex);
                    cv.wait(lock, [&] {
                        return quit || generation != gen || wantVideo.load(std::memory_order_relaxed);
                    });
                    continue;
                }
                // Keep the decoder warm briefly so rapid Image/Video toggles
                // resume instantly, then release decoder DPB and CPU buffers
                // to return RAM to the OS when hidden or in Image mode.
                bool timedOut = false;
                {
                    std::unique_lock lock(mutex);
                    bool woke = cv.wait_for(lock, std::chrono::seconds(5), [&] {
                        return quit || generation != gen || wantVideo.load(std::memory_order_relaxed);
                    });
                    timedOut = !woke && !quit && generation == gen && !wantVideo.load(std::memory_order_relaxed);
                }
                if (timedOut) {
                    closeStream();
                    bool cleared = false;
                    {
                        std::scoped_lock lock(mutex);
                        if (gen == generation) {
                            snap.loading = false;
                            snap.hasFrame = false;
                            frameDirty = false;
                            frameBytes.clear();
                            frameBytes.shrink_to_fit();
                            cleared = true;
                        }
                    }
                    if (cleared) ping();
                    std::unique_lock lock(mutex);
                    cv.wait(lock, [&] {
                        return quit || generation != gen || wantVideo.load(std::memory_order_relaxed);
                    });
                }
                continue;
            }

            if (open && openQuality != q) {
                closeStream();
            }

            if (!open) {
                openQuality = q;
                {
                    std::scoped_lock lock(mutex);
                    if (quit || gen != generation) continue;
                    snap.loading = true;
                    snap.failed = false;
                }
                ping();

                std::unique_ptr<OpenVideo> opened;
                try {
                    // Availability checks only need metadata. Initialize
                    // Media Foundation on the first actual decode request.
                    if (!guard.mf) {
                        mfcheck(MFStartup(MF_VERSION));
                        guard.mf = true;
                    }
                    opened = openStream(info.videoId, q, st);
                } catch (...) {
                    if (interrupted(gen, st)) continue;
                    streamFailed = true;
                    {
                        std::scoped_lock lock(mutex);
                        if (gen == generation) {
                            snap.loading = false;
                            snap.failed = true;
                            snap.hasFrame = false;
                        }
                    }
                    ping();
                    continue;
                }
                if (interrupted(gen, st)) continue;
                open = std::move(opened);
                needSeek = true;
                eof = false;
                {
                    std::scoped_lock lock(mutex);
                    if (gen == generation) {
                        snap.width = open->format.cropW;
                        snap.height = open->format.cropH;
                        snap.aspect = open->format.aspect;
                    }
                }
                ping();
            }

            bool isPlaying = playing.load(std::memory_order_relaxed);
            double targetAudio = audioPos.load(std::memory_order_relaxed);
            double targetVideo = info.mapTime(targetAudio, open->duration);
            bool seekNow = seekSignal.exchange(false, std::memory_order_relaxed);

            if (!needSeek && !seekNow && std::abs(targetVideo - lastSampleSec) > 1.35) {
                seekNow = true;
            }
            if (needSeek || seekNow) {
                open->seek(targetVideo);
                needSeek = false;
                eof = false;
                lastSampleSec = -1000.;
            } else if (eof) {
                std::unique_lock lock(mutex);
                cv.wait_for(lock, std::chrono::milliseconds(120), [&] {
                    return quit || generation != gen || !wantVideo.load(std::memory_order_relaxed) ||
                           seekSignal.load(std::memory_order_relaxed) ||
                           std::abs(info.mapTime(audioPos.load(std::memory_order_relaxed), open->duration) - targetVideo) > 1.0;
                });
                continue;
            } else if (!isPlaying) {
                bool have = false;
                {
                    std::scoped_lock lock(mutex);
                    have = snap.hasFrame;
                }
                if (have) {
                    std::unique_lock lock(mutex);
                    cv.wait_for(lock, std::chrono::milliseconds(150), [&] {
                        return quit || generation != gen || !wantVideo.load(std::memory_order_relaxed) ||
                               playing.load(std::memory_order_relaxed) ||
                               seekSignal.load(std::memory_order_relaxed) ||
                               quality != openQuality;
                    });
                    continue;
                }
            }

            ComPtr<IMFSample> sample;
            double sampleSec = 0;
            bool hitEof = false;
            try {
                if (!open->pullFrame(sample, sampleSec, hitEof, st)) {
                    if (interrupted(gen, st) || !wantVideo.load(std::memory_order_relaxed)) continue;
                    if (hitEof) {
                        eof = true;
                        std::scoped_lock lock(mutex);
                        if (gen == generation) snap.loading = false;
                        ping();
                    }
                    continue;
                }
            } catch (...) {
                if (interrupted(gen, st) || !wantVideo.load(std::memory_order_relaxed)) continue;
                streamFailed = true;
                closeStream();
                std::scoped_lock lock(mutex);
                if (gen == generation) {
                    snap.loading = false;
                    snap.failed = true;
                    snap.hasFrame = false;
                    frameDirty = false;
                    frameBytes.clear();
                    frameBytes.shrink_to_fit();
                }
                ping();
                continue;
            }

            if (interrupted(gen, st) || !wantVideo.load(std::memory_order_relaxed)) continue;

            if (open->skipUntilTarget) {
                if (sampleSec < open->targetSeekSec - 0.08) {
                    continue;
                }
                open->skipUntilTarget = false;
            }

            double liveAudio = audioPos.load(std::memory_order_relaxed);
            double liveVideo = info.mapTime(liveAudio, open->duration);
            if (lastSampleSec >= 0. && isPlaying) {
                if (sampleSec < liveVideo - 2.5) {
                    open->seek(liveVideo);
                    lastSampleSec = -1000.;
                    continue;
                }
                if (sampleSec < liveVideo - 0.14) {
                    lastSampleSec = sampleSec;
                    continue;
                }
                double ahead = sampleSec - liveVideo;
                double spd = std::clamp(rate.load(std::memory_order_relaxed), 0.25, 4.0);
                if (ahead > 0.016) {
                    auto waitMs = std::clamp(int(std::lround((ahead / spd) * 1000.0)), 1, 60);
                    {
                        std::unique_lock lock(mutex);
                        cv.wait_for(lock, std::chrono::milliseconds(waitMs), [&] {
                            return quit || generation != gen || !wantVideo.load(std::memory_order_relaxed) ||
                                   !playing.load(std::memory_order_relaxed) ||
                                   seekSignal.load(std::memory_order_relaxed) ||
                                   quality != openQuality;
                        });
                    }
                    if (interrupted(gen, st) || !wantVideo.load(std::memory_order_relaxed)) continue;
                }
            }

            const UINT capW = maxWidth.load(std::memory_order_relaxed);
            bool converted = false;
            bool first = false;
            {
                std::scoped_lock lock(mutex);
                if (quit || gen != generation) continue;
                UINT outW = 0, outH = 0;
                if (extractBgra(sample.Get(), open->format, capW, frameBytes, outW, outH)) {
                    first = !snap.hasFrame;
                    snap.loading = false;
                    snap.hasFrame = true;
                    snap.width = outW;
                    snap.height = outH;
                    snap.aspect = open->format.aspect;
                    ++snap.serial;
                    if (first) snap.firstFrameAt = now();
                    frameDirty = true;
                    converted = true;
                }
            }
            if (!converted) continue;
            lastSampleSec = sampleSec;
            ping();
        }
    }
};

VideoPlayer::VideoPlayer(Probe probe, Resolve resolve, Notify notify)
    : impl(std::make_unique<Impl>(std::move(probe), std::move(resolve), std::move(notify))) {}

VideoPlayer::~VideoPlayer() = default;

void VideoPlayer::setTrack(Id trackId, Str videoId, yt::Quality quality) {
    {
        std::scoped_lock lock(impl->mutex);
        if (impl->trackId == trackId && impl->sourceVideoId == videoId) {
            if (impl->quality != quality) {
                impl->quality = quality;
                impl->cv.notify_all();
            }
            return;
        }
        impl->activeStop.request_stop();
        // Never apply the previous song's demand to a freshly probed id.
        impl->wantVideo.store(false, std::memory_order_relaxed);
        impl->trackId = trackId;
        impl->sourceVideoId = std::move(videoId);
        impl->quality = quality;
        ++impl->generation;
        impl->snap = {};
        impl->snap.trackId = trackId;
        impl->snap.checking = trackId && !impl->sourceVideoId.empty();
        impl->frameDirty = false;
        impl->frameBytes.clear();
        impl->frameBytes.shrink_to_fit();
        impl->seekSignal.store(true, std::memory_order_relaxed);
    }
    impl->cv.notify_all();
}

void VideoPlayer::setQuality(yt::Quality quality) {
    {
        std::scoped_lock lock(impl->mutex);
        if (impl->quality == quality) return;
        impl->quality = quality;
    }
    impl->cv.notify_all();
}

void VideoPlayer::sync(double audioPosition, bool playing, double rate, bool wantVideo, UINT maxWidth) {
    UINT clampedW = std::clamp(maxWidth, 64u, maxVideoDim);
    UINT prevMaxW = impl->maxWidth.exchange(clampedW, std::memory_order_relaxed);
    double prevPos = impl->audioPos.exchange(audioPosition, std::memory_order_relaxed);
    bool prevPlay = impl->playing.exchange(playing, std::memory_order_relaxed);
    impl->rate.store(rate > 0 ? rate : 1.0, std::memory_order_relaxed);
    bool prevWant = impl->wantVideo.load(std::memory_order_relaxed);
    if (prevWant != wantVideo) {
        // Serialize demand changes with the worker entering its untimed
        // wait. Ordinary clock updates need no additional lock.
        std::scoped_lock lock(impl->mutex);
        impl->wantVideo.store(wantVideo, std::memory_order_relaxed);
    }
    double threshold = playing ? 0.75 : 0.15;
    if (std::abs(audioPosition - prevPos) > threshold || (!playing && clampedW > prevMaxW)) {
        impl->seekSignal.store(true, std::memory_order_relaxed);
        impl->cv.notify_all();
    } else if (prevPlay != playing || prevWant != wantVideo) {
        if (wantVideo && !prevWant && !impl->seekSignal.load(std::memory_order_relaxed)) {
            std::scoped_lock lock(impl->mutex);
            if (!impl->frameBytes.empty() && impl->snap.hasFrame) impl->frameDirty = true;
        }
        impl->cv.notify_all();
    }
}

void VideoPlayer::stop() {
    impl->stop();
}

VideoPlayer::Snapshot VideoPlayer::status() const {
    std::scoped_lock lock(impl->mutex);
    return impl->snap;
}

bool VideoPlayer::consumePendingFrame(const std::function<void(const uint8_t* bgra, UINT width, UINT height, UINT stride, uint64_t serial)>& upload) {
    if (!upload) return false;
    std::scoped_lock lock(impl->mutex);
    if (!impl->frameDirty || impl->frameBytes.empty() || !impl->snap.width || !impl->snap.height) return false;
    UINT w = impl->snap.width;
    UINT h = impl->snap.height;
    size_t need = size_t(w) * size_t(h) * 4;
    if (impl->frameBytes.size() < need) return false;
    upload(impl->frameBytes.data(), w, h, w * 4, impl->snap.serial);
    impl->frameDirty = false;
    return true;
}

} // namespace pm
