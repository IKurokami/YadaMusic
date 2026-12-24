#include <jni.h>
#include "studio.h"
#include "lyrics.h"
#include "backdrop.h"

namespace {
yada::Settings readSettings(JNIEnv* env, jintArray input) {
    auto value = yada::defaults(0);
    if (input && env->GetArrayLength(input) == int(value.size()))
        env->GetIntArrayRegion(input, 0, value.size(), value.data());
    return value;
}
}

extern "C" {
JNIEXPORT void JNICALL Java_dev_yada_music_Native_diffuse(JNIEnv* env, jobject, jintArray data) {
    yada::Field pixels{};
    if (env->GetArrayLength(data) != int(pixels.size())) return;
    env->GetIntArrayRegion(data, 0, pixels.size(), pixels.data());
    yada::diffuse(pixels);
    env->SetIntArrayRegion(data, 0, pixels.size(), pixels.data());
}

JNIEXPORT jintArray JNICALL Java_dev_yada_music_Native_preset(JNIEnv* env, jobject, jint id) {
    const auto settings = yada::defaults(id);
    auto result = env->NewIntArray(settings.size());
    if (result) env->SetIntArrayRegion(result, 0, settings.size(), settings.data());
    return result;
}

JNIEXPORT jint JNICALL Java_dev_yada_music_Native_speed(JNIEnv* env, jobject, jintArray input) {
    return yada::parameters(readSettings(env, input)).speed;
}

JNIEXPORT jlong JNICALL Java_dev_yada_music_Native_create(JNIEnv*, jobject) {
    return reinterpret_cast<jlong>(new yada::Studio());
}

JNIEXPORT void JNICALL Java_dev_yada_music_Native_destroy(JNIEnv*, jobject, jlong handle) {
    delete reinterpret_cast<yada::Studio*>(handle);
    yada::spectrum.clear();
}

JNIEXPORT void JNICALL Java_dev_yada_music_Native_enableSpectrum(JNIEnv*, jobject, jboolean active) {
    yada::spectrum.active.store(active, std::memory_order_relaxed);
    if (!active) yada::spectrum.clear();
}

JNIEXPORT void JNICALL Java_dev_yada_music_Native_readSpectrum(JNIEnv* env, jobject, jfloatArray output) {
    auto& meter = yada::spectrum;
    std::array<float, pm::AudioScope::bandCount + 2> snapshot;
    if (env->GetArrayLength(output) != int(snapshot.size())) return;
    for (size_t i = 0; i < meter.bandCount; ++i)
        snapshot[i] = meter.bands[i].load(std::memory_order_relaxed);
    snapshot[meter.bandCount] = meter.bass.load(std::memory_order_relaxed);
    snapshot.back() = meter.energy.load(std::memory_order_relaxed);
    env->SetFloatArrayRegion(output, 0, snapshot.size(), snapshot.data());
}

JNIEXPORT void JNICALL Java_dev_yada_music_Native_configure(
        JNIEnv* env, jobject, jlong handle, jintArray settings) {
    reinterpret_cast<yada::Studio*>(handle)->configure(readSettings(env, settings));
}

JNIEXPORT void JNICALL Java_dev_yada_music_Native_render(
        JNIEnv* env, jobject, jlong handle, jobject input, jint offset,
        jobject output, jint frames, jint channels) {
    auto src = static_cast<const int16_t*>(env->GetDirectBufferAddress(input));
    auto dst = static_cast<int16_t*>(env->GetDirectBufferAddress(output));
    if (!src || !dst || !handle || offset < 0 || offset % 2 || frames < 0 ||
        (channels != 1 && channels != 2) ||
        offset + 2LL * frames * channels > env->GetDirectBufferCapacity(input) ||
        4LL * frames > env->GetDirectBufferCapacity(output)) {
        env->ThrowNew(env->FindClass("java/lang/IllegalArgumentException"), "Invalid PCM buffer");
        return;
    }
    reinterpret_cast<yada::Studio*>(handle)->process(src + offset/2, dst, frames, channels);
}

JNIEXPORT jintArray JNICALL Java_dev_yada_music_Native_lyrics(JNIEnv* env, jobject, jstring source) {
    const auto length = env->GetStringLength(source);
    auto* chars = env->GetStringChars(source, nullptr);
    if (!chars) return nullptr;
    auto lines = yada::parseLrc({reinterpret_cast<const char16_t*>(chars), size_t(length)});
    env->ReleaseStringChars(source, chars);
    std::vector<jint> values;
    values.reserve(3 * lines.size());
    for (auto line : lines) values.insert(values.end(), {line.ms, line.start, line.length});
    auto result = env->NewIntArray(values.size());
    if (result && !values.empty()) env->SetIntArrayRegion(result, 0, values.size(), values.data());
    return result;
}
}
#include "order.h"
namespace {
pm::Str readName(JNIEnv* env, jobjectArray values, int index) {
    auto value = static_cast<jstring>(env->GetObjectArrayElement(values, index));
    if (!value) return {};
    auto size = env->GetStringLength(value);
    auto data = env->GetStringChars(value, nullptr);
    // Only equality is tested. Map each UTF-16 code unit to one wchar_t.
    pm::Str result;
    if (data) {
        result.assign(data, data + size);
        env->ReleaseStringChars(value, data);
    }
    env->DeleteLocalRef(value);
    return result;
}
}

extern "C" JNIEXPORT jintArray JNICALL Java_dev_yada_music_Native_shuffle(
        JNIEnv* env, jobject, jobjectArray artists, jobjectArray albums, jint previous) {
    auto count = env->GetArrayLength(artists);
    if (env->GetArrayLength(albums) != count) {
        env->ThrowNew(env->FindClass("java/lang/IllegalArgumentException"), "Missing album keys");
        return nullptr;
    }
    std::vector<pm::Track> songs(count);
    for (int i = 0; i < count; ++i) {
        songs[i].artist = readName(env, artists, i);
        if (env->ExceptionCheck()) return nullptr;
        songs[i].album = readName(env, albums, i);
        if (env->ExceptionCheck()) return nullptr;
    }
    std::mt19937 rng(std::random_device{}());
    auto order = yada::order(songs, previous, rng);
    auto result = env->NewIntArray(count);
    if (result && count) env->SetIntArrayRegion(result, 0, count, order.data());
    return result;
}
