package dev.yada.music

import org.json.JSONObject
import org.junit.Assert.*
import org.junit.Test

class ProfileTest {
    @Test fun useHighResolutionArtAndCreatorInsideResponsivePlaylist() {
        val page = CatalogParser.parse(JSONObject("""{
          "contents":{"sectionListRenderer":{"contents":[{"musicResponsiveHeaderRenderer":{
             "title":{"runs":[{"text":"Ngoài hiên"}]},
             "subtitle":{"simpleText":"Danh sách phát"},
             "straplineTextOne":{"runs":[{"text":"Hạ Vũ"}]},
             "thumbnail":{"musicThumbnailRenderer":{"thumbnail":{"thumbnails":[
                {"width":300,"url":"//test.invalid/thumb"},{"width":960,"url":"//test.invalid/cover"}
             ]}}}
          }}]}}
        }"""))
        assertEquals("Ngoài hiên", page.headerTitle)
        assertEquals("Hạ Vũ", page.headerSub)
        assertEquals("https://test.invalid/cover", page.headerArt)
    }

    @Test fun musicProfilesOwnTheStatusBarButTopicsAndVideosDoNot() {
        assertTrue(CollectionPage(Group.Playlist, "Thư giãn").hasProfile)
        assertTrue(CollectionPage(Group.Liked, "Yêu thích").hasProfile)
        assertTrue(CollectionPage(Group.Artist, "A").hasProfile)
        assertTrue(CollectionPage(Group.Album, "A").hasProfile)
        assertTrue(Entry("UCartist", "A").hasProfile)
        assertTrue(Entry("VLplaylist", "P").hasProfile)
        assertFalse(Entry("VLvideo", "V", video = true).hasProfile)
        assertTrue(Entry("MPREalbum", "A").hasProfile)
        assertTrue(Entry("MPREalbum", "A").isAlbum)
        assertFalse(Entry("UCname", "A").isAlbum)
        assertFalse(Entry("VLplaylist", "P").isAlbum)
        assertFalse(Entry("FEcharts", "C").hasProfile)
    }

    @Test fun albumUsesOnlyKnownReleaseInformation() {
        assertEquals("2024 · 9 bài hát · 33 phút", albumInfo("Album • Hạ Vũ • 2024", 9, 1_980_000))
        assertEquals("2 bài hát", albumInfo("EP", 2, 0))
        assertEquals("", albumInfo("", 0, 12345))
    }

    @Test fun fadeMovesUpForTallCaptionsAndRemainsInsideArtwork() {
        assertEquals(.55f, portraitFadeStart(400f, 48f), .0001f)
        assertTrue(portraitFadeStart(400f, 150f) < portraitFadeStart(400f, 105f))
        assertEquals(.23f, portraitFadeStart(0f, 200f), .0001f)
    }

    @Test fun playlistBylineHandlesMissingMetadataWithoutInventingDuration() {
        assertEquals("Hạ Vũ", profileCreator("Danh sách phát • Hạ Vũ · 18 bài hát"))
        assertEquals("", profileCreator("Playlist • 12 songs"))
        assertEquals("2NE1", profileCreator("Playlist • 2NE1 · 2027"))
        assertEquals("18 bài hát · 27 phút", collectionInfo(18, 1_620_000))
        assertEquals("Gió · 2 bài hát", collectionInfo(2, 0, "Gió"))
        assertEquals("1 giờ 5 phút", collectionDuration(3_900_000))
        assertEquals("", collectionInfo(0, 0))
    }
}
