# Native views in Windows 2.8.1

A native plugin receives synchronous events through [YadaPluginV1](sdk/yada_plugin.h). The player owns the view tree. Register controls during each `views` event and use the target ID to paint or handle activation. [Titlebar Volume](native/native-titlebar/plugin.cpp) demonstrates the full flow with the [C++ wrapper](sdk/yada.hpp).

## Register a button

This example uses the same relative SDK path as the native samples. It adds a sidebar button and renames Home for the Apple layout.

```cpp
#include "../../sdk/yada.hpp"

void YadaPluginV1(const YadaEventV1* event) {
    yada::Event e{event};
    if (!e.valid()) return;
    if (e.name() == "views") {
        e.send("sidebar.add", "example-mute", "Toggle mute", 0);
        if (e.get("layout") == "apple") {
            e.send("view.text", "#sidebar > button.home", "Listen now");
            e.send("view.radius", "#sidebar > button.home", "", 7);
        }
    } else if (e.name() == "activate" && e.target() == "example-mute") {
        e.send("mute");
    }
}
```

The last argument to `sidebar.add` marks the selected state. The host reserves up to four sidebar items. For titlebar controls, use `titlebar.left` or `titlebar.right` with an accessible label and width in DIPs. The host can omit accessories when the window is narrow.

## Select and inspect views

Use a stable selector such as `#sidebar > button.home`. The element may be absent in another layout. During `inspect` read its text with `e.get("text:#sidebar > button.home")`. Handle an empty result.

| Command during `views` | Value | Number |
|---|---|---|
| `view.text` | Replacement text | |
| `view.prefix` | Text before the existing label | |
| `view.radius` | Empty | Radius in DIPs, 0 to 128 |
| `view.ink` or `view.fill` | Empty | RGB, for example `0x2473cf` |
| `view.paint` | Paint target ID | |

## Paint and activate

On `paint`, check `e.target()`. Use the supplied width, height, hover and press values. Pass UTF-8 text or a null rectangle label to `event->draw` with an ARGB color. Request another frame only during motion and respect `e.get("reduced")`. On `activate` match the same ID and send the relevant command. See [host operations](MARKET.md#abi-1) and [live drawing helpers](sdk/LIVE.md).

Keep events short. Never retain host pointers, call UI functions from a worker or let an exception cross the ABI. Stop and join workers at shutdown. Settings changes and updates can cause a fresh startup.
