# Pulse

Chọn bài trong YadaMusic, bấm **Ctrl + G** hoặc mở **Current song options (⋮) → Pulse** ở bài đang phát. Khi phân tích xong, bấm **Start round** hoặc **Space**. Bài nhạc phát từ đầu sau ba nhịp đếm. Nếu đang tắt tiếng, nhấn **M**.

## Cách chơi

- Rê chuột vào mục tiêu theo số thứ tự. Bấm **Z** hoặc **X** khi vòng ngoài vừa chạm viền. Số quay về 1 khi sang cụm mới.
- **Xanh ngọc** là nốt đơn. **Tím** là hai nốt nối gần nhau. Bấm hai lần theo nhịp, mỗi lần ở một mục tiêu. Có thể luân phiên Z rồi X hoặc X rồi Z.
- **Vàng gạch chân** là nốt giữ tại chỗ. Giữ Z hoặc X trong vòng sáng đến khi thanh tròn chạy hết.
- **Đường vàng** là nốt trượt. Giữ phím và rê theo vòng sáng. Nếu đầu kia có mũi tên, hãy quay về theo đường vừa đi. Mũi tên nhỏ trên vòng đang giữ cho biết hướng rê tiếp theo.
- **S** hoặc **Hit sounds** bật và tắt tiếng gõ khi bấm trúng. Z và X có hai âm khác nhau. Thiết lập này được lưu riêng với nút tắt tiếng **M**.
- **Space** tạm dừng hoặc tiếp tục. **Esc** tạm dừng, bấm thêm lần nữa để thoát. **F11** bật hoặc tắt toàn màn hình. Khi thoát, trình phát trở lại vị trí và trạng thái phát trước ván chơi.

## Bấm lại và giữ nhịp

- Khi thấy **Early**, nhả phím rồi bấm lại lúc vòng khép. Khi thấy **Aim**, rê vào nốt và thử lại. Hai trường hợp này vẫn giữ nguyên nốt cho đến khi hết thời gian.
- Nếu đã được **Good** hoặc **Great** vì bấm sớm, dấu **Retry** cho biết bạn còn cơ hội bấm chính xác hơn. Bấm lại cùng mục tiêu bằng Z hoặc X. **Better!** thay điểm cũ bằng điểm cao hơn, combo chỉ tăng một lần. Có thể gõ phím còn lại để sửa cả đầu nốt ngân.
- Bấm hơi muộn vẫn được tính điểm. Vòng ngắn dần cho biết thời gian còn lại. Nếu bấm trễ sát mép ngoài nốt đơn hoặc đôi và thấy **Retry**, bạn có thêm tối đa 50 ms để rê vào và bấm lại lấy **Good**. Cơ hội này kết thúc chậm nhất ở phách của nốt kế tiếp. **Late** nghĩa là đã hết hạn.
- Nếu lỡ nhả phím hoặc lệch đường, quay vào vòng và giữ lại Z hay X trong vòng **125 ms**. Tổng thời gian rời đường cho phép là **240 ms** mỗi nốt. Bạn có thể đổi tay bằng cách giữ phím thứ hai trước khi thả phím thứ nhất. Nếu tạm dừng giữa nốt, đặt lại con trỏ và giữ một trong hai phím trong lúc đếm ngược.

## Ảnh bìa và độ tối

Pulse tự dùng bìa của bài đang chơi, kể cả bìa vuông. Ảnh giữ nguyên tỷ lệ và được cắt ở giữa để phủ màn hình. Khi chưa tải được bìa hoặc bài không có bìa, nền là màu đen. Các lựa chọn ảnh nền từ phiên bản cũ được bỏ qua.

Trong **Display**, bạn có thể xem thử độ tương phản giữa nốt và bìa. Dùng **Background dim** từ 0 đến 100% hoặc chọn nhanh **Bright** (20%), **Balanced** (58%, mặc định) hay **Dark** (92%). Bạn cũng có thể nhấn **Space** và chỉnh độ tối trong lúc tạm dừng. Độ tối áp dụng cho mọi bài.

Các nhóm nút, hình khối và chuyển động dựa trên [Material 3 Expressive của Google](https://design.google/library/expressive-material-design-google-research) và [hướng dẫn về nhóm nút](https://m3.material.io/components/button-groups/overview). Cách làm tối tranh khi chơi tham khảo [tùy chọn gameplay của osu!](https://osu.ppy.sh/wiki/en/Client/Options#gameplay).

## Đọc kết quả

Chấm trắng trên thanh màu ở dưới màn hình là lần bấm trúng mới nhất. Lệch trái là sớm, lệch phải là muộn. Các vạch mờ lưu những lần bấm trước để bạn thấy xu hướng. Với nốt ngân, Pulse đo lúc bấm đầu nốt và chỉ cộng điểm sau khi giữ thành công.

Ở **Difficulty 40** mặc định, sai số khoảng ±54 ms được **Perfect**, đến ±108 ms được **Great**, đến ±159 ms được **Good**. Giới hạn thu hẹp khi tăng độ khó. Các khoảng này tính theo thời gian thực ngay cả khi đổi tốc độ nhạc. Kết quả sau ván có độ lệch trung bình của những nốt trúng, dùng lần bấm tốt nhất cho nốt đã sửa.

Sau ván chơi, vòng ngoài thể hiện **Accuracy**. Vòng trong chia theo tỷ lệ **Perfect**, **Great**, **Good** và **Miss**. Pulse xếp hạng riêng theo độ chính xác, từ 95% đạt **S**, từ 90% đạt **A**, từ 80% đạt **B**, từ 70% đạt **C**, dưới 70% là **D**.

## Tạo map theo ý thích

**Difficulty** từ 0 đến 100 điều chỉnh mật độ, kích thước mục tiêu, tốc độ di chuyển, thời gian báo trước và khoảng sai số. Người mới có thể bắt đầu ở 10–20. Giữ nguyên một bài và một bộ thông số để tập lại cùng một map.

**Singles**, **Doubles** và **Holds** là trọng số tương đối. Để tập nốt đơn, đặt hai thanh còn lại về 0. Để tập rê chuột, thử 30 / 10 / 90. Bên trái là số lượng thực tế và hình xem trước một số nốt ở đoạn khó nhất. Một cặp cần hai âm khởi phát đủ gần nhau. Nốt ngân cần âm thanh duy trì đủ lâu. Nếu thiếu điều kiện, một nốt đơn có thể thay thế. Khi cả ba thanh bằng 0, Pulse chỉ xếp nốt đơn.

**Timing offset** từ −200 đến +200 ms dịch thời điểm chấm và vòng báo nhịp. Bắt đầu ở 0 ms. Nếu bấm theo nhạc mà nhiều nốt liên tiếp báo **late**, tăng từng 5–10 ms. Nếu liên tục báo **early**, giảm dần. Thử lại cùng đoạn nhạc sau mỗi lần chỉnh. Thiết lập được lưu cho lần sau.

## Chọn kỹ năng trong Skills

Pulse tham khảo [danh mục tag cộng đồng của osu!](https://osu.ppy.sh/wiki/en/Beatmap/Beatmap_tags#user-tags). Tag do tác giả gắn thường mô tả nguồn gốc bài hát. Tag người chơi bình chọn mô tả đặc điểm của từng map. Pulse dùng nhóm thứ hai để chọn các động tác mà người chơi có thể luyện. Điểm trong Pulse do ứng dụng tự ước lượng theo thang 0–100 và độc lập với xếp hạng sao của osu!.

Số đầu mỗi dòng là **trọng số** bạn chọn. Mốc 50 là trung tính, kéo sang phải để ưu tiên kỹ năng đó. **Map** là kết quả đo trên bản đồ sau khi tạo. Hai số này thường khác nhau. Chẳng hạn, nếu đặt Holds về 0 thì Slider tech vẫn có thể là 0 dù bạn ưu tiên kỹ năng này.

| Kỹ năng | Khi tăng trọng số | Cách đọc kết quả |
| --- | --- | --- |
| Jumps | Rê xa hơn khi có đủ thời gian | Quãng đường ngoài hai bán kính và tốc độ di chuột |
| Flow aim | Nối các nốt nhanh theo cung mượt hơn | Tần suất rê nhanh và giữ hướng qua các nốt |
| Bursts | Ưu tiên cụm âm dày, nghỉ ở nhịp yếu giữa các cụm | Tỷ lệ nốt trong cụm bấm nhanh 5–9 nốt |
| Stamina | Tăng số lần bấm có thể duy trì, bớt khoảng nghỉ ở đoạn dày | Mật độ bấm duy trì trong các khoảng 4 giây |
| Finger control | Xen kẽ nhịp nhanh và chậm, ưu tiên âm nằm giữa các phách | Độ thay đổi giữa hai khoảng thời gian bấm liên tiếp |
| Slider tech | Tăng độ cong và tốc độ trượt, ưu tiên đường quay về khi âm ngân đủ lâu | Tần suất, tốc độ, độ cong và lượt đổi chiều |

**Effort** kết hợp mức gắng sức trung bình và cao nhất theo tỷ lệ 72/28. **Peak** ghi điểm và thời điểm bắt đầu đoạn 4 giây có tải cao nhất. Ước lượng xét cả nhịp bấm, quãng rê, độ chính xác do kích thước mục tiêu, thời gian bám đường và số nốt cùng hiển thị. Dùng các số này để so sánh các phiên bản của cùng bài. Chúng không dự đoán điểm cá nhân.

Trong [nhóm Streams](https://osu.ppy.sh/wiki/en/Beatmap/Beatmap_tags#streams), Doubles là cặp nốt, Bursts là cụm 5–9 nốt. Pulse tính chuỗi dài hơn vào tải duy trì. Mốc cách nhau tối đa 290 ms giữa các lần bấm là quy ước của Pulse. Các yếu tố Precision và Reading tác động đến Effort thông qua kích thước và số mục tiêu trên màn hình. Pulse tránh cố tình xếp chồng nốt để tăng độ khó.

## Đối chiếu với một bài thật

Với [Tear Rain của cYsmix feat. Emmy, map của jonathanlfj](https://osu.ppy.sh/beatmapsets/140662), Pulse nhận được 128 BPM từ âm thanh. Bảng dưới ghi điểm **Map** ở **Difficulty 50** khi thay đổi riêng từng trọng số và giữ các thanh còn lại ở mặc định. Đây là số liệu của phiên bản trước khi thêm nốt giữ tại chỗ và trượt quay về.

| Kỹ năng | Trọng số 0 | Trọng số 50 | Trọng số 100 |
| --- | ---: | ---: | ---: |
| Jumps | 11 | 53 | 78 |
| Flow aim | 36 | 41 | 43 |
| Bursts | 1 | 4 | 33 |
| Stamina | 18 | 26 | 40 |
| Finger control | 39 | 59 | 68 |
| Slider tech | 26 | 52 | 75 |

Kết quả trên dùng âm thanh giải mã bằng FFmpeg ở 48 kHz, stereo. Bộ giải mã khác có thể cho mốc hơi khác. Map tham chiếu chỉ dùng sau khi tạo để đo độ gần về thời gian. Điểm từng kỹ năng có thể giữ nguyên qua vài nấc kéo nếu không đủ âm phù hợp. Chẳng hạn, nếu muốn tập bấm nhanh liên tục, hãy tăng Stamina và giảm Holds. Muốn tập từng cụm ngắn, hãy tăng Bursts và giảm Stamina.

## Phân tích âm thanh

Pulse đọc âm thanh qua bộ giải mã của ứng dụng và phân tích trên máy. Bài trực tuyến cần tải được toàn bộ luồng âm thanh để tạo map và có thể phải tải lại khi chơi. Chỉ số BPM là ước lượng của nhịp chủ đạo, có thể bị gấp đôi hoặc chia đôi. Với nhạc đổi nhịp, Pulse ưu tiên mốc âm thanh thực tế. Nếu không tìm được nhịp ổn định, **Free rhythm** vẫn cho phép chơi theo các âm rõ. Đoạn im lặng không sinh nốt.

Bộ phân tích theo dõi mức tăng năng lượng theo dải tần, tự tương quan để tìm chu kỳ và dùng quy hoạch động để chọn chuỗi phách. Xem [nghiên cứu của Daniel P. W. Ellis](https://www.ee.columbia.edu/~dpwe/pubs/Ellis07-beattrack.pdf). Việc tách chọn mốc bấm khỏi xếp động tác tham khảo [Dance Dance Convolution](https://arxiv.org/abs/1703.06891). Pulse dùng quy tắc và tối ưu khoảng cách trên máy, không cần mô hình tải ngoài.

## Đồng bộ hình và tiếng

Pulse ước lượng thời điểm mẫu nhạc ra loa từ hàng đợi âm thanh và độ trễ của bộ giới hạn đỉnh. Giữa các lần thiết bị nhận mẫu, vòng nhịp di chuyển theo đồng hồ độ phân giải cao. Khi thiết bị thiếu dữ liệu, vòng dừng ở mẫu cuối đã gửi. Thời điểm nhấn phím lấy theo [dấu thời gian của sự kiện Windows](https://learn.microsoft.com/en-us/windows/win32/api/winuser/ns-winuser-msg) và quy về cùng trục thời gian. Tai nghe, đặc biệt là Bluetooth, vẫn có thể thêm độ trễ riêng.

Thiết kế tham khảo [đồng hồ nội suy của osu!framework](https://raw.githubusercontent.com/ppy/osu-framework/master/osu.Framework/Timing/InterpolatingFramedClock.cs), [cách chia khoảng chấm điểm của osu!](https://raw.githubusercontent.com/ppy/osu/master/osu.Game.Rulesets.Osu/Scoring/OsuHitWindows.cs) và [cách báo đổi hướng trên đường trượt](https://osu.ppy.sh/wiki/en/Gameplay/Hit_object/Slider). Các ngưỡng thời gian, cơ chế sửa điểm và cách phối âm được thiết kế riêng cho Pulse.
