# DDJ-FLX4 · Checklist cho rekordbox trên Mac/Windows

Hai deck dùng cùng bố cục. Giữ **SHIFT** khi thực hiện tổ hợp có dấu `+`. Các ô dùng để thử trên máy thật. Đã đối chiếu `out/FLX4-photo.jpg` với [mặt máy Pioneer DJ](https://www.pioneerdj.com/en/product/dj-controllers/ddj-flx4/) và [sơ đồ rekordbox][rb].

## Đối chiếu với YadaMusic

Mở [hướng dẫn Remix](guides/REMIX.md) để xem thao tác trong ứng dụng. Deck A tương ứng với CH1, Deck B tương ứng với CH2. Các ô bên dưới dành cho lần thử trên thiết bị vật lý. Tính năng đã có trên phần mềm vẫn cần đối chiếu với bàn thật.

- **Duyệt và nạp bài** dùng hai mũi tên thay cho núm xoay. Bấm tên bài để đổi giữa hàng đợi và thư viện. Shift + Load A tìm bài liên quan. Shift + Load B mở thư viện. YadaMusic không có cây thư mục của rekordbox.
- **Jog và tempo** dùng chuột hoặc cảm ứng. Trên Deck A, kéo ảnh ở tâm để chỉnh tốc độ và reverb. Scratch trên phần đĩa bên ngoài ảnh và phía trong vành. Chế độ Wide dùng dải phát 0,70× đến 1,50×. Có thể bấm Shift trên màn hình cho thao tác tiếp theo hoặc giữ phím Shift.
- **Pad** có bốn chế độ chính và bốn chế độ Shift. Keyboard cho phép xóa cue bằng Shift + pad 1–6 theo hướng dẫn tr. 63. Pad FX dùng các gán có sẵn. FX 2 dùng tám Beat FX và tổ hợp Shift thay đổi độ dài theo nhịp. Mỗi lần chỉ giữ được một pad bằng con trỏ. Khi lưu Hot Cue trong một vòng đang chạy, ô đó lưu luôn độ dài vòng.
- **Smart CFX** dùng Shift để chuyển giữa ba cấu hình. **Smart fader** tính tempo từ crossfader và mức hai kênh, chuyển LOW ở một phần ba giữa hành trình khi hai fader kênh bằng nhau và tạo echo sau khi đóng kênh. **Release FX** phát echo nhỏ dần trên kênh Beat FX đã chọn. Đây là các thuật toán của YadaMusic.
- **Beat FX** dùng Shift + nút chọn kênh để đổi giữa Multi (liên kết) và Single (độc lập). Mỗi deck xử lý một hiệu ứng tại một thời điểm. Ở Single, A\* + B áp dụng cả hai bộ thông số và chỉnh A. Phần mềm chưa có chuỗi ba hiệu ứng trên mỗi bộ và cửa sổ tùy chỉnh như rekordbox.
- **Tai nghe và micro** dùng Split cue trên thiết bị hiện tại và micro mặc định của Windows. Voice EQ, Mic echo và Talkover chỉ xử lý tín hiệu tại máy. Ứng dụng chưa nhận MIDI từ bàn, chưa cho chọn đầu ra tai nghe thứ hai và chưa ghi âm micro. Công tắc điện, cổng vật lý và Utilities thuộc thiết bị.

## Bàn phím cho Remix

- Giữ cách đặt Play/Pause trên Z/N và Cue trên A/H của [rekordbox 7, Performance 1](https://cdn.rekordbox.com/files/20241203185020/rekordbox7.0.5_default_keyboard_shortcut_reference_EN.pdf#page=4). Mỗi cặp nằm cùng vị trí tương đối dưới hai bàn tay. Shift + Cue trở về đầu bài.
- FLX4 có tám pad trên mỗi deck. Remix dùng hai hàng 1234/QWER và 7890/UIOP trên bàn phím QWERTY, để 5/6 cho Load A/B. Ctrl với hàng số chọn chế độ. Shift chuyển sang chức năng thứ hai. Không cần hàng phím chức năng hoặc bàn phím số phụ.
- [Serato Play](https://support.serato.com/hc/en-us/articles/360001274856-Serato-Play) cho phép bật chế độ phím DJ và xem sơ đồ. Trong Remix, dùng **Ctrl + /** để xem, tắt hoặc đổi phím. Xem [bảng phím mặc định](guides/REMIX.md#bàn-phím-gọn).

## Duyệt bài và phát nhạc

- [ ] Xoay núm giữa hai nút **LOAD** để duyệt. Nhấn để chuyển cây thư mục ↔ danh sách hoặc mở thư mục. **SHIFT + nhấn** quay lại/đóng thư mục. **SHIFT + xoay** thu/phóng dạng sóng.
- [ ] **LOAD** trái/phải nạp vào deck 1/2. Nhấn đúp sao chép bài ở cùng vị trí phát từ deck kia (Instant Doubles). **SHIFT + LOAD** trái đưa con trỏ tới Related Tracks, phải bật/tắt chế độ duyệt mở rộng. [Duyệt bài, tr. 12–13][browse]
- [ ] **PLAY/PAUSE** phát/tạm dừng. **CUE** trên deck đặt mốc khi tạm dừng, quay về mốc và dừng khi đang phát. Giữ tại mốc để nghe đến khi thả. **SHIFT + CUE** về đầu bài.
- [ ] Xoay vành **jog** để nắn nhịp tạm thời. Xoay mặt trên để scratch khi bật Vinyl, nắn nhịp khi tắt. **SHIFT + xoay jog** tua nhanh. Đổi Vinyl bằng phím tắt rekordbox.
- [ ] **TEMPO** kéo xuống tăng tốc, lên giảm. **BEAT SYNC** bật/tắt đồng bộ BPM và lưới nhịp. Giữ ≥ 1 giây để đặt deck master. **SHIFT + BEAT SYNC** đổi dải ±6% → ±10% → ±16% → WIDE → ±6%. [Deck, tr. 15–20][deck]

## Vòng lặp và điểm nhớ

- [ ] **IN → OUT** đặt hai đầu rồi lặp. Khi đang lặp, nhấn **IN** hoặc **OUT** rồi xoay jog để chỉnh từng đầu.
- [ ] **4 BEAT/EXIT** tạo vòng 4 phách hoặc thoát vòng hiện tại. **SHIFT + 4 BEAT/EXIT** bật/tắt Active Loop cho vòng đã lưu gần vị trí phát nhất, tự lặp khi tới IN.
- [ ] **CUE/LOOP CALL ◀ / ▶** gọi mốc trước/sau. Khi đang lặp, hai nút chia đôi/nhân đôi độ dài. **SHIFT + ◀** xóa mốc vừa gọi. **SHIFT + ▶** lưu cue đang chờ hoặc vòng đang chạy. [Loop, tr. 54–55][loop] · [Memory, tr. 66][memory]

## Tám pad mỗi deck

Từ trái sang phải, hàng trên 1–4, hàng dưới 5–8. **SHIFT + nút chế độ** chọn chế độ phụ. **SHIFT + pad** gọi lệnh trong chế độ hiện tại. [Sơ đồ pad, tr. 3–4][pads]

- [ ] **HOT CUE** đặt/gọi A–H. Để lưu vòng 4 phách, giữ **4 BEAT/EXIT** khi phát rồi nhấn pad trống trong vòng lặp. **SHIFT + pad** xóa ô đó. **SHIFT + HOT CUE** vào Keyboard. Chọn Hot Cue rồi dùng pad phát lại ở các cao độ khác nhau.
- [ ] **PAD FX1** dùng ô 1–8, **SHIFT + pad** dùng 9–16. **SHIFT + PAD FX1** vào Pad FX2 với 17–24 và 25–32 tương ứng. Giữ pad để bật hiệu ứng, thả để tắt.
- [ ] **BEAT JUMP** nhảy −1, +1, −2, +2 / −4, +4, −8, +8 phách. **SHIFT + pad 7/8** giảm/tăng bước. **SHIFT + BEAT JUMP** vào Beat Loop với ¼, ½, 1, 2 / 4, 8, 16, 32 phách. Nhấn lại cùng pad để thoát.
- [ ] **SAMPLER** phát/phát lại ô 1–8 bên trái, 9–16 bên phải. **SHIFT + pad** dừng ô đang phát hoặc nạp bài đã chọn vào ô trống. **SHIFT + SAMPLER** vào Key Shift để đổi tông bài đang phát.
- [ ] **Keyboard và Key Shift** mặc định +4, +5, +6, +7 / 0, +1, +2, +3 bán âm. **SHIFT + pad 7/8** nâng/hạ dải.

> Riêng Keyboard, [hướng dẫn tr. 63][keyboard] ghi **SHIFT + pad 1–6** xóa Hot Cue, còn [sơ đồ tr. 4][shiftpads] để trống. Chỉ thử với mốc có thể xóa.

## Mixer và tai nghe

- [ ] Mỗi kênh có **TRIM** chỉnh mức vào (−∞ đến +9), **HI / MID / LOW** chỉnh ba dải (−26 đến +6), **CFX** chỉnh hiệu ứng và fader dọc chỉnh âm lượng. Hai cột LED mặc định đo trước fader. Crossfader trộn CH1 trái ↔ CH2 phải.
- [ ] **MASTER LEVEL** chỉnh đầu ra chính. **CUE** kênh 1, 2 và **CUE** dưới MASTER LEVEL chọn nguồn nghe. **HEADPHONES MIX** cân CUE/MST, **LEVEL** chỉnh âm lượng tai nghe. **SHIFT + gõ CUE kênh** đặt BPM của deck. [Mixer, tr. 25–28][mixer]
- [ ] Khi bật [Fader Start][start], giữ **SHIFT** rồi nâng fader từ đáy hoặc kéo crossfader từ mép đối diện về phía kênh để phát từ cue. Vẫn giữ **SHIFT**, kéo về chỗ cũ để quay lại cue và dừng.

## Hiệu ứng và chuyển bài

- [ ] **CFX** ở giữa giữ nguyên âm. Khi **SMART CFX** tắt, núm điều khiển Sound Color FX, mặc định lọc thông thấp bên trái, thông cao bên phải. Bật **SMART CFX** để phối nhiều hiệu ứng trên từng kênh. **SHIFT + SMART CFX** mở cửa sổ chọn preset.
- [ ] Bật **SMART FADER** để tự động đồng bộ và khóa Beat Sync. Tùy cấu hình, fader kênh hoặc crossfader điều chỉnh âm lượng, LOW, BPM và thêm echo khi chuyển hết sang kênh kia. Ví dụ, hai bài 100 và 120 BPM cùng phát ở 110 BPM khi âm lượng bằng nhau. Nhấn lại để tắt. Sơ đồ rekordbox không gán **SHIFT + SMART FADER**. [Smart CFX và Smart Fader, tr. 70–74][smart]
- [ ] Gạt **BEAT FX** sang **1 / 2 / 1&2** để chọn kênh. Ở 1&2, chế độ Multi liên kết hai bộ FX, Single thì không. **FX SELECT** chọn hiệu ứng kế tiếp, **SHIFT + FX SELECT** chọn ngược.
- [ ] **BEAT ◀ / ▶** giảm/tăng số phách. **SHIFT + ◀** chọn AUTO theo BPM bài (mặc định). **SHIFT + gõ ▶** đặt BPM riêng cho FX. **LEVEL/DEPTH** chỉnh tham số. **ON/OFF** bật/tắt, nháy khi bật. Giữ **SHIFT** rồi nhấn và thả **ON/OFF** để tắt Beat FX và áp dụng Release FX. [Beat FX, tr. 68–69][beatfx]

## Cổng và micro

- [ ] [Mặt sau][io] có hai USB-C riêng cho thiết bị và nguồn. Cổng thiết bị nhận nguồn và truyền âm thanh qua USB với PC/Mac. Đèn Bluetooth MIDI tắt khi nhận phần mềm DJ qua USB. MONO/STEREO dành cho Android. **MASTER** ra cặp RCA L/R. Mặt trước có **PHONES** stereo 3,5 mm.
- [ ] **MIC** nhận jack TS 6,35 mm không cân bằng. Chỉnh **MIC ATT.** phía sau trước, dùng **MIC LEVEL** trên mặt máy khi hát. **Effect Mode** cho phép ghi mic, EQ, FX và Talkover. **Low Latency Mode** giảm trễ nhưng rekordbox không xử lý hay ghi được tiếng mic. [Micro, tr. 75–78][mic]

Ngoài lúc biểu diễn, đóng phần mềm DJ và giữ **SHIFT + PLAY/PAUSE** ở deck trái khi cắm USB để vào [Utilities][util].

## Khác biệt cần nhớ khi dùng Serato

- [ ] Trong [Serato DJ Lite][lite] và [DJ Pro][pro], giữ SYNC để tắt đồng bộ. **SHIFT + OUT** đổi Vinyl, **SHIFT + LOAD** trái/phải sắp theo BPM/nghệ sĩ. **SHIFT + PAD FX1** vào Loop Roll, **SHIFT + BEAT JUMP** vào Auto Loop. **SHIFT + SMART CFX** hoặc **SHIFT + SMART FADER** chọn Echo/Reverb.
- [ ] Lite dùng pad 1–4 theo chế độ, 5–8 lần lượt là bài trước, tua lùi, tua tới, Censor. Pro cần Pitch ’n Time DJ cho Pitch Play và Key Shift.

[rb]: https://cdn.rekordbox.com/files/20221108163821/DDJ-FLX4_Hardware_Diagram_en.pdf#page=2
[pads]: https://cdn.rekordbox.com/files/20221108163821/DDJ-FLX4_Hardware_Diagram_en.pdf#page=3
[shiftpads]: https://cdn.rekordbox.com/files/20221108163821/DDJ-FLX4_Hardware_Diagram_en.pdf#page=4
[browse]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=12
[deck]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=15
[loop]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=54
[memory]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=66
[keyboard]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=63
[mixer]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=25
[start]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=67
[smart]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=70
[beatfx]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=68
[io]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=34
[mic]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=75
[lite]: https://support.serato.com/hc/en-us/articles/10317764199951-Pioneer-DJ-DDJ-FLX4-Quickstart-Guide-Lite
[pro]: https://support.serato.com/hc/en-us/articles/10173686473231-Pioneer-DJ-DDJ-FLX4-Quickstart-Guide
[util]: https://downloads.support.alphatheta.com/manuals/dj-controllers/DDJ-FLX4/DDJ-FLX4_DRI1804A_manual.pdf#page=144
