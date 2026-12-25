-- Cursor memory (src/bof2_cursor.c): off, on, the next battle, a save state, things that are gone. From late45.
local function opt(v) game.command("option", v) end
local function w8(a, v) mainmemory.write_u8(a, v) end
local function w16(a, v) mainmemory.write_u16_le(a, v) end
local function st() return rd8(0x0F00) * 65536 + rd8(0x0F01) * 256 + rd8(0x0F02) end
local MENU, SPELLS, BAG = 0x020602, 0x5420, 0x5060
local ORDER = { "Nina", "Ryu", "Sten", "Bow" }
local LIST = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x21, 0x22 }
local function top()                                      -- nobody dies, everyone can cast
  for i = 0, 3 do local a = 0x1000 + 0xA0 * i
    if rd8(a) > 0 then for _, o in ipairs{ 0x48, 0x4A, 0x4C, 0x4E } do w16(a + o, 900) end end end
  for i = 0, 4 do local a = 0x1400 + 0x80 * i
    if rd8(a) > 0 then w16(a + 0x48, 9999) w16(a + 0x4A, 9999) w16(a + 0x62, 1) end end
end
local function member() return rd8(0x0F21) // 2 end
local function turn(m)                                    -- wait for member m's command window
  for _ = 1, 4000 do top() if st() == MENU and member() == m then frames(6) return end emu.frameadvance() end
  fail(string.format("the menu of member %d: state %06X, member %d, row %d", m, st(), member(), rd8(0x0F03)))
end
local function row() return rd8(0x0F03) end
local function to_row(r) for _ = 1, 4 do if row() == r then return end press("Down", 2, 6) end fail("row " .. r) end
local function open_list(r) to_row(r) press("A", 2, 16) check("the list opens", rd8(0x0F02) == (r == 4 and 10 or 18), rd8(0x0F02)) end
local function under() return rd8(0x0F43) end
local ONE = rom8(0x236BD) == 2                             -- Ryusui's lists: one name to a line
local function pick(at) if ONE then for _ = 1, at do press("Down", 2, 6) end return end if at % 2 == 1 then press("Right", 2, 6) end for _ = 1, at // 2 do press("Down", 2, 6) end end
local function confirm(m)                                 -- the target the game offers
  for _ = 1, 6 do if st() == MENU and member() ~= m or rd8(0x0F00) ~= 2 then return end press("A", 2, 14) end
  fail("no order for member " .. m)
end
local function attack(m) to_row(0) confirm(m) end
local function start() battle(0xE8) frames(200) turn(1) end

party(table.unpack(ORDER)) encounters(false)
local nina = SPELLS + 32 * 4
for i = 0, 31 do w8(nina + i, LIST[i + 1] or 0) end
for i = 0, 47 do w16(BAG + 2 * i, 0) end
local HERB = {} for id = 1, 90 do local b = rom8(0x70000 + 16 * id + 12) if b & 1 == 0 and b & 0x20 == 0 and #HERB < 14 then HERB[#HERB + 1] = id end end
for k, v in ipairs(HERB) do if v == 1 then HERB[k] = HERB[11] end end HERB[11] = 1    -- a herb, in every language
for i, id in ipairs(HERB) do w8(BAG + 2 * i - 2, id) w8(BAG + 2 * i - 1, 9) end
frames(4)

-- One round of orders: Nina a spell far down her list, Ryu an item, Sten attacks, Bow uses the skill.
local SPELL, ITEM = LIST[12], HERB[11]
local skill
local function first_round()
  open_list(4) pick(11) check("the spell is under the cursor", under() == SPELL, under()) confirm(1)
  turn(2) open_list(6) pick(10) check("the item is under the cursor", under() == ITEM, under()) confirm(2)
  turn(3) attack(3)
  turn(4) skill = rd8(rd16(0x0F26) + 0x8C)
  if skill ~= 0 then to_row(2) confirm(4) else attack(4) end
end

opt("CursorMemory=0") start() first_round() turn(1)
check("off: the menu opens at the top", row() == 0, row())
open_list(4) check("off: the list opens at the top", under() == LIST[1] and rd8(0x0F1A) == 0, under())

-- Leave that battle: all enemies fall.
local function leave()
  for _ = 1, 6 do if st() == MENU then break end press("B", 2, 14) end
  for i = 0, 4 do local a = 0x1400 + 0x80 * i if rd8(a) > 0 then w16(a + 0x48, 1) end end
  local real = top
  top = function() end
  for f = 1, 12000 do if free() then break end if f % 20 == 0 then press("A", 2, 2) end emu.frameadvance() end
  top = real
  check("the battle is over", free())
  frames(30)
end
leave()

opt("CursorMemory=1") frames(4) start()
check("on: nothing is remembered yet", row() == 0, row())
first_round()
local function remembered(when)
  turn(1) check(when .. ": Nina's menu is on Spell", row() == 4, row())
  open_list(4) check(when .. ": and her list on the spell", under() == SPELL, under())
  press("B", 2, 14) check(when .. ": B goes back to Spell", st() == MENU and row() == 4, row())
end
remembered("next round")
savestate.saveslot(2) frames(2)
press("A", 2, 16)
confirm(1)
check("only A was pressed, and the same spell is cast", rd8(0x1000 + 0x6E) == 4 and rd8(0x1000 + 0x6F) == SPELL, rd8(0x1000 + 0x6F))
turn(2) check("Ryu's menu is on Item", row() == 6, row())
open_list(6) check("and on the item", under() == ITEM, under())
press("B", 2, 14) press("B", 2, 14) turn(1) check("B to the member before: still on Spell", row() == 4, row())
confirm(1) turn(2) attack(2)
turn(3) check("Sten's menu is on Attack", row() == 0, row()) attack(3)
turn(4) check("Bow's menu is on the skill", row() == (skill ~= 0 and 2 or 0), row())
if skill == 0 then print("note: Bow has no skill here") end
attack(4)
turn(1) attack(1) turn(2) check("Ryu attacked last time", row() == 0, row())

-- A save state brings its own memory back: Nina has attacked since, Ryu too.
savestate.loadslot(2) frames(4) remembered("save state")
confirm(1) turn(2) check("save state: Ryu's menu is on Item", row() == 6, row())
press("B", 2, 14) turn(1)

-- Things that changed.
w8(nina + 11, LIST[1]) w8(nina, SPELL)
open_list(4) check("the spell has moved to the first place", under() == SPELL and rd8(0x0F1A) == 0, under()) press("B", 2, 14)
w8(nina, 0x01) w8(nina + 11, 0x23)
open_list(4) check("the spell is gone: the top", under() == 0x01 and rd8(0x0F1A) == 0, under()) press("B", 2, 14)
w8(nina + 11, SPELL)
leave()
start() check("next battle: Nina's menu is on Spell", row() == 4, row())
open_list(4) check("next battle: on the spell", under() == SPELL, under()) confirm(1)
turn(2) check("next battle: Ryu's menu is on Item", row() == 6, row())
for i = 0, 1 do local a, b = rd8(BAG + 20 + i), rd8(BAG + i) w8(BAG + 20 + i, b) w8(BAG + i, a) end
open_list(6) check("the item was sorted to the first place", under() == ITEM and rd8(0x0F1A) == 0, under())
press("Down", 2, 6) press("Up", 2, 6) press("Up", 2, 10)
check("up to what Ryu wears", rd8(0x0F03) == 10, rd8(0x0F03))
for _ = 1, 3 do if rd8(0x0F03) ~= 10 then break end press("Down", 2, 10) end
check("and back down: the first entry", rd8(0x0F03) == 4 and rd8(0x0E9C) == 0x30, string.format("%X", rd8(0x0E9C)))
for i = 0, 1 do w8(BAG + i, 0) end
press("B", 2, 14) open_list(6) check("the item is used up: the top", rd8(0x0F1A) == 0 and rd8(0x0E9C) == 0x30, rd8(0x0F1A)) press("B", 2, 14)
attack(2) turn(3) attack(3) turn(4) attack(4)
turn(1) confirm(1) turn(2) attack(2) turn(3) attack(3)
for i = 0, 3 do local a = 0x1000 + 0xA0 * i if rd8(a + 0x46) == 4 then w8(a + 0x6C, rd8(a + 0x6C) | 1) end end
turn(4) attack(4) turn(1)
if rd8(rd16(0x0F26) + 0x6C) & 1 == 1 then check("silenced: on Attack", row() == 0, row()) else print("note: the silence wore off") end
opt("CursorMemory=0") frames(4)
