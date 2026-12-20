// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "platform.h"
namespace pm {
struct LyricFont {
    View file,family,label,role;
    int weight;
};
inline constexpr LyricFont lyricFonts[]{
    {L"DelaGothicOne-Regular.ttf",L"Dela Gothic One",L"Dela Gothic One",L"dela",400},
    {L"MPLUSRounded1c-ExtraBold.ttf",L"Rounded Mplus 1c",L"M PLUS Rounded 1c",L"round",800},
    {L"IBMPlexMono-Medium.ttf",L"IBM Plex Mono Medium",L"IBM Plex Mono",L"mono",500},
    {L"DotGothic16-Regular.ttf",L"DotGothic16",L"DotGothic16",L"dot",400},
    {L"ZenOldMincho-Black.ttf",L"Zen Old Mincho Black",L"Zen Old Mincho",L"mincho_black",900},
    {L"YujiSyuku-Regular.ttf",L"Yuji Syuku",L"Yuji Syuku",L"brush",400},
    {L"MochiyPopOne-Regular.ttf",L"Mochiy Pop One",L"Mochiy Pop One",L"pop",400},
    {L"KleeOne-SemiBold.ttf",L"Klee One SemiBold",L"Klee One",L"klee",600},
    {L"KiwiMaru-Medium.ttf",L"Kiwi Maru Medium",L"Kiwi Maru",L"kiwi",500},
    {L"ReggaeOne-Regular.ttf",L"Reggae One",L"Reggae One",L"reggae",400},
    {L"FurifontSansRomajiVF.ttf",L"Furifont Sans Romaji VF",L"Furifont Rōmaji",L"romaji",725},
};
inline constexpr int FuriganaFace=3,FirstLyricFace=6;
inline constexpr int lyricFontCount=int(std::size(lyricFonts))+2;
inline constexpr int VietnameseFace=FirstLyricFace+int(std::size(lyricFonts));
inline constexpr auto googleSansFamily=L"Google Sans Flex";
inline constexpr int romajiFont=lyricFontCount-1;
static_assert(lyricFonts[romajiFont-2].role==L"romaji");
inline constexpr bool isReadingFace(int face){return face==FuriganaFace||face==FirstLyricFace+romajiFont-2;}
inline View lyricFontName(int selection){
    return selection<1||selection>=lyricFontCount?View(L"Automatic"):
        selection==1?View(L"Furifont"):lyricFonts[selection-2].label;
}
}
