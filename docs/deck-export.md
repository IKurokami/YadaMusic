# Xuất video bàn DJ

Chuẩn bị một thư mục gồm `set.json`, hai tệp âm thanh theo thời gian biểu diễn và hai ảnh bìa. Máy cần có YadaMusic, Python 3, `ffmpeg` và `ffprobe` trong PATH. Cách này chạy ngoại tuyến và không cần bật mic hay đổi đầu ra trên máy.

Từ thư mục gốc của mã nguồn, dùng [render_decks.py](../tools/render_decks.py) để xuất một tệp MP4 mới.

```powershell
python tools/render_decks.py "D:\Set\set.json" "D:\Set\mix.mp4" --player "D:\Player\YadaMusic.exe"
```

Có thể thêm `--nvenc` nếu FFmpeg và GPU hỗ trợ bộ mã hóa H.264 của NVIDIA. Tùy chọn `--master "D:\Set\master.flac"` dùng bản đã làm chủ âm lượng thay cho lần xuất âm thanh mặc định. Tệp master phải là stereo 48 kHz có số mẫu trùng với dự án. Khi sửa thông số mixer, hãy tạo lại master hoặc bỏ tùy chọn này để nghe thay đổi.

## Âm thanh của hai deck

Mỗi tệp stem chứa PCM float32 little-endian ở 48 kHz, không có header. Mỗi thời điểm gồm 8 số theo thứ tự giọng trái, giọng phải, trống trái, trống phải, bass trái, bass phải, nhạc cụ còn lại trái, nhạc cụ còn lại phải. Mỗi tệp dài đúng `frames.length × (48000 / fps) × 32` byte.

Chuẩn bị trước điểm vào, chuyển tốc độ, cắt lặp và khoảng lặng trong hai tệp này. Dữ liệu chạy theo thời gian bản phối. Vị trí nguồn và pad trong JSON cho biết mốc đang dùng trên bản gốc để bàn DJ hiển thị đúng khi tua hoặc nhảy đoạn.

## Cấu trúc set.json

Lưu JSON theo UTF-8. Mọi đường dẫn tương đối tính từ thư mục chứa JSON.

| Trường | Ý nghĩa |
| --- | --- |
| `title`, `bpm`, `fps` | Tên bản phối, tempo chung 45–240 BPM và số khung hình mỗi giây từ 24 đến 60, chia hết 48.000 mẫu. Nên dùng 30 hoặc 60 fps. |
| `decks` | Hai đối tượng A và B với `title`, `artist`, `duration` tính bằng giây, `bpm` gốc, `phase` là một mốc phách tính bằng giây, `cover` là đường dẫn ảnh và `stems` là đường dẫn PCM. |
| `decks[i].wave`, `decks[i].cues` | Dãy đỉnh biên độ 0–1 của bài gốc lấy mỗi 10 ms và tối đa 8 vị trí Hot Cue tính bằng giây. |
| `scenes` | Danh sách `[giây, tên chương]` tăng dần, bắt đầu từ 0. Tên chương hiện dưới mixer và trong mục lục MP4. |
| `frames` | Mỗi khung hình là một dòng `[crossfader, FX, deckA, deckB]`. Crossfader từ 0 ở A đến 100 ở B. |

Mỗi `deckA` và `deckB` có dạng `[vị_trí_gốc, [giọng, trống, bass, nhạc_cụ], [trim, high, mid, low, filter, fader], pad, đang_phát]`. Hệ số của từng lớp nằm trong khoảng 0–4 với 1 là mức gốc. Bốn núm đầu dùng dB, filter từ −100 đến 100 và fader từ 0 đến 100. Pad bằng 0 khi nhả và 1–8 khi bấm. Vị trí tính bằng giây. Dùng hệ số 0 để tắt một lớp âm thanh.

`FX` có dạng `[hiệu_ứng, kênh, nhịp, độ_sâu]`. Hiệu ứng 0–8 lần lượt là Off, Echo, Delay, Flanger, Phaser, Trans, Roll, Reverb và Spiral. Kênh 0, 1, 2 lần lượt là A, B và cả hai. Nhịp 0–5 tương ứng ⅛, ¼, ½, 1, 2 và 4 phách. Độ sâu từ 0 đến 100.

## Kết xuất

`YadaMusic.exe --deck-audio set.json` ghi ra stdout PCM stereo float32 48 kHz trước khi master. `--deck-video set.json` chạy cùng lịch điều khiển và ghi BGRA 1920 × 1080. Dùng tiến trình con với luồng nhị phân như trong script để giữ nguyên byte. Đường hình dùng chính giao diện deck, mức tín hiệu từng kênh và phổ âm thanh sau fader. Script chuyển từng khung hình thẳng sang FFmpeg để tránh lưu video thô trên đĩa.
