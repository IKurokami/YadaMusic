package dev.yada.music

import org.json.JSONObject
import org.junit.Assert.*
import org.junit.Test

class CatalogTest {
    @Test fun parseAlbumTracksAndIgnoreMenus() {
        val track = """{"musicResponsiveListItemRenderer":{
            "flexColumns":[
              {"musicResponsiveListItemFlexColumnRenderer":{"text":{"runs":[{"text":"Hạ"}]}}},
              {"musicResponsiveListItemFlexColumnRenderer":{"text":{"runs":[{"text":"An",
                "navigationEndpoint":{"browseEndpoint":{"browseId":"UCartist"}}}]}}}],
            "fixedColumns":[{"musicResponsiveListItemFixedColumnRenderer":{"text":{"simpleText":"2:52"}}}],
            "playlistItemData":{"videoId":"valid-track"}}}"""
        val page = CatalogParser.parse(JSONObject("""{"contents":{"twoColumnBrowseResultsRenderer":{
          "secondaryContents":{"sectionListRenderer":{"contents":[{"musicShelfRenderer":{
            "title":{"simpleText":"Bài hát"},"contents":[$track,$track,{},null],
            "continuations":[{"nextContinuationData":{"continuation":"more"}}]}}]}}}},
            "menu":{"contents":[$track]}}"""))
        assertEquals("more", page.more)
        assertEquals("Bài hát", page.shelves.single().title)
        val item = page.shelves.single().items.single()
        assertEquals("Hạ", item.name)
        assertEquals("An  ·  2:52", item.sub)
        assertEquals("UCartist", item.artist)
        assertEquals("https://music.youtube.com/watch?v=valid-track", item.url)
        assertEquals(item, Entry.restore(item.json()))
        assertEquals("RDAMVMvalid-track", Request(detail = item).body().getString("playlistId"))
    }

    @Test fun topicsAndFiltering() {
        val topic = """{"musicNavigationButtonRenderer":{"buttonText":{"simpleText":"Nhẹ nhàng"},
            "clickCommand":{"browseEndpoint":{"browseId":"FEmusic_moods_and_genres_category","params":"test"}}}}"""
        val page = CatalogParser.parse(JSONObject("""{"contents":{"gridRenderer":{"items":[$topic]}}}"""))
        val item = page.shelves.single().items.single()
        assertTrue(item.isTopic)
        assertEquals("test", Request(detail = item).body().getString("params"))
        val query = Request(search = "chill", kind = Kind.Tracks)
        assertEquals("search", query.path)
        assertEquals(Kind.Tracks.param, query.body().getString("params"))
        assertFalse(query.body("next").has("query"))
        assertEquals("next", query.body("next").getString("continuation"))
    }

    @Test fun radioAndSuggestions() {
        val page = CatalogParser.parse(JSONObject("""{"contents":{"musicQueueRenderer":{"content":{
          "playlistPanelRenderer":{"contents":[{"playlistPanelVideoRenderer":{"videoId":"radio-item",
          "title":{"simpleText":"Radio"}}},{"playlistPanelVideoRenderer":{"videoId":"../bad","title":{"simpleText":"bad"}}}]}}}}}"""))
        assertEquals("radio-item", page.shelves.single().items.single().id)
        val data = JSONObject("""{"contents":[{"searchSuggestionsSectionRenderer":{"contents":[{},
            {"searchSuggestionRenderer":{"navigationEndpoint":{"searchEndpoint":{"query":"test"}}}}]}}]}""")
        assertEquals(listOf("test"), CatalogParser.suggestions(data))
        assertTrue(CatalogParser.parse(JSONObject()).shelves.isEmpty())
    }
}
