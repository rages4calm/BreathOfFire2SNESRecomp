-- Enemies beaten before the guide was on, from the game's own flags ($7E:5600). Start: an empty data folder with somebody's save as
-- saves/save.srm (slot 1) and BOF2_OPTIONS=FieldGuide=1. BATTLE, set before, is a formation to win for the second half.
local function guide(c) return game.command("guide", c) end
local function set(id) return rd8(0x5600 + id // 8) >> (id % 8) & 1 == 1 end
wait_until(function() return map() == 0x26C and rd16(0x0D96) == 0x26C end, 3000, "title screen")
for _ = 1, 40 do if rd8(0x1D69) ~= 0 then break end press("Start", 4, 60) end
for _ = 1, 30 do if map() ~= 0x26C then break end press("A", 4, 60) end
wait_until(free, 1500, "loaded game") frames(10)
local n, wrong = 0, 0
for id = 0, 199 do
  if set(id) then n = n + 1 end
  if guide("met " .. id) ~= (set(id) and "1 1 0" or "0 0 0") then wrong = wrong + 1 end
end
check("the guide has every enemy this save has beaten, and no other", n > 0 and wrong == 0, n .. " beaten, " .. wrong .. " wrong")
if PICTURE then guide("panel 1024 RR " .. PICTURE) end
if not BATTLE then return end
local ids, new = enemies(BATTLE), nil
for _, id in ipairs(ids) do if not set(id) then new = id end end
check("one of them was not beaten yet", new ~= nil)
battle(BATTLE) frames(150)
check("met, not beaten", guide("met " .. new):sub(1, 3) == "1 0" and not set(new), guide("met " .. new))
for i = 0, 4 do if rd8(0x1400 + 0x80 * i) == 0x81 then mainmemory.write_u16_le(0x1448 + 0x80 * i, 1) end end   -- the party has to win
fight(20000) wait_until(free, 900, "field after the battle") frames(5)
check("the game set its flag", set(new))
check("the guide counts it", guide("met " .. new):sub(1, 3) == "1 1", guide("met " .. new))
guide("clear")
check("and has it from the game after its own record is gone", guide("met " .. new) == "1 1 0", guide("met " .. new))
