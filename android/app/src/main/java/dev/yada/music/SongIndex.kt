package dev.yada.music

/** Built once per library revision on a worker. The lists retain references
 * to the same Song instances, in the same order as the source catalogue.
 */
internal class SongIndex(val songs: List<Song>) {
    val byId = songs.associateBy(Song::id)
    private val albums = songs.groupBy(Song::album)
    private val artists = songs.groupBy(Song::artist)
    val albumPages = albums.keys.filter(String::isNotBlank).sorted().map { CollectionPage(Group.Album, it) }
    val artistPages = artists.keys.sorted().map { CollectionPage(Group.Artist, it) }

    fun album(title: String) = albums[title].orEmpty()
    fun artist(name: String) = artists[name].orEmpty()
}
