// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "ui/ui.h"

namespace pm::sur {
// Commands have no off state. Selection controls keep an outline until on.
inline bool command(Action a,wchar_t glyph){
    switch(a.type){
    case A::Back:case A::Shortcuts:case A::More:case A::MusicMore:
    case A::Previous:case A::Play:case A::Next:case A::Service:case A::MusicRefresh:
    case A::Sort:case A::Import:case A::SaveQueue:case A::AddList:case A::Export:
    case A::CreateList:case A::OpenAlbum:case A::OpenArtist:case A::FindRecording:
    case A::LyricSettings:case A::LyricSources:case A::ImportLyrics:case A::FindLyrics:
    case A::SaveList:case A::Copy:case A::Reveal:case A::PlayAll:case A::ShuffleAll:
    case A::MusicScroll:case A::Rescan:case A::Devices:case A::Project:case A::Notices:
    case A::AddTo:case A::AddNext:case A::Append:case A::QueueArtist:
        return true;
    case A::Nav:return glyph==ic::history||glyph==ic::account_circle;
    default:return false;
    }
}
inline Color commandInk(Color ink,const Theme& theme){
    auto matches=[&](Color c){return ink.r==c.r&&ink.g==c.g&&ink.b==c.b;};
    if(matches(theme.ink)||matches(theme.sub)||matches(theme.onTint))return theme.accent.alpha(ink.a);
    return ink;
}
}
