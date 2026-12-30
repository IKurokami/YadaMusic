# YadaMusic Remix — Đặc tả triển khai cho YadaMusic trên Windows

Trạng thái đề xuất, chưa triển khai. Giao agent thực hiện toàn bộ P1–P5 theo thứ tự. Các thông số DSP và mục tiêu hiệu năng dưới đây là giá trị đề xuất, cần đo khi triển khai. UI dùng tiếng Anh như ứng dụng hiện tại.

## 1. Trải nghiệm cần đạt

Đang nghe một bài, người dùng mở **Remix**, chọn **Slowed + Reverb**, kéo trên bìa đến 0.82× và 32% vang, giữ **Compare** để nghe bản gốc tại cùng vị trí, rồi lưu thành “Sau nửa đêm”. Lần sau họ mở **My Versions**, chọn bản đó hoặc đặt làm mặc định cho riêng bài này. Bài tiếp theo dùng thiết lập riêng. Tệp gốc, hàng đợi, lượt nghe, yêu thích và lời bài hát vẫn thuộc cùng một bài.

Hỗ trợ nhạc trên máy và YouTube Music sau giải mã qua pipeline hiện tại. Chỉ xử lý phát trực tiếp. Không ghi đè, xuất, tải thêm bản nhạc, đồng bộ đám mây hay tạo bài hát giả. Karaoke dùng xử lý stereo cục bộ. Không yêu cầu dịch vụ AI.

## 2. Giao diện và tương tác

- Thêm **Remix** trong Now Playing và liên kết cùng đích từ Equalizer. Khi hẹp, đưa vào More. Không có bài thì vô hiệu hóa và hiện “Play a song to remix it”. Khi pause vẫn cho chỉnh, không tự phát.
- Dùng panel cùng hệ thống surface, màu từ ảnh bìa và chuyển động của app. Từ trên xuống gồm Back, Remix, tên bài, bìa tương tác, giá trị tốc độ và độ vang, dải preset cuộn ngang, nhóm điều chỉnh, My Versions và thanh cố định **Compare · Reset · Save as**. Giữ play/pause, seek và next. Cửa sổ nhỏ cho cuộn phần giữa, giữ thanh hành động truy cập được.
- Chọn preset áp dụng ngay từ cấu hình trung tính, thay toàn bộ tham số Remix trước đó. Chỉnh tay đổi nhãn thành “Custom · <preset>”. **Original** bỏ qua Remix, **Resume remix** khôi phục cấu hình vừa nghe. Hiện tên phiên bản hoặc preset đang nghe, dấu • khi chỉnh chưa lưu và đúng tốc độ cả trong compact.
- **Compare** tạm bypass khi giữ chuột, chạm hoặc Space lúc nút có focus. Thả, mất capture, chuyển cửa sổ hoặc đóng panel thì kết thúc so sánh. Không tua, không đổi draft hay ghi DB. **Reset** đưa draft về trung tính 1× và tắt các hiệu ứng Remix, có Undo. **Original** trả về cấu hình phát thông thường, kể cả Speed Up đã đặt trước đó.
- Ngoài panel, giữ bìa 0,55 giây vẫn mở Preview theo EXPRESSIVE.md. Trong panel, kéo trên bìa để chỉnh. Sau ngưỡng 6 DIP, capture một con trỏ, khóa cuộn và thao tác kéo khác. Với W,H là kích thước bìa khi bắt đầu, speed = clamp(s0 + 0.80 × dx/W, 0.70, 1.50), wet = clamp(w0 − 100 × dy/H, 0, 60). Làm tròn tới 0.01× và 1 điểm %. Kéo chéo chỉnh cả hai. Chỉ thay đổi trục đã vượt ngưỡng. Thả giữ giá trị, Esc hoặc mất capture khi kéo khôi phục giá trị đầu. Thiếu ảnh vẫn thao tác được. Hiện giá trị và hướng kéo trên bìa.
- Mọi thao tác có nút hoặc slider thay thế. Tab theo thứ tự đọc, phím mũi tên chỉnh từng bước, Home/End tới biên, Enter chọn, Esc đóng lớp trên cùng. Dùng UI Automation cho tên, giá trị, trạng thái chọn, disabled và thông báo lỗi. Không chiếm phím phát nhạc khi nhập tên.

## 3. Quy tắc trạng thái

1. Phân biệt cấu hình chung Effects, bản lưu bất biến đến khi Update, draft trong RAM và cấu hình thực sự được phát. Dùng một hàm resolve chung cho UI, nguồn hiện tại và nguồn chuẩn bị. Mỗi lần phát có occurrence riêng, kể cả hai mục trùng Id liên tiếp.
2. Khi bắt đầu lượt phát, ưu tiên bản được chọn rõ ràng cho lượt đó, tiếp đến mặc định của bài, cuối cùng Original. Khi đang nghe, Compare ưu tiên cao nhất rồi lựa chọn Original hoặc draft của lượt hiện tại. Dừng Compare trả đúng trạng thái trước. Mở panel để xem không đổi âm thanh.
3. Draft có hiệu lực cả khi đóng panel. Lưu tạm theo Id đến khi thoát app, không tự áp lại khi quay lại bài. Hiện **Restore draft** nếu có. Chọn preset hoặc nạp bản khác có Undo một bước. Đổi bài khi đang kéo hủy kéo, không áp lên bài mới. Nếu hộp lưu đang mở, cố định tên bài và Id ban đầu.
4. Khi Remix hoạt động, tốc độ Remix thay thế tốc độ chung, không nhân hai hệ số. EQ 10 băng, normalize, âm lượng và limiter vẫn theo cơ chế chung. Bass Remix khi có giá trị thay thế boost chung của nguồn đó, không cộng dồn. Khi không override thì kế thừa. Không sửa prefs chung. Equalizer hiển thị trạng thái override và lối tắt tới Remix, ghi rõ thay đổi chung nào sẽ chỉ nghe thấy sau khi tắt Remix.
5. Seek, pause, đổi thiết bị và mở lại panel giữ lựa chọn hiện hành. Stop kết thúc lượt. Khởi động lại chỉ áp bản được đặt mặc định. Xóa mặc định không xóa bản lưu. Nếu lưu thất bại, tiếp tục phát và giữ draft để thử lại.

## 4. Preset và xử lý âm thanh

Cấu hình trung tính gồm speed 1.00×, liên kết cao độ với tốc độ, wet 0%, decay 1.8 s, mọi module khác tắt, bass kế thừa. Chọn một preset nền, có thể kết hợp các module qua **Advanced**. Bật lại module khôi phục giá trị lần cuối trong draft. Lưu cả giá trị và trạng thái bật.

| Preset | Giá trị khi chọn | Cách kiểm tra bằng tai |
|---|---|---|
| Slowed + Reverb | 0.85×, linked, wet 25%, decay 2.4 s | Giọng trầm hơn, đuôi vang tan đều |
| Nightcore | 1.25×, linked | Nhanh và cao hơn như Nightcore có sẵn |
| Underwater | Low-pass 900 Hz, Q 0.707, wet 18% | Giảm âm cao rõ rệt |
| Vintage | High-pass 120 Hz, low-pass 6 kHz, drive 20%, noise −48 dBFS | Ấm, hẹp dải, tiếng nền nhẹ |
| 8D Audio | Orbit 0.10 Hz, depth 65% | Âm trường dịch trái phải theo chu kỳ, gợi ý dùng tai nghe |
| Karaoke | Center reduction 75%, dải 150 Hz–8 kHz | Giọng ở giữa nhỏ hơn, nhạc hai bên còn nghe được |
| Bass Boost | Override +6 dB | Trầm rõ hơn, không vỡ tiếng |

- Speed 0.70–1.50× bước 0.01, công tắc **Keep pitch**. Tái sử dụng SoundTouch, linked dùng setRate, giữ cao độ dùng setTempo, đưa nhánh còn lại về 1 khi không ghép nhịp. Giá trị 1× dùng đường đọc bình thường. Giữ giới hạn 1.05–1.50× bước 0.05 của điều khiển cũ. Kiểm tra chỗ giả định tốc độ luôn ≥1.
- Reverb stereo dùng mạng delay có damping và feedback ổn định, wet 0–60%, decay RT60 0.3–6 s bước 0.1. Wet 0 bypass tuyệt đối. Làm mượt tham số, không cấp phát lại khi kéo. Fade đuôi theo chính nguồn, không kéo dài duration hoặc để vang sang bài sau khi seek/skip.
- Underwater chỉnh cutoff 300–5000 Hz theo thang log. Vintage chỉnh drive 0–100% bằng soft saturation có bù gain và noise từ Off hoặc −60 đến −36 dBFS. Noise riêng từng kênh, có gate khi nguồn im lặng, không phát lúc pause, EOF hay buffering.
- 8D dùng auto-pan equal-power có bù mức tại tâm, giữ tín hiệu stereo, không đảo cực. Rate 0.03–0.30 Hz bước 0.01, depth 0–100%. Depth 0 bypass. Không quảng bá mô phỏng HRTF.
- Karaoke giảm thành phần Mid trong dải đã chọn, giữ Side và phần ngoài dải. Strength 0–100%. Hiện “Reduces centered vocals. Some instruments may also fade.” Với mono hoặc dual mono đã xác định, bỏ qua và báo “Stereo required”. Không hứa tách sạch giọng. Không thay đổi logic highlight lyrics trong karaoke.h.
- Bass 0–12 dB bước 1, dùng đặc tính bộ lọc cũ. Phân biệt 0 dB với Inherit. Nếu tách boost khỏi EQ sau mix, bảo toàn đường cũ khi Remix tắt.

## 5. Tích hợp pipeline

- Đọc src/audio/audio.h, audio.cpp, speed.h/.cpp, dsp.h và output.cpp trước khi sửa. Hiện PlaybackReader riêng từng nguồn, hai nhánh crossfade dùng chung fx.speed, EQ sau mix và PeakLimiter ở output. Đề xuất thêm RemixParams kiểu giá trị và RemixProcessor có bộ nhớ riêng theo reader. Đăng ký file mới vào CMakeLists.txt. Giữ chế độ cũ hoạt động với DB cũ.
- Luồng mỗi nhánh là decode → speed → gain nguồn → karaoke → bộ lọc/drive/noise → bass nếu tách riêng → reverb → orbit → envelope chuyển bài. Sau khi cộng hai nhánh chạy EQ chung một lần, limiter và volume theo output hiện có. Đánh dấu Block.processed khi bất kỳ nhánh nào xử lý. Bypass không thêm latency, không đổi mẫu PCM so với bản cũ khi cùng cài đặt.
- UI gửi snapshot có revision, Id và token lượt phát. Producer lấy bản mới nhất ở biên block, bỏ update cũ, gộp thao tác kéo. Callback thiết bị không đọc SQLite, không I/O, không khóa chờ UI, không tạo buffer hoặc chạy phân tích BPM. Khởi tạo trước buffer theo Audio::rate 48000, stereo float. Làm mượt gain, wet, pan và bypass khoảng 15–30 ms. Tốc độ thay đổi liên tục phải tránh reset bộ xử lý từng mẫu và mất dữ liệu lookahead.
- Dùng PlaybackReader::frame() và tỷ lệ thực từng block cho position, playbackRate, seek, bookmark, lyrics và thông tin hệ thống. Thời gian bài là giây nguồn, thời gian fade là giây nghe thực. Không dùng tốc độ mới để tính lại block cũ. Khi tua hoặc đổi nguồn xóa lịch sử delay/filter, giữ tham số. Pause đóng băng pha. Không để dữ liệu cũ lọt qua generation mới.
- Nạp trước cấu hình bài B cùng Source tiếp theo. A và B có tốc độ, bộ lọc, pha và gain độc lập. Khi B lên chính giữ đúng state và số frame B đã nghe trong overlap. Không phát lại đầu B. Nếu sửa mặc định B trước overlap thì cập nhật nguồn chuẩn bị. Đã overlap thì giữ snapshot B tới khi chuyển xong. Thay hàng đợi hủy công việc cũ theo nextVersion. Không dùng Id đơn lẻ để nhận dạng yêu cầu async.

## 6. My Versions

- Trong panel, liệt kê bản của bài hiện tại, mới cập nhật trước. Mỗi dòng có tên, preset, tốc độ, thời điểm sửa, dấu mặc định và menu **Play · Update · Rename · Duplicate · Set as default / Clear default · Delete**. Play áp tại vị trí hiện tại, giữ trạng thái pause. Save as luôn tạo mới, Update ghi đè có xác nhận. Duplicate đề xuất tên chưa dùng. Delete có Undo khôi phục cả mặc định nếu chưa chọn mặc định khác. Xóa bản đang nghe giữ âm thanh dưới dạng draft.
- Tên Unicode đã trim dài 1–60 ký tự hiển thị, không nhận ký tự điều khiển, trống hoặc trùng trong một bài khi so không phân biệt hoa thường. Báo lỗi ngay tại ô nhập. Save as có tùy chọn “Use by default for this song”, mặc định tắt. Lưu không tự đổi mặc định. Update bản mặc định có hiệu lực cho lần sau.
- Mở rộng src/store.cpp và src/library.h theo cơ chế SQLite sẵn có. Bảng remix_versions gồm version_id INTEGER PRIMARY KEY, track_id INTEGER, name TEXT, name_key TEXT, schema_version INTEGER, params TEXT, created_at và updated_at INTEGER UTC, unique(track_id,name_key). Bảng remix_defaults gồm track_id PRIMARY KEY và version_id. Kiểm tra version thuộc đúng bài. Thao tác nhiều bảng dùng transaction, bind tham số, cùng quy ước chuyển uint64_t Id của store hiện tại. Migration chạy lặp an toàn, không reset prefs.
- Dùng Track.id của thư viện hoặc định danh ổn định của bài ytm theo code hiện có. Không phụ thuộc bài online phải có hàng trong songs. Không lưu URL tạm, cookie, token, PCM hoặc ảnh. Với nguồn thiếu định danh ổn định cho phép nghe thử và giải thích vì sao Save bị tắt. Bài bị gỡ khỏi thư viện giữ bản lưu, chỉ liên kết lại nếu cùng Id. Không đoán theo tiêu đề.
- params chứa snapshot có phiên bản của toàn bộ module, chế độ pitch, preset nền và bass override. Không lưu con trỏ, trạng thái delay, pha hay thiết lập chung. Khi đọc kiểm tra kiểu, số hữu hạn và miền giá trị. Dữ liệu lỗi hoặc schema mới chưa hỗ trợ thì bỏ qua bản đó, giữ nguyên hàng, phát Original và hiện cảnh báo không chặn. Lỗi ghi phải rollback cả mặc định, không báo thành công giả.

## 7. Remix Transition

Đây là tùy chọn riêng trong Settings cạnh Crossfade và có lối tắt từ Remix. Mặc định tắt. Hai lựa chọn **Classic** và **Beat mix** dùng cùng thời lượng Crossfade. Fade 0 tắt cả hai, hiện gợi ý tăng thời lượng. Classic giữ hành vi cũ. Beat mix hoạt động được ngay cả khi hai bài không dùng preset.

1. Phân tích nền tối đa 30 giây cuối A và 30 giây đầu B từ PCM khả dụng. Dùng onset envelope, tự tương quan tìm chu kỳ và ước lượng pha beat. Lưu BPM nguồn, mốc beat theo giây nguồn, độ tin cậy 0–1 và phiên bản thuật toán. Cache theo Id, dấu sửa đổi nếu có và phiên bản. Chỉ dùng dữ liệu stream đã có, không mở kết nối thứ hai để phân tích. Hủy khi thay queue hoặc stop.
2. Điều kiện thử ghép gồm cả hai đoạn có ít nhất 8 beat đáng tin, confidence ≥0.75, non-silent, duration xác định, B sẵn sàng và chênh lệch BPM thực sau Remix ≤4% so với B. BPM thực = BPM nguồn × tỷ lệ phát. Không đủ điều kiện thì dùng Classic ngay, không chờ phân tích, không đổi thứ tự bài.
3. Tạm nhân tempo B với BPM thực A / BPM thực B để khớp nhịp, giữ cao độ B sau Remix. Tách hệ số này khỏi rate liên kết cao độ. Không ghi vào draft. Nếu engine không đáp ứng giới hạn tốc độ thì fallback. Chọn thời điểm bắt đầu B sao cho beat đầu khả dụng của B trùng beat A gần nhất trong cửa sổ fade, chỉ cho phép rút ngắn overlap tối đa một chu kỳ beat. Không cắt đầu B hoặc kéo dài A. Giới hạn overlap theo một nửa thời lượng nghe thực mỗi bài, cần ít nhất 4 beat chồng nhau. Không có phương án hợp lệ thì Classic.
4. Dùng envelope cos/sin equal-power theo tiến độ overlap. Khi A hết, đưa tempo B về giá trị đã chọn trong 4 beat tiếp theo, cập nhật đồng hồ theo tỷ lệ thực. Khóa kế hoạch khi bắt đầu. Thay đổi speed trong overlap thì chuyển mượt về Classic theo tiến độ hiện tại, không nhảy âm lượng hay tua. Seek, skip, repeat-one và đổi queue phải vô hiệu hóa kế hoạch cũ. Giữ hành vi điều hướng sẵn có.
5. Hiện “Beat mix” khi thực sự ghép nhịp, “Crossfade” khi fallback. Không báo lỗi modal vì thiếu BPM. Kiểm tra với click track trước khi nghe nhạc thật.

## 8. Hình ảnh và khả năng tiếp cận

- Dùng hệ thống vẽ hiện có tại src/ui/player.cpp, equalizer.cpp, transport.cpp, gestures.cpp, preview.cpp, settings.cpp, app.h và accessibility.cpp. Đăng ký action, hit-test, focus, navigation và trạng thái đóng giống các panel khác. Theo phong cách Material 3 Expressive của app. Không thêm webview hoặc UI framework mới.
- Slowed dùng chuyển động bìa nhẹ chu kỳ 8 s, Nightcore dùng quầng sáng theo RMS đã làm mượt, Vintage phủ hạt mịn, Underwater dùng lớp màu xanh, 8D dùng cung sáng theo pan, Karaoke nhấn biểu tượng mic, Bass Boost dùng viền theo mức âm. Dùng vùng bìa, không che lyrics, không nháy toàn màn hình. Chỉ gọi là đồng bộ beat khi thực sự có beat.
- Tôn trọng Reduce motion của app và Windows, dùng trạng thái tĩnh thay thế, tắt chuyển động lúc pause hoặc panel bị ẩn. Không dùng màu làm dấu hiệu duy nhất. Không vẽ lại liên tục khi không có thay đổi.

## 9. Thứ tự giao việc

| Giai đoạn | Phạm vi phải hoàn thành | Điều kiện chuyển bước |
|---|---|---|
| P1 | Model, resolve, bypass, speed dưới 1×, reverb, panel cơ bản, Original và Compare | Nghe Slowed và Nightcore, seek và lyrics đúng, đường cũ không đổi |
| P2 | 8D, kéo bìa, Advanced, compact, phím và UI Automation | Kéo mượt, hủy đúng, Preview ngoài panel vẫn hoạt động |
| P3 | SQLite, My Versions, draft, default, nguồn A/B độc lập | Khởi động lại và chuyển bài không lẫn cấu hình |
| P4 | Underwater, Vintage, Karaoke, Bass Boost, toàn bộ hiệu ứng hình ảnh | Đủ bảy preset, kiểm thử tín hiệu và Reduce motion đạt |
| P5 | Beat mix, cache, fallback, đo hiệu năng, tài liệu | Qua toàn bộ kiểm thử bên dưới, báo cáo kết quả thực tế |

Mỗi giai đoạn phải build được và có test hồi quy trước khi tiếp tục. P1–P3 là mốc dùng thử, chưa hoàn thành toàn bộ yêu cầu. Không tạo nút giả hoặc giả lập kết quả phân tích. Nếu làm theo nhiều PR, giới hạn UI ở phần đã hoạt động.

## 10. Kiểm thử và tiêu chí hoàn thành

Bổ sung test vào CMake/CTest theo tests/dsp.cpp, audio.cpp, codec.cpp, stream.cpp, library.cpp, lyric_clock.cpp, input.cpp và fixture tests/signals.cmake. Dùng tín hiệu tạo cục bộ, seed cố định, không yêu cầu tài khoản. Chạy build Release Windows x64 theo cấu hình repo và ctest --test-dir <build-dir> -C Release --output-on-failure. Ghi rõ test bỏ qua và lý do.

| Nhóm | Kịch bản đạt |
|---|---|
| Bypass | So với đường cũ cùng input và prefs, PCM không đổi khi tắt. Bật/tắt liên tục không NaN/Inf, không quá biên sau limiter. |
| Speed | Sine 440 Hz trong 10 s ở 0.80× linked cho khoảng 352 Hz và 12.5 s, Keep pitch cho 440 Hz. Kiểm tra thêm 0.70×, 1×, 1.25×, 1.50×. Sai số tần số ≤2%, thời lượng ≤1% sau trừ padding codec. |
| DSP | Impulse có đuôi reverb suy giảm, wet 0 không đuôi. Low-pass 900 Hz giảm 8 kHz ít nhất 20 dB so với 200 Hz. Orbit 0.10 Hz đổi bên sau 5 s, depth 0 giữ nguyên. Karaoke 75% giảm Mid 1 kHz ≥9 dB, Side thay đổi <1 dB. Bass +6 tăng dải trầm, kiểm tra không nhân đôi. Vintage không phát noise khi im lặng. |
| Đồng hồ | Tua tới giây nguồn 60, đổi tốc độ và pause/resume, lyrics và bookmark bám vị trí nghe, sai lệch với frame phát ≤50 ms sau ổn định. Không đếm lượt mới khi đổi preset. |
| Lưu | DB cũ, tên tiếng Việt, tên trùng, Update, Undo, khởi động lại, DB chỉ đọc, payload lỗi, hai bài cùng tên khác Id và bài online đổi URL. Không mất prefs hoặc rò metadata tạm. |
| Chuyển bài | A 0.8× sang B 1.25×, hai lượt cùng Id, bài ngắn, stream chậm, đổi queue sát EOF. Không phát lặp đầu B, không lẫn đuôi A. Với click 120 và 122 BPM đáng tin, lệch beat ≤40 ms ở ít nhất 4 beat chồng nhau. Với 120 và 140 BPM hoặc im lặng phải fallback. |
| UI | Chuột, cảm ứng nếu có, chỉ bàn phím, mất focus khi Compare, đóng/mở panel, thu nhỏ, đổi bài trong lúc lưu, thiếu ảnh, DPI cao và Reduce motion. |
| Hiệu năng | Đo từ input đến mẫu âm thanh thay đổi, mục tiêu p95 ≤150 ms khi kéo trên máy tham chiếu. Kiểm tra hàng đợi 20 block × 1024 frame ở 48 kHz có thể giữ khoảng 427 ms âm thanh cũ. Nếu vượt ngưỡng, điều chỉnh lượng PCM đã xử lý chờ phát khi tương tác, giữ buffer mạng riêng, không xóa bừa block làm nhảy thời gian. |

Chạy thử ít nhất 10 phút nhạc local với thao tác kéo liên tục từng đợt, thay preset và chuyển bài. So sánh Audio::underruns với baseline cùng máy, mục tiêu không phát sinh underrun mới, không tăng bộ nhớ liên tục. Ghi cấu hình máy, thiết bị, p95, CPU và bộ nhớ. Thử thêm stream bằng fixture và nghe thật nếu có sẵn. Không đánh dấu đạt cho phần chưa đo.

Khi bàn giao, cập nhật README.md, EXPRESSIVE.md và CHANGELOG.md theo tính năng thực tế. Báo cáo file đã sửa, cách chạy, kết quả từng nhóm test, giới hạn Karaoke và các trường hợp Beat mix chuyển sang Classic. Chỉ đánh dấu hoàn thành khi cả P1–P5 có bằng chứng kiểm tra.
