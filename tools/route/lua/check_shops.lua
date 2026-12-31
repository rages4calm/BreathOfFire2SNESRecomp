-- Shop notes in every shop of Township (src/bof2_menuinfo.c), whose lists are 4 to 7 goods long.
-- From a field save (late45). Every line of a list has notes; the sell list and the
-- question before it must have none. Issue 43: the length of the list was once taken for the kind of shop.
local T = 0x55E0
local function flag(n, v) local a, m = T + n // 8, 1 << (n % 8) local b = rd8(a) mainmemory.write_u8(a, v and (b | m) or (b & ~m & 255)) end
local function notes(c, o) game.command("option", "ShopCompare=" .. c) game.command("option", "ShopOwned=" .. o) frames(4) end
local function wanted() return game.command("shopnotes", "") end
local function into(m, x, y)
  tp(m, x, y, 0, true) set_zenny(60000) press("Up", 2, 0) press("Up+A", 4, 30)
  for _ = 1, 25 do if rd16(0x0D96) == 0x263 then break end press("A", 3, 40) end
  wait_until(function() return rd16(0x0D96) == 0x263 and rd8(A_SUB) == 4 end, 600, "shop screen") frames(120)
end
-- kind: "1" beside the portraits, "2" beside the panel of the bag
local function look(name, goods, kind)
  notes(1, 1)
  check(name .. ": nothing on the question", wanted() == "0", wanted())
  press("A", 3, 90)
  check(name .. ": " .. goods .. " goods", rd8(0x1CBB) == goods - 1, rd8(0x1CBB) + 1)
  local seen = {}
  for i = 1, goods do seen[#seen + 1] = wanted() if shot then shot(name .. i) end press("Down", 3, 30) end
  check(name .. ": notes on every line", table.concat(seen) == string.rep(kind, goods), table.concat(seen))
  notes(0, 0) check(name .. ": off", wanted() == "0", wanted()) notes(1, 1)
  press("B", 3, 90) press("Down", 3, 40) press("A", 3, 120)
  check(name .. ": nothing on the sell list", wanted() == "0", wanted())
end
savestate.saveslot(7) emu.frameadvance()
for _, q in ipairs{ { 0x58, 1, 7, "1" }, { 0x5D, 2, 4, "1" }, { 0x62, 3, 6, "1" }, { 0x67, 4, 7, "1" }, { 0x6B, 5, 7, "2" }, { 0x72, 6, 6, "2" } } do
  savestate.loadslot(7) emu.frameadvance() encounters(false)
  for n = 0x50, 0x72 do flag(n, false) end
  flag(0x0F, true) flag(0x20, true) flag(0x4F + q[2], true) flag(q[1], true)
  mainmemory.write_u8(0x5060, 0x77) mainmemory.write_u8(0x5061, 0x11)
  into(0xE5 + q[2], 56, 24)
  look(string.format("tenant%02X", q[1]), q[3], q[4])
end
