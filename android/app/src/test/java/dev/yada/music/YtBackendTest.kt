package dev.yada.music

import org.json.JSONArray
import org.json.JSONObject
import org.junit.Assert.*
import org.junit.Test
import java.util.Base64

class YtBackendTest {
    @Test
    fun sapisidAuthorizationComputesExpectedSchemes() {
        val cookie = "FOO=bar; SAPISID=abc123; __Secure-1PAPISID=def456; __Secure-3PAPISID=ghi789"
        val auth = YtCrypto.sapisidAuthorization(cookie, "https://music.youtube.com", 1700000000L)!!
        val h1 = YtCrypto.sha1Hex("1700000000 abc123 https://music.youtube.com")
        val h2 = YtCrypto.sha1Hex("1700000000 def456 https://music.youtube.com")
        val h3 = YtCrypto.sha1Hex("1700000000 ghi789 https://music.youtube.com")
        assertEquals("SAPISIDHASH 1700000000_$h1 SAPISID1PHASH 1700000000_$h2 SAPISID3PHASH 1700000000_$h3", auth)
        assertNull(YtCrypto.sapisidAuthorization("FOO=bar", "https://music.youtube.com", 1700000000L))
    }

    @Test
    fun cookieJarMergesOnlyValidYoutubeCookies() {
        val now = 1_798_000_000L // ~2026
        val merged = CookieJar.mergeSetCookies(
            "SAPISID=old; KEEP=1",
            listOf(
                "SAPISID=new; Domain=.youtube.com; Path=/; Secure",
                "__Secure-1PAPISID=fresh; Domain=.music.youtube.com; Max-Age=3600",
                "EVIL=1; Domain=evil.example; Path=/",
                "EXPIRED=1; Domain=.youtube.com; Max-Age=0",
                "OLD=1; Domain=.youtube.com; Expires=Thu, 01 Jan 2020 00:00:00 GMT",
                "EMPTY=; Domain=.youtube.com"
            ),
            now
        )!!
        assertEquals("new", CookieJar.get(merged, "SAPISID"))
        assertEquals("fresh", CookieJar.get(merged, "__Secure-1PAPISID"))
        assertEquals("1", CookieJar.get(merged, "KEEP"))
        assertNull(CookieJar.get(merged, "EVIL"))
        assertNull(CookieJar.get(merged, "EXPIRED"))
        assertNull(CookieJar.get(merged, "OLD"))
        assertNull(CookieJar.get(merged, "EMPTY"))
    }

    @Test
    fun htmlSessionParserAndSwJsDataWork() {
        val html = """
            ytcfg.set({
              "USER_SESSION_ID": "123456",
              "LOGGED_IN": true,
              "DATASYNC_ID": "page111||owner222",
              "SESSION_INDEX": 2,
              "VISITOR_DATA": "Cgt123",
              "ACCOUNT_NAME": "Kuro \"Test\"",
              "INNERTUBE_CONTEXT_HL": "vi",
              "INNERTUBE_CONTEXT_GL": "VN",
              "INNERTUBE_CLIENT_VERSION": "1.20261201.01.00"
            });
        """.trimIndent()
        val acc = HtmlSessionParser.parseSession("SAPISID=s1", html, emptyList(), "ym_test")
        assertEquals("page111", acc.pageId)
        assertEquals("page111", acc.accountId)
        assertEquals(2, acc.sessionIndex)
        assertEquals("Cgt123", acc.visitorData)
        assertEquals("Kuro \"Test\"", acc.name)
        assertEquals("vi", acc.language)
        assertEquals("VN", acc.region)
        assertEquals("1.20261201.01.00", HtmlSessionParser.parseClientConfig(html).version)

        val sw = ")]}'\n[[null,null,[[[0,1,2,3,4,5,6,7,8,9,10,11,12,\"VISITOR99\",14,15,\"1.20261220.00.00\"]]]]]"
        val swCfg = HtmlSessionParser.parseSwJsData(sw)
        assertEquals("1.20261220.00.00", swCfg.version)
        assertEquals("VISITOR99", swCfg.visitorData)
    }

    @Test
    fun musicPremiumInMenuMatchesDesktopRules() {
        fun menu(header: Boolean, links: List<Triple<String, String, String>>): JSONObject {
            val items = JSONArray(links.map { (icon, id, path) ->
                JSONObject().put("compactLinkRenderer", JSONObject()
                    .put("icon", JSONObject().put("iconType", icon))
                    .put("navigationEndpoint", JSONObject().put("browseEndpoint",
                        JSONObject().put("browseId", id).put("canonicalBaseUrl", path))))
            })
            val m = JSONObject().put("sections", JSONArray().put(
                JSONObject().put("multiPageMenuSectionRenderer", JSONObject().put("items", items))
            ))
            if (header) m.put("header", JSONObject().put("activeAccountHeaderRenderer", JSONObject()))
            return JSONObject().put("actions", JSONArray().put(
                JSONObject().put("openPopupAction", JSONObject().put("popup",
                    JSONObject().put("multiPageMenuRenderer", m)))
            ))
        }
        val channel = Triple("ACCOUNT_BOX", "UCabc", "/channel/UCabc")
        val upgrade = Triple("UNLIMITED", "SPunlimited", "/music_premium")
        val member = Triple("MONETIZATION_ON", "SPmemberships", "/paid_memberships")
        assertEquals(true, HtmlSessionParser.musicPremiumInMenu(menu(true, listOf(channel, member))))
        assertEquals(false, HtmlSessionParser.musicPremiumInMenu(menu(true, listOf(channel, upgrade))))
        assertEquals(false, HtmlSessionParser.musicPremiumInMenu(menu(true, listOf(channel, upgrade, member))))
        assertEquals(false, HtmlSessionParser.musicPremiumInMenu(menu(false, listOf(member))))
        assertNull(HtmlSessionParser.musicPremiumInMenu(JSONObject()))
    }

    @Test
    fun loginUrlPolicyAllowsGoogleCcTldsAndBlocksOthers() {
        assertTrue(YtLoginPolicy.isAllowedLoginUrl("https://accounts.google.com/ServiceLogin"))
        assertTrue(YtLoginPolicy.isAllowedLoginUrl("https://accounts.google.com.vn/accounts/SetOSID"))
        assertTrue(YtLoginPolicy.isAllowedLoginUrl("https://consent.google.co.jp/m"))
        assertTrue(YtLoginPolicy.isAllowedLoginUrl("https://music.youtube.com/"))
        assertTrue(YtLoginPolicy.isAllowedLoginUrl("https://families.google.com/"))
        assertFalse(YtLoginPolicy.isAllowedLoginUrl("http://accounts.google.com/"))
        assertFalse(YtLoginPolicy.isAllowedLoginUrl("https://accounts.google.com.evil.example/"))
        assertFalse(YtLoginPolicy.isAllowedLoginUrl("https://user@accounts.google.com/"))
        assertFalse(YtLoginPolicy.isAllowedLoginUrl("https://evil.example/"))
    }

    @Test
    fun policyAuthorizesRanksAndFindsSecondHost() {
        val id = "abcdefghijk"
        val doc = JSONObject()
            .put("playabilityStatus", JSONObject().put("status", "OK"))
            .put("videoDetails", JSONObject().put("videoId", id))
            .put("streamingData", JSONObject().put("expiresInSeconds", "99121"))
        assertEquals(21600L, YtPolicy.authorize(doc, id))

        val adDoc = JSONObject(doc.toString()).put("adSlots", JSONArray().put(JSONObject()))
        assertThrows(Exception::class.java) { YtPolicy.authorize(adDoc, id) }

        val url = "https://rr1---sn-abc-123.googlevideo.com/videoplayback?expire=9999999999&mn=sn-abc-123%2Csn-def-456&fvip=2"
        assertTrue(YtPolicy.isValidMediaOrigin(url))
        assertFalse(YtPolicy.isValidMediaOrigin("https://r1.googlevideo.com.evil.example/videoplayback?expire=12"))
        assertEquals(
            "https://rr2---sn-def-456.googlevideo.com/videoplayback?expire=9999999999&mn=sn-abc-123%2Csn-def-456&fvip=2",
            YtPolicy.secondHost(url)
        )

        val fmts = listOf(
            JSONObject().put("itag", 140).put("mimeType", "audio/mp4; codecs=\"mp4a.40.2\"")
                .put("url", url).put("contentLength", "2000000").put("bitrate", 128000),
            JSONObject().put("itag", 251).put("mimeType", "audio/webm; codecs=\"opus\"")
                .put("url", url).put("contentLength", "2500000").put("bitrate", 160000)
        )
        assertEquals(listOf(251L, 140L), YtPolicy.rankAudioFormats(fmts, StreamWant.PLAY, 1700000000L))
        assertEquals(listOf(140L), YtPolicy.rankAudioFormats(fmts, StreamWant.AAC, 1700000000L))

        val rawOriginal = byteArrayOf(0x0A, 0x05) + "acont".toByteArray() + byteArrayOf(0x12, 0x08) + "original".toByteArray()
        val encoded = Base64.getUrlEncoder().withoutPadding().encodeToString(rawOriginal)
        assertTrue(YtPolicy.isOriginalXtags(encoded))
        assertFalse(YtPolicy.isOriginalXtags(Base64.getUrlEncoder().withoutPadding().encodeToString("dubbed".toByteArray())))

        val master = """
            #EXTM3U
            #EXT-X-MEDIA:TYPE=AUDIO,GROUP-ID="234",YT-EXT-AUDIO-CONTENT-ID="track1",URI="https://manifest.googlevideo.com/a.m3u8"
            #EXT-X-MEDIA:TYPE=AUDIO,GROUP-ID="234",YT-EXT-AUDIO-CONTENT-ID="track2",URI="https://manifest.googlevideo.com/b.m3u8"
        """.trimIndent()
        assertEquals("https://manifest.googlevideo.com/b.m3u8", YtPolicy.parseHlsAudioPlaylist(master, "234", "track2"))
    }

    @Test
    fun jsSolverParsesPlayerIdAndSts() {
        val iframe = """var s = "/s/player/ab12cd34/player_ias.vflset/en_US/base.js";"""
        assertEquals("ab12cd34", YtJsSolver.parsePlayerId(iframe))
        assertEquals(20123, YtJsSolver.parseSignatureTimestamp("""{"signatureTimestamp":20123}"""))
        assertEquals(19999, YtJsSolver.parseSignatureTimestamp("""sts: 19999,"""))
    }

    @Test
    fun catalogParsesLoggedOutHeaderWatchTabsAndLyrics() {
        val loggedOut = JSONObject().put("responseContext", JSONObject().put(
            "serviceTrackingParams", JSONArray().put(JSONObject().put(
                "params", JSONArray().put(JSONObject().put("key", "logged_in").put("value", "0"))
            ))
        ))
        assertTrue(CatalogParser.isLoggedOut(loggedOut))

        val watch = JSONObject("""{"contents":{"singleColumnMusicWatchNextResultsRenderer":{"tabbedRenderer":{
            "watchNextTabbedResultsRenderer":{"tabs":[
              {"tabRenderer":{"title":"Lyrics","endpoint":{"browseEndpoint":{"browseId":"MPLYt_123"}}}},
              {"tabRenderer":{"title":"Related","endpoint":{"browseEndpoint":{"browseId":"MPTRt_456"}}}}
            ]}}}}}""")
        val tabs = CatalogParser.watchTabs(watch)
        assertEquals("MPLYt_123", tabs.lyricsId)
        assertEquals("MPTRt_456", tabs.relatedId)

        val timed = JSONObject("""{"contents":{"elementRenderer":{"newElement":{"type":{"componentType":{
            "model":{"timedLyricsModel":{"lyricsData":{"timedLyricsData":[
              {"cueRange":{"startTimeMilliseconds":"12345"},"lyricLine":"Xin chào"}
            ]}}}}}}}}}""")
        assertEquals("[00:12.345]Xin chào\n", CatalogParser.lyricsText(timed))
    }
}
