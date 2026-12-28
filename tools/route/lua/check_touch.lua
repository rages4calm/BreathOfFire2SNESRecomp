-- The touch panel's "Field guide" and "Change party" (Android; the test command "touch" stands in for the finger). Issue 34:
-- they did nothing. Start: a save on the field with five members and a home in Township. The last tap opens the guide, which
-- holds the game, so the run ends there with a timeout; game.log must then say: panel 'field guide' OPEN.
local function opt(v) return game.command("option", v) end
local function touch(v) return game.command("touch", v) end   -- answers: guide open, guide on, Change party
opt("RandomBattles=0") opt("TextSpeed=2")
wait_until(free, 600, "field") frames(20)
savestate.saveslot(9) emu.frameadvance()
local function fresh(guide, party) savestate.loadslot(9) emu.frameadvance() opt("FieldGuide=" .. guide) opt("PartyChange=" .. party) frames(2) end
local function tap(bit) touch(bit) frames(6) touch("0") end
for on = 1, 0, -1 do
  fresh(0, on) tap("2000")
  wait_until(function() return mode() == 6 end, 200, "the party screen, with the option " .. (on == 1 and "on" or "off") .. " before")
  check("Change party opens and is on", touch("0") == "0 0 1", touch("0"))
end
fresh(0, 0) press("X", 4, 90)
check("the game's menu", mode() == 6)
tap("1000") frames(40)
check("in a menu the guide stays off and shut", touch("0") == "0 0 0", touch("0"))
fresh(0, 0) print("NOTE now the guide opens and holds the game") tap("1000")
fail("the guide did not open")
