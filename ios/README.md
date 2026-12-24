# YadaMusic cho iPhone và iPad

Bản thử nghiệm 0.2.0 dùng SwiftUI, chạy độc lập trên iOS và iPadOS 18 trở lên. Mở `YadaMusic.xcodeproj` trong Xcode 26.1 trở lên, chọn scheme **YadaMusic** và chạy trên Simulator. Khi chạy trên thiết bị thật, chọn Team và đổi bundle ID mẫu `com.yadamusic.ios` nếu cần. Project không có thư viện bên ngoài.

Gói [0.2.0 cho Simulator](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0) chứa ứng dụng chưa ký dành cho Simulator trên Mac. Để cài lên iPhone hoặc iPad thật, hãy build và ký bằng Xcode từ mã nguồn.

## Nghe nhạc

1. Trong **Nghe**, chọn **Nhập nhạc** và chọn một hoặc nhiều tệp âm thanh trong Tệp. Ứng dụng sao chép từng tệp vào Application Support, đọc thông tin và ảnh bìa, bỏ qua tệp trùng nội dung. Việc này cần thêm dung lượng trên thiết bị.
2. Chạm một bài để phát theo thứ tự đang xem. Vuốt sang phải để phát tiếp, vuốt sang trái để yêu thích. Nhấn giữ hoặc dùng nút ba chấm để chia sẻ tệp, thêm vào playlist hay xóa bản sao trong thư viện.
3. Chạm tên bài hoặc kéo thanh phát nhỏ lên để mở **Đang phát**. Kéo ảnh bìa hoặc tay nắm xuống để thu về. Vuốt trái hoặc phải trên bìa hay thanh phát để đổi bài. Nút lùi vẫn phát lại từ đầu nếu đã nghe quá ba giây. Dùng nút ba chấm để chỉnh tốc độ, biểu tượng danh sách để chỉnh hàng đợi và biểu tượng lời thoại để chọn LRC cho riêng bài đang mở.
4. LRC cần mã hóa UTF-8, tối đa 2 MiB và 20.000 mốc. Chạm một dòng để tua, cuộn để đọc tự do, chọn **Theo dõi lời** để trở lại. Độ lệch dương đưa lời lên sớm hơn, mỗi bước 50 ms. Mốc từng từ được gộp theo dòng.

## Điều hướng

Bốn tab **Nghe**, **Khám phá**, **Thư viện** và **Tìm kiếm** có lịch sử điều hướng độc lập trong phiên. Mục **Mở lại** lưu tám album, nghệ sĩ hoặc playlist vừa xem giữa các lần mở ứng dụng. **Đã nghe gần đây** chỉ lưu bài đã phát. Khi khởi động lại, ứng dụng khôi phục hàng đợi và vị trí ở trạng thái tạm dừng.

Thiết kế dùng [thanh tab theo HIG](https://developer.apple.com/design/human-interface-guidelines/tab-bars), thanh bên thích ứng trên iPad và [phần điều khiển phát gắn với thanh tab](https://developer.apple.com/documentation/swiftui/view/tabviewbottomaccessory(isenabled:content:)) từ iOS 26.1. Trên các phiên bản trước, trình phát nhỏ nằm trong vùng an toàn phía trên thanh tab. Hiệu ứng chuyển cảnh tuân theo cài đặt Giảm chuyển động. Biểu tượng sử dụng logo gốc của dự án trong gói [Icon Composer](https://developer.apple.com/documentation/xcode/creating-your-app-icon-using-icon-composer).

Bìa bài hát hòa vào nền bằng mặt nạ chuyển sắc. Nền lấy màu từ ảnh thu nhỏ 6 × 6 điểm ảnh, chuyển chậm hơn bìa khi vuốt. Khi bật Giảm chuyển động, thao tác kéo và vuốt vẫn hoạt động bằng chuyển độ mờ. Bài thiếu ảnh dùng màu ổn định theo mã bài.

## YouTube Music

- Vào **Khám phá → Lưu liên kết YouTube Music**. Dán liên kết HTTPS của bài, playlist, album hoặc nghệ sĩ. Với liên kết có cả bài và danh sách, chọn mục cần lưu. Khi dán liên kết bài hay playlist hợp lệ, ứng dụng hỏi YouTube oEmbed lấy tiêu đề công khai. Có thể tự đặt tên khi ngoại tuyến.
- Tìm lại liên kết trong **Tìm kiếm** hoặc **Khám phá**. Chạm dấu ba chấm để lưu, đổi tên, chia sẻ hoặc bỏ lưu. Lịch sử cục bộ chứa tối đa 12 liên kết vừa mở. Mục **Lịch sử** ở hàng trên cùng mở lịch sử của dịch vụ.
- Trong menu một bài cục bộ, chọn **YouTube Music** để tìm theo bài, nghệ sĩ hay album. Ứng dụng chỉ chuyển truy vấn khi bạn chọn thao tác đó. Các liên kết mở bằng ứng dụng hoặc trình duyệt do iOS chọn.
- Tùy chọn cho nhà phát triển trong **Khám phá → Cài đặt YouTube** cho phép nhập khóa YouTube Data API v3 của riêng bạn trong phiên. Khóa được giữ trong RAM, không ghi vào thư viện và chỉ gửi đến youtube.googleapis.com. Hãy giới hạn khóa cho API và ứng dụng iOS của bạn. Sau khi kết nối, chọn một truy vấn để xem video nhạc, kênh, playlist công khai hoặc chuyển khu vực ở mục **Nhạc thịnh hành**. Mỗi lần tìm, xem kênh hoặc tải thêm sẽ dùng hạn mức của dự án. Kết quả là dữ liệu YouTube công khai, không phải bảng xếp hạng cá nhân YouTube Music.
- Các API siêu dữ liệu dùng [search.list](https://developers.google.com/youtube/v3/docs/search/list), [playlistItems.list](https://developers.google.com/youtube/v3/docs/playlistItems/list) và [videos.list](https://developers.google.com/youtube/v3/docs/videos/list). Chưa có đăng nhập Google, đồng bộ thư viện tài khoản, tải xuống hay phát âm thanh YouTube bên trong YadaMusic. Hàng đợi và trình phát trong ứng dụng dùng tệp âm thanh người dùng đã nhập.

Chưa có đồng bộ với máy tính, Listen Together, karaoke, Remix hoặc Pulse.

## Kiểm tra

Trên Mac, chạy `sh ios/check.sh` từ thư mục gốc. Script biên dịch và chạy các kiểm tra Swift độc lập trong `Tests/CoreTests.swift`, kiểm tra plist, rồi build cho Simulator. Các kiểm tra logic chạy trực tiếp bằng Swift và nằm ngoài target ứng dụng.

Trước khi phát hành cần kiểm tra các tình huống sau trên thiết bị Apple.

- Nhập từ iCloud Drive, chọn trùng, chọn tệp hỏng, xóa bản sao và xác nhận tệp gốc còn nguyên.
- Đổi tab khi đang tìm kiếm, mở playlist rồi quay lại, thử màn hình nhỏ, iPad chia cửa sổ, chữ lớn, VoiceOver, Giảm chuyển động và giao diện tối.
- Kéo nhẹ rồi thả, vuốt nhanh, đổi hướng, mở từ tab tìm kiếm khi có bàn phím, đổi liên tiếp bài có và không có ảnh, về bài đầu và cuối hàng đợi.
- Thử liên kết có tham số chia sẻ, liên kết sai tên miền, mất mạng, playlist riêng tư, tìm có dấu, mở kênh và phân trang bằng khóa thử nghiệm được phép.
- Tua khi đang tạm dừng, phát lặp, kéo đổi thứ tự giữa hai lượt của cùng một bài, khóa máy, rút tai nghe, nhận cuộc gọi và chuyển AirPlay.
- Nhập LRC, chỉnh độ lệch, chuyển bài khi đang xem lời và mở lại ứng dụng để kiểm tra trạng thái khôi phục.
