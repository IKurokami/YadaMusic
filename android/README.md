# YadaMusic cho Android

[Tải APK 0.2.0](https://github.com/IKurokami/YadaMusic/releases/download/mobile-v0.2.0/YadaMusic-Android-0.2.0-preview.apk) · [Ghi chú và mã SHA-256](https://github.com/IKurokami/YadaMusic/releases/tag/mobile-v0.2.0)

Bản cài thử Android 0.2.0 (preview, mã cập nhật 2) chạy trên Android 8.0 trở lên. Trình phát sử dụng tệp nhạc được người dùng chọn hoặc cấp quyền trên thiết bị. Tab Khám phá sử dụng danh mục YouTube Music ở chế độ khách. Không đóng gói bài hát hay dữ liệu thử.

## Nghe nhạc

- Nhấn **Thêm nhạc**. **Chọn tệp** mở bộ chọn tài liệu Android và cho phép chọn nhiều tệp. **Quét nhạc trên máy** đọc các mục nhạc trong MediaStore sau khi được cấp quyền. Quét lại để thêm các bài mới.
- **Nghe ngay** có bài đang nghe, trộn bài và lịch sử. **Thư viện** nhóm bài hát, nghệ sĩ, album và danh sách. Tìm kiếm nhận cả chữ tiếng Việt không dấu.
- Chạm vào một bài để phát từ danh sách đang xem. Nhấn giữ hoặc mở menu để phát tiếp theo, thêm vào hàng đợi, đánh dấu yêu thích hoặc tạo danh sách phát. **Hàng đợi** cho phép sắp xếp từng lượt phát, kể cả khi cùng một bài xuất hiện hai lần.
- Chạm hoặc vuốt thanh phát thu gọn lên để mở trình phát. Vuốt ngang bìa để chuyển bài. Kéo xuống hoặc dùng nút quay lại của Android để thu gọn và tiếp tục duyệt. Trên màn hình rộng, thanh điều hướng chuyển sang cạnh bên. Khi xoay ngang, bìa đĩa nằm cạnh điều khiển. Phát nền và điều khiển qua màn hình khóa dùng MediaSession của Android.
- Nhấn **Lời bài hát** để gắn tệp LRC UTF-8 có mốc thời gian. Chạm một dòng để tua. Lời được đồng bộ theo dòng. Khi cuộn thủ công, lời sẽ chờ 3,5 giây sau khi thả tay rồi mới theo bài hát trở lại. Trong chế độ này, kéo thanh tiêu đề xuống để thu gọn hoặc nhấn quay lại để xem bìa đĩa.
- **Remix Studio** áp dụng cho tất cả bài hát, lưu cục bộ và có thể đặt lại. Chín preset dùng cùng bộ thông số với bản Windows. Hỗ trợ tốc độ, giữ cao độ, cường độ, bass và EQ mười băng tần. Đường cong phía trên các preset thể hiện mức chỉnh của mười cần EQ. Karaoke là preset giảm giọng hát cho stereo.

## Khám phá trên YouTube Music

- Mở **Khám phá** để xem xu hướng tại Việt Nam, bản mới phát hành, bảng xếp hạng, tâm trạng và thể loại. Nhấn kính lúp để tìm và lọc theo bài hát, album, nghệ sĩ, danh sách phát, cộng đồng hoặc video. Có thể chuyển sang tìm trực tuyến từ tab Tìm kiếm và từ menu của bài hát trên máy.
- Chạm một album, nghệ sĩ hay danh sách phát để duyệt. Chạm một bài hát để mở menu. **Radio theo bài hát** hiển thị gợi ý của YouTube Music. **Mở trong YouTube Music** chuyển liên kết sang ứng dụng xử lý liên kết hoặc trình duyệt. Âm thanh trực tuyến không đi qua trình phát hoặc EQ của YadaMusic.
- Chạm biểu tượng đánh dấu cạnh nút tìm kiếm để xem các liên kết đã lưu và lịch sử xem. **Lưu trên máy** chỉ lưu thông tin và liên kết. Có thể bỏ lưu trong menu, xóa lịch sử hoặc dùng bảng chia sẻ của Android.
- [Catalog.kt](app/src/main/java/dev/yada/music/Catalog.kt) đọc các trang danh mục. [Online.kt](app/src/main/java/dev/yada/music/Online.kt) gửi yêu cầu HTTPS theo định dạng khách của dự án máy tính. Đây là giao diện web không chính thức, có thể thay đổi hoặc bị giới hạn theo vùng. Không đăng nhập hoặc đồng bộ tài khoản. Ứng dụng sử dụng quyền Internet cho danh mục và ảnh thu nhỏ. Tìm kiếm cục bộ không tự gửi nội dung nhập. Khi tìm trong Khám phá, từ khóa được gửi để lấy gợi ý và kết quả. Ảnh lưu tạm trong bộ nhớ, liên kết đã lưu và lịch sử xem nằm trong bộ nhớ riêng của ứng dụng.

## Chuyển động

- [Motion.kt](app/src/main/java/dev/yada/music/Motion.kt) dùng chuyển tiếp bìa giữa thanh phát và trình phát toàn màn hình, lò xo Material 3 Expressive, hiệu ứng mờ dần theo khoảng cuộn và chuyển bài theo hướng vuốt.
- [Artwork.kt](app/src/main/java/dev/yada/music/Artwork.kt) theo sát ngón tay khi vuốt. Lúc thả tay, trình phát giữ nguyên trạng thái phát hoặc tạm dừng. Kéo dọc để thu phóng trình phát, vuốt ngang để lật bìa. Trong bố cục dọc, chạm bìa để chuyển giữa xem trọn ảnh và ảnh tràn viền tan vào nền.
- [backdrop.h](app/src/main/cpp/backdrop.h) làm mờ bản thu nhỏ 32 × 32 của ảnh nhúng bằng C++ trên luồng đọc ảnh. Nền trôi theo quá trình phát và hướng vuốt. Khi thiếu ảnh, ứng dụng vẽ phong cảnh theo tên bài hát.
- Khi đang phát mà phải chờ Media3 nạp dữ liệu sau khi tua hoặc chuyển bài, nút tạm dừng vẫn giữ nguyên. Người nghe có thể nhấn để hủy phát ngay cả khi bài mới còn đang nạp.
- C++ tính phổ FFT 32 dải trên PCM. Giao diện đọc các giá trị qua JNI để vẽ phổ, thay đổi ánh sáng và kích thước bìa. Phổ chỉ hoạt động khi đang phát và đang xem bìa toàn màn hình, dừng khi mở bảng công cụ, xem lời, chuyển ứng dụng xuống nền hoặc tắt hoạt ảnh hệ thống. Tệp im lặng không tạo phổ giả.

## Kiến trúc

Mở thư mục `android` trong Android Studio và giữ nguyên vị trí của nó trong kho mã. Gradle gọi CMake để tạo `libyada.so` cho arm64-v8a, armeabi-v7a và x86_64.

- C++20 dùng lại [Remix và EQ](../src/audio/dsp.h), [preset](../src/audio/remix.h) và [trộn bài](../src/models/shuffle.cpp). Các tệp dưới `app/src/main/cpp/audio` và `models` cung cấp kiểu dữ liệu tối thiểu thay cho phần phụ thuộc Win32. Mã đọc LRC và cầu nối JNI ở [cpp](app/src/main/cpp).
- Media3 giải mã âm thanh. Sonic đưa PCM về 48 kHz trước khi bộ xử lý C++ nhận bộ đệm trực tiếp. Studio xử lý mono và stereo. Media3 thực hiện thay đổi tốc độ và cao độ.
- Kotlin dùng [Compose Material 3 Expressive](https://developer.android.com/jetpack/androidx/releases/compose-material3), MediaStore, bộ chọn tệp và [MediaSessionService](https://developer.android.com/media/media3/session/background-playback). Màu hệ thống có từ Android 12 và có thể tắt trong cài đặt. Giao diện theo chế độ sáng tối của hệ thống.
- Chưa có phòng nghe chung, phòng karaoke, bàn DJ, Pulse, lưu phiên bản mix theo bài hay hiệu ứng lời theo từng từ. Không yêu cầu quyền micro.

## Build

Cần JDK 17, Android SDK Platform 37.0, Build Tools 36.0.0, NDK 28.2.13676358 và CMake 3.22.1. Khai báo SDK qua `ANDROID_HOME` hoặc `local.properties`. Dùng Gradle Wrapper trong thư mục này.

```powershell
.\gradlew.bat assembleDebug assemblePreview
.\gradlew.bat testDebugUnitTest lintDebug
```

APK debug nằm tại `app/build/outputs/apk/debug/app-debug.apk`. Bản cài thử đã tối ưu bằng R8 nằm tại `app/build/outputs/apk/preview/app-preview.apk`. Cả hai dùng khóa debug của máy build. Khóa phát hành không được lưu trong kho mã.

## Kiểm thử lõi trên máy tính

Từ thư mục `android`, dùng CMake và trình biên dịch C++20.

```powershell
cmake -S tests -B build/core
cmake --build build/core --config Debug
ctest --test-dir build/core -C Debug --output-on-failure
```

Các bài kiểm thử bao gồm thứ tự trộn và bài trùng, preset, giới hạn cường độ, xử lý mono và stereo qua nhiều khối PCM, bật và xóa phổ FFT, LRC Unicode, giới hạn thời gian, nhiều mốc thời gian và độ lệch toàn tệp.
