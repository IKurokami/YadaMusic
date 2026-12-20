# Pixel Remix · Kiểm thử trên Windows x64

## Môi trường và cách chạy

Windows 11 Home Single Language 10.0.26300, Intel Core i5-12500H, RAM 16 GB. Thiết bị phát mặc định khi kiểm tra là G25F2 (NVIDIA High Definition Audio). Bản Release dùng MSVC 19.44, Ninja, 48 kHz stereo float, WASAPI shared. Các lượt phát tự động đặt âm lượng riêng của bộ phát về 0.

Trong x64 Native Tools Command Prompt, chạy từ thư mục gốc. Thay đường dẫn nhạc bằng một bài local dài hơn 30 giây. Máy kiểm thử dùng cache nguồn và FFmpeg SDK 9.1 đã có trên máy qua PIXEL_SOURCE_CACHE và PIXEL_FFMPEG_ROOT.

```bat
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build out --parallel 7
ctest --test-dir out -C Release --output-on-failure
out\desktop_test.exe "%CD%\out\bin\PixelMusic.exe" --remix
out\desktop_test.exe "%CD%\out\bin\PixelMusic.exe" --gestures
out\desktop_test.exe "%CD%\out\bin\PixelMusic.exe" --gestures-compact
out\audio_test.exe --soak "D:\Music\song.mp3" 605
out\audio_test.exe --soak "D:\Music\song.mp3" 605 7
```

Phép thử trực tuyến tùy chọn dùng chế độ khách, cần kết nối mạng.

```bat
out\music_live.exe --play "Cartoon On and On NCS" --next "Cartoon Why We Lose NCS" --remix
```

## Kết quả theo giai đoạn

- P1 đã build và qua 8 kiểm thử gồm cả tạo fixture. Tăng timeout audio từ 20 lên 75 giây sau khi bổ sung các đoạn tín hiệu dài. Có lần stream timeout 50 giây, chạy riêng qua trong 24,39 giây.
- P2 và P3 đều qua 7/7 kiểm thử dùng lại fixture. P4 qua 7/7, sau chỉnh UI có một lần stream timeout và chạy lại qua trong 17,58 giây.
- P5 qua 8/8 kiểm thử mục tiêu và 26/26 kiểm thử mặc định trong hai lần chạy toàn bộ. Lần thứ hai mất 187,28 giây. Sau chỉnh kích thước bìa compact, 7/7 kiểm thử mục tiêu và desktop Remix đều qua. Ba kịch bản desktop ở trên chạy riêng bằng profile tạm.
- Đường bypass so sánh mẫu PCM. Kiểm tra tín hiệu gồm đuôi reverb, low-pass 900 Hz, 8D đổi bên, suy giảm Mid và giữ Side, mono, gain bass, Vintage khi im lặng, chuyển liên tục qua limiter. Tần số đo ở 0,80× là 352,28 Hz linked và 440,11 Hz Keep pitch, thời lượng 12,501 giây cho 10 giây nguồn. Cả 0,70×, 1×, 1,25× và 1,50× đều trong dung sai.
- Clock được kiểm tra bằng frame nguồn, tua tới giây 60, pause/resume và nội suy lyric. Kiểm thử DB có tên tiếng Việt, khóa trùng, hai Id, kiểm tra chủ sở hữu, Update, Delete, Restore, mở lại và lỗi payload. Mô phỏng từ chối ghi bằng trigger SQLite để kiểm tra rollback.
- Kiểm tra cặp click 120/122 BPM bằng thuật toán nhận diện, phương án ghép, bốn onset sau SoundTouch và chuyển bài WASAPI. Sai lệch onset của bốn click lần lượt là 0,65, 0,23, 0,83 và 0,33 ms. Đây là đo riêng tín hiệu B đã chỉnh tempo. Các ca 120/140, thiếu beat và bài quá ngắn dùng Classic. Beat mix cần ít nhất 8 beat tin cậy mỗi bên, confidence từ 0,75, sai khác tempo sau Remix tối đa 4%, tốc độ trong 0,70–1,50× và overlap ít nhất 4 beat. Repeat-one, chưa sẵn sàng hoặc thiếu thời lượng cũng bỏ ghép nhịp. Cache trong RAM. Stream mới có thể thiếu dữ liệu phần đầu cho đến lần nghe sau. Không mở thêm kết nối để tìm beat.
- UI Automation đã kiểm tra kéo chéo, Esc, mất capture, Space, mất focus, trạng thái pause, chỉnh slider, lưu tên tiếng Việt làm mặc định, Reset và đọc lại SQLite. Kiểm thử gesture ở 96 và 144 DPI bao gồm Preview ngoài panel. Đã xem ảnh chụp bằng cơ chế snapshot nội bộ tại 1150×740 và 665×585 với bìa dự phòng. Kiểm tra thêm 620×565 ở 144 DPI với Reduce motion bật.
- Phát hai bài YouTube Music ở chế độ khách, Slowed + Reverb → Compare → Slowed + Reverb, tua, chuyển sang Nightcore. WASAPI ghi nhận 0 underrun, khoảng trống 0 ms và B ở 1,23 giây nguồn. Không dùng tài khoản cá nhân.

## Đo tải

Mỗi lượt dùng cùng một tệp local và thay Id khi chuyển lượt. Tính CPU bằng thời gian CPU của tiến trình chia cho 605 giây, quy về một lõi. Working set lấy mẫu mỗi 30 giây. Đo p95 từ lúc gửi snapshot tới khi thấy tốc độ mới tại callback. Phép đo này không bao gồm sự kiện con trỏ, DAC hoặc loa.

- Baseline P1, Remix tắt, 605 giây, 0 underrun, 9,73 giây CPU (1,61% một lõi), 24,6 MiB tại giây 600.
- Bảy preset P4, đợi từng thay đổi tốc độ, 605 giây, 3.740 lần cập nhật, p95 121,87 ms, 0 underrun, 13,88 giây CPU (2,29% một lõi), 25,9 MiB tại giây 600.

- Bảy preset P5, gửi liên tục theo đợt 50 thao tác cách nhau tối thiểu 16 ms, 605 giây, 9.000 cập nhật, quan sát 8.530 thay đổi tốc độ ở callback. p95 112,22 ms, 0 underrun, 14,95 giây CPU (2,47% một lõi), 26,0 MiB tại giây 600. Các cập nhật gộp giữa hai block không có mẫu độ trễ riêng. Đo trước lần chỉnh cuối về lưu trạng thái reverb, làm mượt feedback và tái sử dụng nguồn B khi đổi mặc định.
- Fixture stream khi cập nhật mặc định trước overlap đã dùng hai lần mở nguồn cho A và B. B lên chính ở 1,30× tại 1,296 giây. Khi thử với bản build cũ, thay mặc định gây mở lại B. Đã sửa để cập nhật snapshot trên reader đang chuẩn bị và kiểm thử lại.

## Phạm vi chưa xác minh

Chưa nghe đánh giá chủ quan, thử màn hình cảm ứng vật lý, đổi thiết bị âm thanh thật, đo độ trễ tới loa, đo bookmark bằng thiết bị ngoài hoặc chạy toàn bộ bộ test tùy chọn tài khoản. Chưa đo riêng số khung hình ở chế độ Reduce motion. Karaoke chỉ giảm tín hiệu ở giữa dải 150 Hz–8 kHz. Nhạc cụ ở giữa cũng có thể nhỏ đi, giọng lệch bên vẫn có thể nghe rõ.

## Tệp thay đổi

- `CHANGELOG.md` · `CMakeLists.txt` · `EXPRESSIVE.md` · `README.md` · `REMIX_TESTS.md`
- `src/entry.cpp` · `src/library.h` · `src/main.cpp` · `src/store.cpp`
- `src/audio/audio.cpp` · `src/audio/audio.h` · `src/audio/beat.h` · `src/audio/dsp.h` · `src/audio/output.cpp` · `src/audio/remix.h` · `src/audio/speed.cpp` · `src/audio/speed.h`
- `src/ui/accessibility.cpp` · `src/ui/actions.cpp` · `src/ui/app.h` · `src/ui/browse.cpp` · `src/ui/dialogs.cpp` · `src/ui/equalizer.cpp` · `src/ui/gestures.cpp` · `src/ui/home.cpp` · `src/ui/input.cpp` · `src/ui/layout.cpp` · `src/ui/media.cpp` · `src/ui/model.cpp` · `src/ui/music_actions.cpp` · `src/ui/navigation.cpp` · `src/ui/player.cpp` · `src/ui/remix.cpp` · `src/ui/settings.cpp` · `src/ui/transport.cpp` · `src/ui/ui.h`
- `tests/audio.cpp` · `tests/codec.cpp` · `tests/desktop.cpp` · `tests/dsp.cpp` · `tests/library.cpp` · `tests/lyric_clock.cpp` · `tests/music_live.cpp` · `tests/signals.cmake` · `tests/stream.cpp`
