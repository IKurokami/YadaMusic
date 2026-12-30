# YadaMusic Remix · Kiểm thử trên Windows x64

## Studio

Sau khi biên dịch với `YADA_INTERACTIVE_TESTS=ON`, chạy nhóm kiểm thử từ thư mục gốc. Thay `out/studio-lite` bằng `out/studio-full` để thử bản Full.

```powershell
ctest --test-dir out/studio-lite --output-on-failure -R '^(dsp|audio|library|codec|stream|listening_room|listening_playback|desktop|desktop_remix|desktop_remix_compact|desktop_studio_empty|desktop_shortcuts|desktop_settings|desktop_settings_compact|desktop_listening|desktop_listening_compact)$'
```

- `dsp` so sánh tín hiệu khô và tín hiệu qua chín preset, kiểm tra Intensity ở 0%, 50% và 100%, thử cả 81 cặp preset theo hai chiều ghép và đo hai bộ lọc độc lập ở 1 kHz với mức +6 và −6 dB.
- `dsp` còn đối chiếu từng mẫu stereo của bản ghép với tín hiệu qua hiệu ứng rồi qua một bộ EQ và bass độc lập. Sau khi bật Compare, bỏ qua một khối chuyển tiếp 1.024 khung rồi kiểm tra khối kế tiếp khớp hoàn toàn với tín hiệu gốc. Chạy `out\studio-lite\dsp_test.exe --studio` để quét đủ 101 mức Intensity cho mỗi cặp preset.
- `codec` so sánh 30 giây âm thanh giải mã với tín hiệu tham chiếu, đủ để vượt qua vùng đệm 320 KiB của máy chủ thử. Phải có đúng một lần thay nguồn và hệ số tương quan của mỗi giây trên 0,99.
- `library` kiểm tra lưu và đọc lại 81 cặp preset ở đủ 101 mức Intensity, từ 0% tới 100%. Hai chiều ghép phải cho cùng kết quả khi chọn cùng nguồn hiệu ứng, EQ và Intensity. Với bảy preset cũ, kiểm tra thêm 6.363 trường hợp kế thừa EQ chung, kể cả mức dB lẻ. Dữ liệu ngoài giới hạn phải bị từ chối.
- `audio` kiểm tra tốc độ và cấu hình riêng của bài tiếp theo khi chuyển bài có và không có Compare. Chạy `out\studio-lite\audio_test.exe --studio` sau khi tạo tín hiệu để đo riêng âm thanh trước nút âm lượng của Deck B và pad mẫu khi nhấn và nhả Compare.
- `desktop_remix` đổi phạm vi, thử Undo, kéo bìa rồi hủy, giữ Compare, đổi tempo từ bàn DJ khi đang nghe thử cài đặt chung, ghép preset trực tiếp, lưu mặc định chung thành phiên bản riêng, ghép từng phần từ phiên bản đã lưu rồi đọc lại hồ sơ. Chạm vào băng 1 kHz của Flat ở 0 dB hoặc giữ nguyên Cutoff của Underwater phải giữ preset và bước Undo trước đó. Ở Intensity 75%, Clarity phải giữ giá trị đặt 36% và hiển thị mức áp dụng 27% cho trình đọc màn hình. `desktop_remix_compact` kiểm tra hàng preset cuộn và EQ ở 150%. Gửi liên tiếp **All songs** và **Versions** để kiểm tra vị trí cuộn sau khi khối Playback xuất hiện. Bản đã lưu phải hiện ngay lần đầu và có thể dùng làm mặc định chung mà không ghim riêng cho bài. `desktop_shortcuts` kiểm tra lề và bố cục ngang. Hai ca Settings kiểm tra liên kết mở thẳng Studio.
- `desktop_studio_empty` mở thư viện trống ở 150%, ghép preset, thử Reset và Undo rồi đọc lại cấu hình mặc định đã lưu. Các nút dành riêng cho bài hát phải ẩn.
- `listening_room` đọc gói âm thanh cũ, kiểm tra hai phạm vi mới và từ chối dữ liệu ngoài giới hạn. Hai ca `desktop_listening` kiểm tra chỉnh âm thanh từ máy khách. Kiểm tra giao thức trên loopback không thay cho thử hai máy khác phiên bản.

### Kiểm tra sau khi mở lại ứng dụng

Dùng hồ sơ thử có hai bài trên máy. Lưu bản ghép [Lo-fi Café và Bass Club](../guides/REMIX.md#ghép-hai-preset-ngay-trong-studio) ở 70% cho bài thứ nhất với tên **Late night**. Đóng ứng dụng sau mỗi bước sau đây và dùng lại cùng hồ sơ.

1. Chọn **Versions → Late night → Default for this song**. Trong **All songs**, chọn **Full mix → Live Hall** và đặt **Intensity** ở 48%.
2. Mở lại bài thứ nhất. **This song** phải giữ 70%, tốc độ đặt 0,92×, Reverb 12%, Bass boost +5 dB. Chuyển sang **All songs** rồi bật hoặc tắt khóa cao độ của Deck A. Studio phải quay về **This song** và giữ bốn giá trị trên. **Undo** khôi phục khóa cao độ.
3. Mở bài thứ hai. Bài này phải dùng Live Hall ở 48%, tốc độ đặt 1×, Reverb 21%, Bass boost +0 dB.
4. Mở bài thứ nhất. Kiểm tra lại mức 70%, rồi chọn **Versions → Late night · Default → Clear song default**.
5. Mở lại bài thứ nhất. Bài này phải dùng Live Hall ở 48%. Bản **Late night** vẫn còn trong **Versions**.

### Kết quả đo Studio

- Phép đo DSP trên 8.181 bản ghép đã đối chiếu 25.132.032 khung stereo. Sai số tuyệt đối lớn nhất bằng 0. Mọi trường hợp đều trở về tín hiệu gốc khi giữ Compare. Phép đo này kiểm tra tín hiệu trong bộ xử lý, trước khi đổi âm lượng hoặc xuất ra thiết bị.
- Ở cả Lite và Full, mức RMS trên Deck B trước, trong và sau Compare lần lượt là 0,0405 → 0,1393 → 0,0405. Trên pad mẫu, các mức là 0,1196 → 0,0424 → 0,1196. Phép đo lấy tín hiệu trước thanh âm lượng. Khi giữ Compare qua đoạn chuyển tiếp một giây, bài tiếp theo đã phát được 1,000–1,012 giây khi trở thành bài chính trong các lần đo. Cả hai bản đều trở về tốc độ đã lưu 1,25×.
- Cả hai bản đã qua kịch bản năm lần mở ứng dụng ở trên. Sau khi gỡ ghim, dữ liệu lưu của **Late night** vẫn giữ nguyên EQ của Bass Club và hiệu ứng của Lo-fi Café. Đã chạy thử bản giải nén từ từng ZIP với thư viện trống, cửa sổ rộng và cửa sổ hẹp ở 150%.
- Trong cửa sổ 620 × 565 ở 150%, mỗi bản đã chuyển đúng đến bản lưu ngay lần bấm đầu trong 10 lượt **All songs → Versions**. Bảy lượt gửi hai lệnh liên tiếp, ba lượt chờ 150, 250 hoặc 500 ms.
- Với bản ghép **Lo-fi Café + Bass Club EQ** ở 70%, kéo băng 1 kHz lên +12 dB rồi xuống −12 dB trong cùng một lần kéo. Một lần **Undo** đưa băng về 0 dB và chọn lại Bass Club trong **EQ + bass**. Giữ **Compare** làm Reverb đang áp dụng giảm từ 8% về 0%. Nhả ra, Reverb trở về 8% và giá trị đặt vẫn là 12%.
- Lượt chạy Lite với `audio_test.exe --soak test-signals\Sweep.m4a 605 9` từ thư mục bản dựng đã phát 28.996.320 khung trong 605 giây, không ghi nhận hụt âm thanh. Trong 8.941 lần gửi thay đổi, callback ghi nhận 8.372 lần đổi tốc độ, p95 là 119,26 ms. Với cùng lệnh và thời lượng, Full phát 29.034.240 khung, không ghi nhận hụt âm thanh. Trong 8.791 lần gửi thay đổi, callback ghi nhận 7.909 lần đổi tốc độ, p95 là 123,31 ms. Một số thay đổi được gộp trong cùng khối xử lý. Đây là độ trễ đến callback, chưa tính thiết bị phát.

## Remix hợp nhất và phòng Karaoke

- `desktop_remix` gửi sự kiện phím đến cửa sổ thử nghiệm. Kiểm tra H nghe thử Cue rồi mất focus, C/V/B điều khiển crossfader, giữ G hoặc L chỉ đổi trạng thái một lần, giữ 7 và 8 cùng lúc rồi nhả riêng, xóa gán, khôi phục, hủy xung đột, hoán đổi Z/N, tắt và bật lại phím DJ. Đọc lại `djKeys1` trong hồ sơ sau khi đóng ứng dụng.
- `desktop_remix_compact` mở DJ keys ở 150%, thử nhập dấu hỏi khi đang đổi phím và kiểm tra hộp trợ giúp không cướp focus. Khi thử bằng tay, dùng Ctrl + / và Tab trên bàn phím 60%, xác nhận tên bài gõ trong ô tìm kiếm không kích hoạt deck. Kiểm tra giới hạn nhận nhiều phím đồng thời của bàn phím vật lý.

- Chạy `ctest --test-dir out/listening-lite --output-on-failure -R "^(audio|dsp|listening_room|listening_playback|desktop|desktop_remix|desktop_remix_compact|desktop_shortcuts|desktop_listening|desktop_listening_compact)$"`. Đổi thư mục thành `out/listening-full` để kiểm tra bản Full.
- `audio` phát qua WASAPI với âm lượng ứng dụng bằng 0. Ca hai deck kiểm tra tua B trước khi phát, đồng hồ A đứng yên khi chỉ phát B, sau đó xác nhận tín hiệu trên cả hai kênh. `dsp` kiểm tra phổ, vòng lặp PCM, scratch ngược, pad, Smart fader, tám Beat FX và giảm giọng trên tín hiệu stereo/mono.
- `desktop_remix` kiểm tra các nút, fader, thao tác kéo ảnh bìa, hủy kéo, Compare và dữ liệu Versions sau khi đóng ứng dụng. `desktop_listening` và bản compact dùng mạng loopback để kiểm tra tạo phòng, duyệt khách, đổi lượt, giảm giọng, mất kết nối, mở phòng nghe thường rồi phục hồi trình phát. `listening_room` kiểm tra giao thức và quyền thành viên.
- `listening_playback` đo RMS sau khi khách giải mã Opus trên loopback. Tín hiệu thử có tần số 1.100 Hz ở giữa và 550 Hz ở hai bên ngược pha. Thử tắt, bật rồi tắt giảm giọng. Trên bản Lite, RMS ở giữa lần lượt là 0,1274, 0,0319 và 0,1274. RMS ở hai bên dao động từ 0,0565 đến 0,0567. Phép thử đặt cờ xử lý từ trạng thái của phòng ngay trong bài kiểm thử. Phép thử giao diện kiểm tra nút bấm và trạng thái phòng riêng.
- `audio` nạp lại A khi B đang chạy và đo đồng hồ phát của B. `desktop_remix` xoay jog ¼ vòng khi có Shift, giữ Cue, giữ Pad FX rồi nhả hoặc mất capture và bật các tùy chọn micro khi micro đang tắt. `dsp` kiểm tra đuôi Release FX, Talkover, Voice EQ và Mic echo bằng tín hiệu tổng hợp.
- Cần thử riêng với micro thật, loa và tai nghe, hai máy trên mạng thực, nguồn phát trực tuyến và so sánh cảm giác điều khiển với bàn vật lý. Các kết quả đo cũ bên dưới thuộc những phiên bản trước.

- `desktop_remix` chỉnh riêng độ sâu của B ở Single rồi chuyển về Multi và đọc lại trên A. `dsp` kiểm tra hai bộ thông số, tempo khi đóng từng kênh, LOW và phần echo sau fader. `desktop_listening` dùng cùng mã bản thu cho bài cá nhân và bài trong phòng. Bản nháp 0,85× phải giữ nguyên sau khi khách nhận bản phối 1,25× rồi rời phòng.

## Đo độ trễ khi bấm nút

Chạy từ thư mục build Release có `YADA_INTERACTIVE_TESTS=ON` trên màn hình Windows đang hoạt động. Khi so sánh hai bản, giữ nguyên kích thước cửa sổ, tần số quét và dữ liệu thử. Chạy lần lượt để hai phiên đo không tranh tài nguyên vẽ.

```powershell
ctest -j 1 -V --output-on-failure -R '^(microphone_controls|aux_output|file_picker|desktop_(microphone|discovery|prime_cancel|pulse_cancel|responsiveness|remix_versions|collections|mixed_library|room_queue|room_listener|room_collections|catalog_actions|catalog_close))$'
```

- `desktop_microphone` chỉ bấm nút khi trình phát thử đã xác nhận kết nối với thiết bị thu mô phỏng. Bài thử giữ trình điều khiển ở bước mở hoặc đóng và kiểm tra hủy, bật lại, chỉnh mức mic, tắt chia sẻ và rời phòng. `micDisableMax` trong `mic-metrics.json` đo riêng lệnh tắt mic đang hoạt động. `micDisableFrames` đếm các khung phản hồi có riêng lệnh đó. `micDisableInputToPresentMax` đo thời gian dài nhất từ đầu vào đến khi `Present` trả về cho các khung này. Nhật ký ghi thêm thời gian gửi hai thông điệp chuột và thời gian chờ UI Automation đọc được nhãn mới, cùng tính từ lúc nhấn. Những số này không đo độ trễ phần cứng.
- `desktop_discovery` dùng phòng trên máy thử, giữ tác vụ dò phòng và giải phóng kết nối ở trạng thái chờ rồi thử Refresh networks, Back to player và Create room. `UI probe` đo thời gian cửa sổ trả lời thông điệp `WM_NULL` khi tác vụ vẫn bị chặn. Bài thử cũng kiểm tra kết quả cũ không xuất hiện lại sau khi đổi phiên.
- `desktop_prime_cancel` giữ cả lượt nạp trước ở Home và bộ giải mã trong lúc hủy. Bấm Next song, tạm dừng, mở rồi thoát Pulse trên bài khác và chuyển tiếp sang bài cục bộ. Việc hủy phân tích phải bắt đầu ngay cả khi hai lượt đọc đầu chưa dừng xong.
- `desktop_pulse_cancel` bấm Return to player rồi mở lại Pulse trước khi giải phóng lượt đọc cũ. Cả hai lần thoát đều đo `UI probe`. Hai ca này dùng nguồn giả lập, kiểm tra cửa sổ có nhận thông điệp trong khi chờ hủy. Đo riêng độ trễ khung hình bằng `inputToPresentP95`.
- `desktop_responsiveness` thao tác với thư viện 30.000 bài. Đọc `response-metrics.json` để phân biệt thời gian chạy lệnh (`commandP95`, `commandP99`) với thời gian từ lúc ứng dụng nhận đầu vào đến khi hàm `Present` trả về (`inputToPresentP95`, `inputToPresentP99`). Nhiều sự kiện có thể dùng chung một khung hình. `longestInputWait` tách thời gian chờ bộ đệm và bộ hẹn giờ trước khi vẽ. Các thông điệp lồng nhau có thể trùng thời gian.
- `desktop_remix_versions` tạo 900 phiên bản cho một bài và đặt tên **Warm (901)** cho một bản của bài khác. Ca này cuộn tới cuối danh sách, quay lại đầu, bấm **Duplicate** rồi **Save**. Nhật ký đo riêng thời gian gửi sự kiện nhấn và nhả chuột. Sau khi đóng ứng dụng, bài thử đọc lại SQLite để xác nhận tên **Warm (901)** vẫn dùng được cho bài đầu, giữ đúng thông số và không tự ghim.
- Muốn tìm nút ít bấm nhưng chậm, sắp `commandsByControl` theo `max` và xem cả `samples`. `type` là mã `Act` trong [ui.h](../../src/ui/ui.h) của cùng bản dựng. `operation` phân biệt lệnh con của Deck, Listen, Devices, Nav và Peek. Báo cáo chỉ ghi mã thao tác, không lưu truy vấn hoặc tên bài.
- Trong mỗi mục của `commandsByControl`, `singleCommandFrames` chỉ đếm khung có đúng một lệnh được đo kể từ mốc đầu vào sớm nhất. Hai trường `inputToPresentP95` và `inputToPresentMax` tính trên các khung đó. `bufferWaitMax` đo lần chờ bộ đệm lâu nhất, có thể ở khung khác với `inputToPresentMax`. Nếu số khung bằng 0 thì không có mẫu để kết luận. Phép đo dừng ở `Present`, trước khi xác nhận điểm ảnh đã xuất hiện trên màn hình.
- `desktop_catalog_actions` dùng danh mục giả lập 2.500 dòng. Trong `catalog-actions.json`, `batchMax` đo lượt xử lý công việc chia nhỏ dài nhất trên luồng giao diện. `catalogReadyP95` tính cả thời gian xếp hàng đến khi chuẩn bị xong danh sách mã bài, trước khi áp dụng lệnh. `desktop_catalog_close` kiểm tra đóng ngay sau Shuffle và Add all, rồi đọc lại hàng đợi, thứ tự gốc, bài trùng và vị trí phát.

## Thiết bị âm thanh

- `audio_devices` thử các đầu ra trùng tên, hai micro độc lập, đổi mặc định, mất kết nối, cắm lại và chuyển giữa DJ cue và Mirror main. Phần liệt kê thật đọc danh sách Windows mà không mở luồng thu.
- `aux_output` dùng hai thiết bị mô phỏng, bộ giải mã thật và tệp stereo do `test_signals` tạo. Kiểm tra mức Phones và Blend, tiếng nghe trước khi hạ fader về 0, đổi đường trong khi driver chặn, khôi phục sau lỗi, ngắt tai nghe, dữ liệu cũ và trạng thái phát.
- `microphone_controls` dùng thiết bị mô phỏng để thử chuyển nguồn khi đang mở hoặc đóng, lỗi ID, tắt tiếng và tách đầu ra giọng hát. `desktop_microphone` dùng trình phát liên kết với thiết bị thu mô phỏng.
- `desktop_settings` và `desktop_settings_compact` mở đủ năm mục, kiểm tra phím Esc và đọc lại lựa chọn Mirror main trong hồ sơ. Các bài thử Remix và phòng hát cũng mở bảng từ chính thanh công cụ.
- Kiểm tra tùy chọn trên máy có ít nhất hai đầu ra đang hoạt động bằng `devices_test.exe --render` sau khi chạy `test_signals`. Kiểm tra này đổi cặp thiết bị trong lúc phát và giữ âm lượng riêng của trình phát ở 0. Muốn xác nhận âm thanh bằng tai, thử riêng với hai thiết bị ở âm lượng phù hợp.

## Bàn phím tiếng Việt trên Windows

- Chạy `ctest -R "^input$" --output-on-failure` trong thư mục build. Bài thử kiểm tra 48 vị trí phím, cả nhấn và nhả, nhả khi giữ Alt, Ctrl + /, Shift + /, AltGr, phím số phụ, Unicode, tìm kiếm và Enter khi đang ghép dấu. Các phím trong RichEdit và cửa sổ con được xử lý riêng.
- Chạy `input_test.exe --installed` để kiểm tra hồ sơ tiếng Việt đã bật trong Windows bằng thông báo phím nội bộ. Một số bộ gõ bỏ qua các thông báo này. Mã 77 cho biết chưa thử được phần gõ thật.
- Khi máy đang rảnh, `input_test.exe --installed --type` gửi phím qua luồng nhập của Windows. Bài thử kiểm tra cửa sổ và ô nhập đang nhận phím trước mỗi lần gửi. RichEdit phải ghép đúng `tiếng việt`. Sau đó cửa sổ chính phải nhận đủ cả lúc nhấn và nhả `ZXAH17`. CTest mặc định không gửi phím qua Windows.
- Trong `desktop_remix` và `pulse_playback`, gửi `VK_PROCESSKEY` với mã quét thật cho Cue, Pad FX và Z/X. Kiểm tra riêng thao tác giữ pad thứ hai, nhả pad thứ nhất khi giữ Alt và đổi cửa sổ khi vẫn giữ phím.

## Môi trường và cách chạy

Windows 11 Home Single Language 10.0.26300, Intel Core i5-12500H, RAM 16 GB. Thiết bị phát mặc định khi kiểm tra là G25F2 (NVIDIA High Definition Audio). Bản Release dùng MSVC 19.44, Ninja, 48 kHz stereo float, WASAPI shared. Các lượt phát tự động đặt âm lượng riêng của bộ phát về 0.

Trong x64 Native Tools Command Prompt, chạy từ thư mục gốc. Thay đường dẫn nhạc bằng một bài local dài hơn 30 giây. Máy kiểm thử dùng cache nguồn và FFmpeg SDK 9.1 đã có trên máy qua YADA_SOURCE_CACHE và YADA_FFMPEG_ROOT.

```bat
cmake -S . -B out -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build out --parallel 7
ctest --test-dir out -C Release --output-on-failure
out\desktop_test.exe "%CD%\out\bin\YadaMusic.exe" --remix
out\desktop_test.exe "%CD%\out\bin\YadaMusic.exe" --gestures
out\desktop_test.exe "%CD%\out\bin\YadaMusic.exe" --gestures-compact
out\audio_test.exe --soak "D:\Music\song.mp3" 605
out\audio_test.exe --soak "D:\Music\song.mp3" 605 9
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
