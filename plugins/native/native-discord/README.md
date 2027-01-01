# Discord Rich Presence

Open Settings and switch on Share activity. Leave Discord Desktop running with activity sharing enabled. YadaMusic uses the public Application ID set in Settings. No login, bot token or Client Secret is required.

Update independently in Plugins → Refresh → Updates. On YadaMusic 2.7.0, Open leads to the plugin settings. Hosts with background panel support also show connection status and Reconnect under Installed → Discord Rich Presence → Open. Playback, pause, skipping and seeking update the activity. Rapid changes are combined. Pause hides the activity unless you select Show paused.

Cover art uses the public YouTube Music cover when available, with the video's thumbnail as a fallback. If the player receives artwork later, it updates the same activity. Discord controls the small application icon. Local files never upload artwork.

Sharing is off initially. Local music is excluded unless you opt in. Track title and artist are shared with Discord. The optional cover, album, timestamps and button use public YouTube information. Disable sharing to clear your activity. No file paths are sent.

Requires the panel and background job API in YadaMusic 2.7.0 or newer.