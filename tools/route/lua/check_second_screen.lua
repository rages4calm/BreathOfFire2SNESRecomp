-- The Field Guide on the second screen of an Android device, without one: the test command "screen" stands in for the
-- screen and the finger. Start: a save on the field with the guide's pages filled (a late one). SHOT, set before, is a folder for pictures.
local function opt(v) return game.command("option", v) end
local function screen(v) return game.command("screen", v) end
local function tap(x, y) screen(("down %d %d"):format(x, y)) screen(("up %d %d"):format(x, y)) frames(6) screen("") frames(3) return screen("") end
local function has(name, answer, want) check(name, answer:find(want, 1, true) ~= nil, answer) end
local shots = SHOT
local function shot(name) frames(14) screen("") if shots then screen("shot " .. shots .. "/" .. name .. ".ppm") end end
opt("RandomBattles=0")
wait_until(free, 600, "field") frames(20)
opt("FieldGuide=0") opt("SecondScreen=1") frames(5)
has("no picture while there is no screen", screen(""), " w=0 ")
screen("size 1024 768") frames(20) has("a 4:3 screen is filled", screen(""), " w=592 ")
screen("size 1240 1080") frames(20) has("a nearly square one too", screen(""), " w=512 ") shot("off")
check("the guide is off", opt("FieldGuide") == "0")
tap(60, 432) check("a tap switches the guide on", opt("FieldGuide") == "1") frames(20) shot("map")
has("it follows the party", screen(""), "follow=1")
screen("size 1920 1080") frames(20) has("a 16:9 screen gets a wider picture", screen(""), " w=768 ")
-- the tabs, by their order over the width
local function tab(i) return tap(36 + math.floor((768 - 72) * (i + 0.5) / 6), 18) end
for i, name in ipairs { "map", "world", "monsters", "shamans", "town", "notes" } do has("tab " .. name, tab(i - 1), "page=" .. (i - 1) .. " ") shot("tab_" .. name) end
tab(2) has("a line of the list", tap(80, 60 + 17 * 5 + 6), "sel=5 ")
screen("down 80 300") for y = 290, 100, -10 do screen("move 80 " .. y) frames(1) end screen("up 80 100") frames(6)
has("the list goes with the finger", screen(""), "top=11 ") shot("scrolled")
tab(1) local z = tonumber(screen(""):match("zoom=(%d)"))
has("Zoom", tap(30, 432), "zoom=" .. (z + 1) % 3 .. " ")
screen("down 200 200") for x = 200, 120, -8 do screen("move " .. x .. " 200") frames(1) end screen("up 120 200") frames(6)
check("the map goes with the finger", screen(""):match("pan=(%-?%d+)") ~= "0", screen(""))
has("Follow me", tap(160, 432), "pan=0,0 ")
local n = tonumber(screen(""):match("notes=(%d+)"))
has("Note", tap(90, 432), "notes=" .. n + 1)
has("and away again", tap(90, 432), "notes=" .. n)
has("Swap screens", tap(700, 432), "option=2 ") has("and back", tap(700, 432), "option=1 ")
screen("want 2") frames(3) has("chosen in the touch panel", screen(""), "option=2 ")
screen("want 0") frames(3) has("off", screen(""), "option=0 ")
screen("size 0 0") frames(5) tap(80, 200) screen("size 1240 1080") frames(20) has("a finger from before the screen came back counts for nothing", screen(""), "page=")
print("DONE")
