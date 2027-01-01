# Remix thủ công trong YadaMusic Full 2.8.1

Bản Windows x64 Full đi kèm các tập lệnh trong thư mục `studio` cạnh `YadaMusic.exe`. Bạn có thể thu hai bản gốc trước khi cài bộ tách tiếng. Để chuẩn bị stem và xuất bản thu, cài [uv](https://docs.astral.sh/uv/), mở PowerShell tại thư mục Full có quyền ghi và chạy lệnh sau.

```powershell
.\studio\prepare-performance.ps1
```

Lệnh này tạo môi trường Python 3.13 bằng uv, tải các thư viện và sáu tệp mô hình, rồi kiểm tra SHA-256. Nếu tải bị gián đoạn sau khi tạo môi trường, chạy lại với `-Resume`. Để kiểm tra mà không tải, dùng `-VerifyOnly`.

Bộ tách tiếng chạy trên CPU trong tiến trình riêng khi bấm Prepare. Một lần chuẩn bị có thể lâu hơn thời lượng bài, đặc biệt ở chế độ Fine. Nên chuẩn bị trước khi biểu diễn.

## Bắt đầu

1. Phát một tệp nhạc trên máy. Nhấn **Ctrl + R → Decks**, chọn biểu tượng thanh trượt đầu tiên để vào **Manual**.
2. Dùng **Find tracks** và **Load B** chọn tệp thứ hai. Đảm bảo cả hai deck dùng tệp cục bộ mà bạn có quyền sử dụng. Phát thử với âm lượng nhỏ.
3. Vào **Stems → Deck A → Prepare**. Đợi xong rồi chọn **Deck B → Prepare**. Có thể bỏ qua bước này để ghi trực tiếp hai bản gốc. Chọn **Standard** cho một lượt HTDemucs hoặc **Fine** cho tổ hợp bốn mô hình HTDemucs FT. Sau khi đổi chế độ hãy bấm Prepare lại.
4. Đưa crossfader vào giữa, phát cả hai bên và dùng Sync nếu muốn. Kiểm tra vạch nhịp bằng tai. Có thể dùng Tap để sửa BPM. Hệ thống ước lượng tông và mã Camelot từ phổ âm thanh. Next bar và các mốc chuyển đoạn dựa trên phách mạnh và thay đổi năng lượng, có thể thiếu mốc hoặc nhận nhầm.
5. Nhấn **Record** để ghi. Nút **Stop** kết thúc bản thu và mở Export. Thay đổi bài A hoặc rời chế độ Manual có thể kết thúc bản thu. Dừng ghi trước khi thay bài.

## Thao tác gợi ý

- **Đổi giọng giữa hai deck.** Sau khi hai deck đã chuẩn bị, bấm Swap Voice trên A để tắt giọng A và giữ giọng B. Bấm lại để đảo hai mức giọng. Crossfader và âm lượng từng deck vẫn chi phối kết quả. Các nút Swap Drums, Bass và Music hoạt động tương tự.
- **Tạo khoảng trống cho trống.** Bật Sidechain để trống trên cùng deck làm giảm Bass và Music. Chọn Tone để chuyển qua Air, Warm hoặc trung tính. Chọn Echo trên một lớp, dùng Vocal chop để ngắt giọng theo nhịp. Reset trả các điều khiển stem của deck đã chọn về ban đầu.
- **Chơi lại một đoạn ngắn.** Phát ít nhất bốn phách sau khi mở Pads hoặc sau khi tua. Chọn một trong tám lát của bốn phách vừa qua. Thử Roll, Backspin, Brake, Echo hoặc Gate FX. Bật Slip jog để vị trí phát tiếp tục tiến trong khi kéo mâm đĩa và trở lại khi thả.
- Khi mở bảng điều khiển và bật phím DJ, dùng **Ctrl + Shift + A/B** để chọn deck, **Ctrl + Shift + 1–8** để kích lát và **Ctrl + Shift + R** để ghi hoặc dừng. Xem thêm [phím DJ, hot cue, sample và pitch](guides/REMIX.md).

## Nghe lại và xuất

Trong Export, dùng hai nút mũi tên để chọn bản thu. Kéo đầu trái và phải trên thanh thời gian hoặc chỉnh In và Out mỗi lần 0,25 giây. Nhấn vào khoảng thời gian giữa các nút để bỏ cắt đầu cuối. Muốn bỏ một đoạn ở giữa, đặt In và Out quanh đoạn đó rồi nhấn **Remove In to Out**. Undo cut phục hồi đoạn đã bỏ. Một lần xuất hỗ trợ một đoạn cắt giữa. Các lựa chọn cắt chỉ áp dụng khi xuất và được đặt lại khi đổi bản thu.

- **Listen** tạo WAV và mở bằng trình phát mặc định của Windows. **Videos** mở thư mục Videos của Windows, bên trong thư mục con YadaMusic chứa các bản thu và tệp xuất.
- **MP4** dựng lại hai deck từ các thao tác ghi được và âm thanh master. Chọn 16:9 hoặc 9:16, 1080p, 1440p hay 2160p và 30 hoặc 60 fps. Mặc định dùng H.264 và AAC. Có HEVC và AV1 bằng CPU, hoặc H.264 qua NVENC, Intel QSV hay AMD AMF nếu GPU và trình điều khiển hỗ trợ. Nếu mã hóa phần cứng lỗi hãy chọn H.264.
- **WAV** và **FLAC** xuất stereo 24 bit 48 kHz. Master bật nén nhẹ. Limiter luôn hoạt động khi xuất. Âm lượng nghe của Windows, tai nghe cue và micro monitor không nằm trong đường ghi master.
- Bản thu giữ master stereo và lịch sử thao tác, không lưu tám kênh riêng để phối lại. Giữ nguyên thư mục Take để xuất lại. Tệp session.json có đường dẫn cục bộ và tên bài, chỉ chia sẻ tệp xuất nếu cần giữ riêng các thông tin này. Ảnh bìa được đọc lại từ tệp nguồn khi dựng video.

Khi xuất MP4, Studio giải mã thử AAC ở tần số gấp bốn lần và đo đỉnh thực ước tính. Nếu vượt −1 dBTP, Studio giảm mức tín hiệu trước bộ mã hóa rồi mã hóa lại từ master. Hình chỉ được dựng một lần. Bản FLAC và WAV giữ đường xuất riêng.

## Căn thời gian từng câu hát khi dựng ngoại tuyến

Tác vụ `warp` trong `studio/performance.py` xử lý một câu liên tục qua nhiều mốc, để đặt phụ âm vào phách và dành thêm thời gian cho nguyên âm ngân. Đây là công cụ dòng lệnh của Studio. Hai deck trực tiếp vẫn dùng SoundTouch. Cài Rubber Band 4 CLI trong PATH hoặc đặt bộ thực thi cùng thư viện đi kèm ở `studio/rubberband/rubberband-r3.exe`. Chỉ cần bộ này khi kéo thời gian độc lập với cao độ, giữ âm sắc hoặc dùng mốc nội bộ.

Lưu ví dụ dưới đây thành `warp.json` cạnh một tệp WAV stereo 48 kHz dài ít nhất 4 giây. Các đường dẫn tương đối tính từ thư mục chứa yêu cầu.

```json
{
  "op": "warp",
  "source": "voice.wav",
  "output": "voice-fit.wav",
  "range": [48000, 192000],
  "length": 158400,
  "anchors": [[24000, 24000], [96000, 107520]],
  "semitones": 1,
  "formants": true,
  "fade_ms": [8, 45]
}
```

Trong thư mục YadaMusic Full có sẵn bộ xử lý, chạy lệnh sau với đường dẫn đến yêu cầu.

```powershell
& .\studio\engine\Scripts\python.exe -I .\studio\performance.py "D:\Set\warp.json"
```

- `range` lấy từ mẫu đầu tới trước mẫu cuối. `length` là số khung mẫu stereo đầu ra. Mỗi giây ứng với 48.000 khung mẫu.
- Mỗi phần tử `anchors` là cặp mốc nguồn và đích tính từ đầu câu. Bỏ qua hai đầu mút. Các mốc phải tăng trên cả hai trục. Tỉ lệ thời gian mỗi khoảng từ 0,25 đến 4. Nên nghe lại ở tốc độ thật, nhất là khi hai mốc rất gần nhau.
- `semitones` cho phép từ −12 tới +12 bán âm, kể cả số lẻ. `formants` yêu cầu giữ âm sắc khi đổi cao độ. `fade_ms` làm mềm đầu và cuối câu theo mili giây.
- Để lấy riêng một lớp từ tệp 8 kênh của Prepare, thay `source` bằng đường dẫn tệp đó và thêm `"stem": "vocals"`. Có thể chọn `drums`, `bass` hoặc `music`. Với tệp âm thanh stereo, bỏ trường `stem`.
- Đầu ra là WAV float32 stereo 48 kHz mới. Có thể dùng làm nguồn cho deck hoặc xếp vào tệp âm thanh theo thời gian biểu diễn trong [dự án hai deck](deck-export.md). Nếu đã có tệp cùng tên, Studio giữ nguyên tệp cũ và ghi lỗi vào `engine.log` cạnh yêu cầu.

## Số đo trên máy thử

- Với 18 giây xung nhiễu thử ở 120 BPM, Fine chạy trên CPU mất 113,4 giây khi máy đang build. Bốn lớp cộng lại lệch tối đa khoảng 0,00000003 so với tín hiệu vào do lớp Music được bù phần dư. Chỉ số này kiểm tra việc ghép lớp, không đánh giá độ sạch giọng trên bản nhạc thật.
- Khi dùng lại cache trong tiến trình đã chạy, riêng thao tác kiểm tra và đọc thông tin cache mất khoảng 2,3 ms. Mở từ giao diện còn có chi phí khởi tạo tiến trình.
- Thử chuyển nhật ký thao tác mô phỏng một giờ ở 60 fps thành 216.000 dòng khung hình mất 6,86 giây. Peak working set của tiến trình Python từ 19,38 lên 19,73 MiB. Số này chỉ đo bước tạo lịch khung hình. Dựng hình, xử lý âm thanh, tách stem và mã hóa video tiêu thụ tài nguyên riêng.
- Bài thử qua ứng dụng ghi hai deck, solo, chỉnh crossfader, roll, slice và xuất MP4 1080p30. Âm thanh dài 3,26 giây, video có 98 khung hình. Sau khi mở lại và bỏ 0,5 giây, WAV còn 2,76 giây. Chưa kiểm thử AMD AMF hay biểu diễn dài bằng nhạc thật.

## Tài nguyên và kiểm thử

Mỗi phút stem chiếm khoảng 88 MiB, mỗi phút master khoảng 22 MiB. Bộ nhớ đệm tại `Remix/stems` trong thư mục hồ sơ phụ thuộc tệp gốc, thời điểm sửa và mô hình. Có thể xóa thư mục cache này sau khi đóng ứng dụng để thu hồi dung lượng. Mỗi tệp chuẩn bị dài từ 1 giây đến 20 phút. Xem `Remix/engine.log` trong hồ sơ nếu có lỗi. Chỉ mở thư mục Take do chính mình ghi.

Khi phát triển, chạy các lệnh dưới đây từ repo sau khi build và cài Full vào `out/Full`. Môi trường uv phụ thuộc Python trên máy tạo môi trường. Hãy chạy trình chuẩn bị trên từng máy.

```powershell
./tools/prepare-performance.ps1 -Full out/Full
./tools/prepare-performance.ps1 -Full out/Full -VerifyOnly
ctest --test-dir out/startup-full -R '^(dsp|geometry|performance_capture)$' --output-on-failure
py tests/record_performance.py out/Full/YadaMusic.exe
```

Bài thử tích hợp cần Pillow, ffprobe và thiết bị âm thanh. Nó tạo tín hiệu kiểm tra trong hồ sơ tạm, chạy ẩn và tắt tiếng, xuất MP4, rồi mở lại để kiểm tra WAV đã cắt. Xem [định dạng dự án dòng lệnh](deck-export.md) nếu cần dựng từ kịch bản có sẵn.
