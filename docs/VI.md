# Kho plugin YadaMusic 2.8.1 trên Windows

## Tải đúng plugin cần dùng

1. Mở **Plugins → Discover**. Danh sách có sẵn khi ngoại tuyến. **Refresh catalog** chỉ tải chỉ mục có chữ ký từ GitHub.
2. Chọn plugin và đọc các quyền. Bạn có thể xem mã nguồn trên GitHub trước khi cài. Bấm **Get** để xem xác nhận. Chỉ khi bấm **Download and enable**, ứng dụng mới tải gói đã chọn, kiểm tra chữ ký và mã băm rồi bật plugin.
3. Vào **Installed** để tùy chỉnh hoặc tắt. Tắt giữ lại tệp và cài đặt. Bật lại dùng tệp đã kiểm tra trên máy. Nếu thiếu tệp, hãy gỡ rồi cài lại.
4. Chọn gỡ cài đặt và xác nhận để xóa phiên bản hiện tại và bản dự phòng, tùy chọn, phiên đăng nhập và dữ liệu riêng của plugin. Nếu Windows đang giữ tệp, ứng dụng sẽ thử lại sau khi tác vụ kết thúc hoặc ở lần khởi động sau.

Plugin C++ có cùng quyền Windows với ứng dụng. Hãy kiểm tra mã nguồn và quyền trước khi cài. Plugin từng đi kèm phiên bản cũ sẽ chờ bạn tải lại. Bạn có thể giữ tùy chọn cũ khi cài hoặc gỡ để xóa chúng. YadaMusic giữ nguyên dự án Studio do bạn tạo, tệp nhạc gốc, thư viện bên ngoài, tài khoản trực tuyến và các bản ZIP bạn tự lưu.

## Danh sách

| Plugin | Phiên bản | Hỗ trợ | Chức năng |
|---|---|---|---|
| [Discord Rich Presence](../plugins/native/native-discord) | 1.0.1 | Full + Lite | Hiện trạng thái nghe nhạc trên Discord. |
| [Spotify](../plugins/native/native-spotify) | 0.5.0 | Full + Lite | Duyệt Spotify và phát bản khớp từ máy hoặc YouTube Music. |
| [Titlebar Volume](../plugins/native/native-titlebar) | 1.1.0 | Full + Lite | Xem âm lượng và tắt tiếng trên thanh tiêu đề. |
| [Yada Fonts](../plugins/native/native-fonts) | 1.1.0 | Full + Lite | Chọn phông cho giao diện, tiêu đề, tên bài và lời nhạc. |
| [Yada Remote](../plugins/native/native-remote) | 1.3.0 | Full + Lite | Dùng trình duyệt trong mạng nội bộ để điều khiển phát nhạc. |
| [Yada Scrobbler](../plugins/native/native-scrobbler) | 1.2.0 | Full + Lite | Lưu lịch sử riêng, tùy chọn đồng bộ Last.fm hoặc ListenBrainz. |
| [Yada Smart Mix](../plugins/native/native-smart-mix) | 1.1.0 | Full + Lite | Tạo danh sách phát theo quy tắc và lịch sử nghe. |
| [Yada Visualizer](../plugins/native/native-visualizer) | 1.1.0 | Full + Lite | Chọn hiệu ứng phòng nghe. Karaoke cần Full. |
| [YouTube Comments](../plugins/native/native-youtube-comments) | 1.1.0 | Full + Lite | Đọc bình luận của bài nhạc YouTube được hỗ trợ. |
| [B-2 Spirit](../plugins/entries/b2-spirit) | 1.1.0 | Full | Thêm máy bay và chuyển động khi làm mới. |
| [osu](../plugins/native/native-osu) | 1.3.0 | Full | Duyệt beatmap trên máy và mở Pulse. |

## Spotify

Sau khi cài, mở **Spotify → Sign in with Spotify**, dùng đường dẫn hoặc mã QR rồi xác nhận trên Spotify. Plugin cung cấp danh mục và thông tin tài khoản. Khi chọn bài, YadaMusic tìm bản nhạc trên máy hoặc trên YouTube Music. Âm thanh không truyền từ Spotify. Gỡ plugin xóa phiên đăng nhập trong hồ sơ đang dùng và giữ nguyên tài khoản trên dịch vụ.

## Ngoại tuyến và khôi phục

- Chọn gói tại [kho GitHub](https://github.com/IKurokami/YadaMusic/tree/plugin-store), kiểm tra SHA-256 rồi giải nén một thư mục `PluginStore` cạnh `YadaMusic.exe` của bản ZIP. Khởi động lại và xác nhận cài trong Plugins. Đóng ứng dụng và chuyển thư mục đó ra ngoài để dùng lại danh mục trực tuyến.
- Nếu plugin làm ứng dụng không mở được, đóng YadaMusic và chạy `YadaMusic.exe --safe-mode --plugins`. Mở **Installed** rồi tắt tất cả hoặc gỡ plugin gây lỗi.
- Full và Lite dùng chung hồ sơ mặc định. Gỡ plugin sẽ có hiệu lực với mọi bản đang dùng cùng hồ sơ. B-2 Spirit và osu chỉ chạy trên Full.
