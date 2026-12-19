# Lyric rendering in Pixel Music

[The JIZURA browser engine](https://github.com/852wa/JIZURA/tree/46a33b7efda08eab72c14e458394f6350959a798), v0.14.0, copyright 2026 hakoniwa, is included under the MIT License in `JIZURA-MIT.txt`. The effects in `src/kinetic` adapt the typography, motion, drawing and transitions to C++, DirectWrite and Direct2D. Pixel Music supplies its own playback clock, effect selection and transparent frame composition. The browser editor, audio import, video export and MP4 muxer are omitted.

[Furifont](https://github.com/antfu/furifont) Sans VF and Sans Romaji VF are bundled unchanged as `assets/FurifontSansVF.ttf` and `assets/lyrics/FurifontSansRomajiVF.ttf` under the SIL Open Font License in `Furifont-OFL.txt`. See `Furifont-data.md` for dictionary sources and credits. The font supplies readings where available. Ambiguous words and names can stay bare or have a different reading. Pixel Music loads the fonts privately without installing them system-wide.

The following original TrueType files from [Google Fonts](https://github.com/google/fonts/tree/main/ofl) are used by JIZURA. The private DirectWrite collection also contains these typefaces, with their individual SIL Open Font License notices in `licenses/lyrics`.

- [Dela Gothic One](https://github.com/google/fonts/tree/main/ofl/delagothicone) · `DelaGothicOne-Regular.ttf` · `delagothicone.txt`
- [M PLUS Rounded 1c](https://github.com/google/fonts/tree/main/ofl/mplusrounded1c) · `MPLUSRounded1c-ExtraBold.ttf` · `mplusrounded1c.txt`
- [IBM Plex Mono](https://github.com/google/fonts/tree/main/ofl/ibmplexmono) · `IBMPlexMono-Medium.ttf` · `ibmplexmono.txt`
- [DotGothic16](https://github.com/google/fonts/tree/main/ofl/dotgothic16) · `DotGothic16-Regular.ttf` · `dotgothic16.txt`
- [Zen Old Mincho](https://github.com/google/fonts/tree/main/ofl/zenoldmincho) · `ZenOldMincho-Black.ttf` · `zenoldmincho.txt`
- [Yuji Syuku](https://github.com/google/fonts/tree/main/ofl/yujisyuku) · `YujiSyuku-Regular.ttf` · `yujisyuku.txt`
- [Mochiy Pop One](https://github.com/google/fonts/tree/main/ofl/mochiypopone) · `MochiyPopOne-Regular.ttf` · `mochiypopone.txt`
- [Klee One](https://github.com/google/fonts/tree/main/ofl/kleeone) · `KleeOne-SemiBold.ttf` · `kleeone.txt`
- [Kiwi Maru](https://github.com/google/fonts/tree/main/ofl/kiwimaru) · `KiwiMaru-Medium.ttf` · `kiwimaru.txt`
- [Reggae One](https://github.com/google/fonts/tree/main/ofl/reggaeone) · `ReggaeOne-Regular.ttf` · `reggaeone.txt`
