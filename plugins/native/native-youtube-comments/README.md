# YouTube Comments

Play a YouTube Music track, then click Comments in the sidebar or Open in the Store. Select Top or Newest and click a reply count to read the thread. Back returns to the previous page. Use Refresh to reload.

On hosts with panel UI 2, the song artwork, author photos and inline reply links appear together. Use Read more to expand a long post. A thread keeps its parent comment above the replies. Public author images are requested without account cookies and cached in memory. Older hosts keep the original list.

The panel reads public comments only while open. It sends the video's public ID and pagination tokens to www.youtube.com using the public web interface. No account cookies, API keys or local paths are sent. Comments are held in memory for the current track only. No posting or moderation is performed.

Some videos disable comments or require sign-in. The web interface can change independently of the player. Files and radio streams have no linked discussion. Requires the panel and background job API in YadaMusic 2.7.0 or newer.