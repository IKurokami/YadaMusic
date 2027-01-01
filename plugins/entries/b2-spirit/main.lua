-- SPDX-License-Identifier: GPL-3.0-only
-- Visual gestures only. The player retains all mouse input.
if yada.event == "frame" and yada.full then
    use("flight.lua")(yada, yada.settings)
end