# C++ views for YadaMusic

[Native panels and sidebar symbols](PANEL-UI.md) in Windows 2.7.1 add tabs, conversation rows, theme colors and custom drawing. Check `event.panelUI()` before using panel UI 2. ABI 1 remains compatible with 2.7.0.

For externally installed plugins, see [Local Store and the V1 module SDK](MARKET.md). The private C++ classes below are for integration into the player build.

The Windows player exposes a frame-scoped UI tree in [views.h](../src/plugins/views.h). A trusted extension can reserve a titlebar accessory, change the appearance of existing controls, draw a custom view and observe actions. Full and Lite share the API. Use the source headers that ship with the player revision you build.

The design follows the layout model of [AppKit titlebar accessories](https://developer.apple.com/documentation/appkit/nstitlebaraccessoryviewcontroller) and the snapshot semantics of [DOM queries](https://developer.mozilla.org/en-US/docs/Web/API/Document/querySelectorAll). The renderer remains native C++ and Direct2D. No JavaScript, HTML engine or CSS parser is required.

## Try the example

From a Visual Studio developer shell with the [project dependencies](../README.md) installed, configure a dedicated build folder.

```powershell
cmake -S . -B out/views-example -G Ninja -DCMAKE_BUILD_TYPE=Release -DYADA_NATIVE_UI_EXAMPLE=ON -DYADA_LYRIC_EFFECTS=OFF
cmake --build out/views-example --target YadaMusic plugin_views_test plugin_test
ctest --test-dir out/views-example -R "^(plugins|plugin_views)$" --output-on-failure
cmake --install out/views-example --prefix out/views-example/app
out/views-example/app/YadaMusic.exe --profile out/views-example/profile --plugin native-titlebar
```

Choose **Get** and confirm installation. The speaker shows the volume near Search. Click it to mute or resume, or choose Left under the plugin's Position setting. In the wide Apple layout the Home label changes to Listen now. Disable the plugin to restore the original layout. For Full set `YADA_LYRIC_EFFECTS=ON`. The example is excluded by default. Neither building the plugin nor starting the app grants activation.

See the [manifest](native/native-titlebar/plugin.json), [complete example](native/native-titlebar/plugin.inl), [CMake list](../cmake/Community.cmake) and [host registry](../src/ui/native_plugins.cpp). New modules follow the [native review process](API.md#native-extensions). Native code has full application privileges. Only reviewed, compiled modules can use this API. The Lua Store cannot install DLLs or execute C++ source. Use `--safe-mode` to disable plugins for a launch.

## Add a sidebar item

Full supports the optional external [osu package](native/native-osu/README.md). Register items during `views` with `doc.sidebar().add({"library", L"osu", ic::album, selected})`. The same plugin's `activate(App&, const Entry&, std::string_view)` receives the local ID `library`. The first sidebar item also receives the Store's Open action. Use `--plugin native-osu:open` to open it in a profile where the plugin is already installed and enabled. IDs must be unique across the module's titlebar and sidebar. The host owns placement, selection animations, accessibility labels and hit testing. For Pulse's loading and pull captions, target `#island > label.pulse`. Both expose the live caption in `Element::text`, including the current difficulty when available. Keep changes synchronous. A reader's executable name and navigation destination are chosen by reviewed native code and never by remote catalog data.

## Register views

Implement optional static callbacks on the allowlisted `Native<Tag>` specialization. Include the following snippets inside that specialization in the `pm::plugins` namespace.

```cpp
static void views(App& app, const Entry&, views::Document& doc) {
    using namespace pm::plugins::views;
    if (!doc.querySelector("#titlebar")) return;
    const bool playing = app.playing;
    doc.titlebar().reserve({
        .id = "transport", .label = playing ? L"Pause" : L"Play",
        .edge = Edge::Trailing, .width = 104, .minimum = 38, .priority = 10,
        .paint = [playing](Paint& p) {
            auto box = p.rect.inset(2*p.press);
            p.canvas.box(box, 9, p.theme.accent.alpha(.16f + .12f*p.hover));
            p.canvas.icon(playing ? ic::pause : ic::play_arrow,
                          box, 18, p.theme.accent, true);
        }
    });
    doc.edit("#sidebar > button.home", [](const Element& e, Style& s) {
        s.text = e.selected ? L"Listening" : L"Home";
        s.radius = 8;
    });
    doc.replace("#player button.play", [](Paint& p) {
        auto b = p.rect.inset(2*p.press);
        p.canvas.box(b, b.h*.5f, p.theme.accent);
        p.canvas.text(p.element.text, b, 13, p.theme.onAccent, 620, Mid);
    });
}

static void activate(App& app, const Entry&, std::string_view id) {
    if (id == "transport") app.action(A::Play);
}
```

Register on each call to `views`. Omit a reservation to remove it. The host lays out the search field, Back, page title and page commands, then clips each painter to its available rectangle. All dimensions are in device-independent pixels. Use `p.rect` for drawing and `element.bounds` for client geometry. Never assume a fixed screen origin or scale.

- ID is unique inside each module. The host combines the module and local ID for stable input routing. The query ID has the form `#native-titlebar-volume`. Use ASCII letters, digits, hyphens and underscores, up to 48 characters for the local ID.
- Supply a nonempty accessible label and a painter. Minimum width is 24, preferred width is at most 1024. The host accepts up to 32 reservations per document. Invalid and duplicate requests return false.
- Each lane first admits minimum widths in descending priority, then grants remaining width in that order. Ties retain registration order. Unplaced accessories have zero bounds and no click target. Accepted registration does not guarantee visibility. Accessories follow normal toolbar visibility, including temporary removal during expanded search and playback.
- Set `interactive=false` for decoration that leaves the area draggable. Interactive slots have native hit testing, hover, keyboard activation, focus and accessibility. Never register a second hit target from the painter.
- Set `p.animate=true` only while a transition needs another frame. The host honors Reduce Motion. Cached frames can replay without invoking painters. Use a player event and request a repaint for asynchronous changes.

## Query and edit

`views` runs before control layout. The initial tree contains `window#window.apple` or `window#window.material`, and the regions `#titlebar`, `#sidebar`, `#page`, `#player`, `#island` and `#dialog`. The page role reflects the destination, such as `#page.library`. Region existence alone does not imply visibility. Register edits before drawing. Inspect final visible controls after layout.

```cpp
static void inspect(App&, const Entry&, const views::Document& doc) {
    for (auto* control : doc.querySelectorAll("#player button")) {
        if (control->matches(".play") && control->closest("#player")) {
            // Copy the label or bounds here if needed after this callback.
        }
    }
}

static bool click(App&, const Entry&, const views::Element& e) {
    if (e.matches("#sidebar button.home")) {
        // Return true to consume the control's action.
    }
    return false;
}
```

`querySelector` returns the first match or null. `querySelectorAll` returns a snapshot of pointers in creation order. `closest` includes the element itself. The supported subset includes tags, `#id`, one role via `.role`, `*`, descendants, direct children, `:hover`, `:pressed`, `:selected` and `:disabled`. Selectors are case sensitive, at most 160 bytes. Invalid selectors yield no matches. There are no comma lists, arbitrary attributes, sibling operators or stylesheet strings.

| Surface | Supported operations |
| --- | --- |
| Main-window controls registered with the host | Inspect geometry, action, argument, index, label, selection, hover, press and disabled state. Observe or consume clicks. |
| Shared buttons, pills, connected controls, music navigation items and the Apple page title `#page-title` | Use `style` for fixed properties, `edit` for conditional changes and `replace` for a clipped painter. |
| Shared sliders and toggles | Supply a replacement painter. Sliders expose value, minimum and maximum. Input stays with the original control. |
| Custom page drawing, videos, taskbar windows and raw canvas primitives | No automatic element for each pixel, glyph or shape. Add a host integration point for custom render paths. |

Common roles include `.home`, `.library`, `.radio`, `.play`, `.previous`, `.next`, `.mute`, `.volume`, `.seek`, `.queue`, `.lyrics`, `.like`, `.back`, `.sort`, `.song`, `.collection`, `.tab` and `.more`. Other controls can be identified by `Element::action`, `argument` and `index`. Use enum names from [ui.h](../src/ui/ui.h) within a build. Avoid depending on localized strings or persisting numeric enum values.

Rules apply in registration order, with the last assignment winning per property. A custom painter takes precedence over default styling. Up to 128 rules can be registered. Replacements retain the original action, focus and hit rectangle. The Store action and Settings section controls bypass the click filter. Window controls bypass shared face replacement.

## Lifetime and recovery

All callbacks run on the UI thread. Copy data into lambdas by value. Never retain the document, element pointers, entry references, the canvas or the paint context. Keep drawing balanced and avoid blocking I/O, changing plugin registration or dispatching actions from layout and paint callbacks. The host rolls back reservations and rules if registration throws. A painter exception disables its owner. These guards cannot isolate crashes, memory corruption or unbalanced graphics state in trusted C++ code.

`click` handles activations tied to a specific control. Use the existing `action` callback for other commands, including shortcuts. Dispatch accessory commands from `activate`. Use the existing `event` shutdown notification for longer-lived resources.
