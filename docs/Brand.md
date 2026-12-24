# YadaMusic for Windows

[Icon source](../assets/YadaMusic.png) · [Windows icon](../assets/YadaMusic.ico) · [Animated README banner](../media/yadamusic.svg) · [Pointer demonstration](../media/about.mp4)

The two arms form the **Y** in YadaMusic. Its right arm curves down into the head of an eighth note. The gradient runs from orange to violet.

## In the player

- [Canvas::logo](../src/canvas.cpp) draws the mark from cached Bézier paths and gradient brushes. The highlight stays inside the curves.
- [The motion model](../src/ui/identity.h) smooths pointer coordinates and playback level. [The renderer](../src/ui/identity.cpp) draws the grooves, moving reflections, wave strands, orbiting lights and radial bars in About. The ring responds to playback level. It is a decorative pattern, not a frequency measurement.
- [The title bar](../src/ui/layout.cpp) turns the menu strokes into five bars on hover. [The player](../src/ui/transport.cpp) adds a moving highlight and a 33-bar wave over the cover. The pointer effects yield to touch and reduced motion. Pausing stops the playback-driven layers.
- The README banner is self-contained SVG with CSS animation. It honors `prefers-reduced-motion`. Pointer tracking runs in the native application.

## Windows icon

To reproduce the icon from the transparent square PNG, run `pwsh -File tools/pack-icon.ps1` on Windows. The script packs 18 sizes from 16 to 256 pixels. Rebuild to embed the ICO in `YadaMusic.exe`. The PNG also serves as an image-decoder fixture. The portable archives need no loose logo files.

If you redesign the mark, update the native curves and the SVG alongside the icon. The screenshots and silent clips use an isolated demo library with fictional titles and two illustrated covers. The demo tracks and covers are excluded from the downloads.

## Logo artwork

Generated with the built-in image generation tool using this prompt.

> Use case: logo-brand. A finished transparent square 1:1 icon for YadaMusic, an expressive Windows music player. One elegant custom Y monogram fused with an eighth note. A thick rounded Y with two boldly splayed arms, a short downward stem that curls left into a single integral plump oval note head. Make it read instantly as both a Y and music. Give it a playful slight forward tilt. Think of a single continuous wide ribbon of translucent jewel glass, the left arm is luminous warm tangerine blending through coral, its fold slips behind the saturated raspberry and rich violet right arm and stem, the bottom note head gleams in iris purple. Sculpted, tangible, subtle highlights and crisp specular edge glints INSIDE the shape, silky gradients, rich color, bold clear silhouette. Front view. Impeccable professional app icon, as simple and legible as a type glyph even at 16px. Exactly one connected glyph. Center optically, filling 91% of the square with narrow even margins and no clipping. Clear alpha immediately around the mark and its curves. No background tile, no surrounding object, no circle, no outline, no exterior shadow, no loose elements or sparkles. No text or words, no watermark.
