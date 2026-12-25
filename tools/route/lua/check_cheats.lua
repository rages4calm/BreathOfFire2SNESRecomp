-- God mode and Endless items (src/bof2_cheats.c), each off and on. From late45.
local function opt(v) game.command("option", v) end
local function w8(a, v) mainmemory.write_u8(a, v) end
local function w16(a, v) mainmemory.write_u16_le(a, v) end
local REC, B = 0x51E0, 0x1000
opt("TextSpeed=2") opt("RandomBattles=0")
local function both(key, f) opt(key .. "=0") frames(4) local a = f() opt(key .. "=1") frames(4) local b = f() opt(key .. "=0") frames(4) return a, b end
savestate.saveslot(1) frames(3)
local function foes(f) for k = 0, 5 do local e = 0x1400 + 0x80 * k if rd8(e) ~= 0 then f(e) end end end

-- On the field: hurt and tired, and full again.
local function rest()
  savestate.loadslot(1) frames(3)
  for i = 0, 8 do w16(REC + 64 * i + 8, 5) w16(REC + 64 * i + 0x0C, 1) end
  for i = 0, 3 do w16(B + 0xA0 * i + 0x48, 5) w16(B + 0xA0 * i + 0x4C, 1) end
  frames(5)
  local n = 0
  for i = 0, 3 do local r = REC + 64 * rd8(0x5050 + i) if rd16(r + 8) == rd16(r + 0x0A) and rd16(r + 0x0C) == rd16(r + 0x0E) then n = n + 1 end end
  for i = 0, 3 do local m = B + 0xA0 * i if rd8(m) ~= 0 and rd16(m + 0x48) == 5 then n = n + 10 end end
  return n
end
local a, b = both("GodMode", rest) check("field: HP and AP are filled only by the cheat", a >= 10 and b == 4, a .. " " .. b)

-- Enemies cast at Ryu: what he loses, and whether he falls.
local function cast_at(form, spell, most)
  savestate.loadslot(1) frames(3) party("Ryu") battle(form) frames(200)
  local casts, low, blows, falls, busy, f0 = 0, 900, 0, 0, false, emu.framecount()
  while casts < most and emu.framecount() - f0 < 36000 do
    foes(function(e) w16(e + 0x48, 30000) w16(e + 0x4C, 900) end)
    local now = rd16(0x0F26) >= 0x1400 and rd8(0x0F42) == 4 and rd8(0x0F43) == spell
    if now and not busy then w16(0x1048, 900) w16(0x104A, 900) busy = true end
    if not busy then w16(0x1048, 900) w16(0x104A, 900) end
    if busy then local d = rd16(0x1072) if d > 0 and d < 0x8000 then blows = math.max(blows, d) end low = math.min(low, rd16(0x1048)) end
    if busy and not now then
      casts = casts + 1 busy = false
      if rd16(0x1048) == 0 or rd8(0x1045) & 0x80 ~= 0 then falls = falls + 1 break end
    end
    if (emu.framecount() - f0) % 40 == 0 then press("A", 2, 2) end
    emu.frameadvance()
  end
  return { low = low, falls = falls, casts = casts, blows = blows }
end
a, b = both("GodMode", function() return cast_at(0x18, 0x0A, 2) end)
check("a spell hurts without it", a.low < 900 and a.casts == 2, a.low .. " left")
check("a spell does not hurt with it, though it hits", b.low == 900 and b.blows > 0 and b.casts == 2, b.low .. " left after blows of " .. b.blows)
a, b = both("GodMode", function() return cast_at(0xC9, 0x2E, 12) end)
check("Death kills without it", a.falls == 1, a.casts .. " casts")
check("Death does nothing with it", b.falls == 0 and b.casts >= a.casts, b.casts .. " casts")

-- The fights that have to be lost: Barubary as a child, and those with an enemy of 65535 HP.
local function hurt(n)
  savestate.loadslot(1) emu.frameadvance()
  w8(0x0CA7, n) w16(0x0CA8, 0x2C0) w8(A_STEPS, 0) w8(A_REQ, 4)
  for _ = 1, 400 do if in_battle() then break end emu.frameadvance() end
  local never, most, low = false, rd16(0x104A), 9999
  for f = 1, 5000 do
    if not in_battle() then break end
    foes(function(e) never = never or rd16(e + 0x4A) == 0xFFFF end)
    for i = 0, 3 do local m = B + 0xA0 * i if rd8(m) ~= 0 and rd16(m + 0x4A) > 0 then low = math.min(low, 100 * rd16(m + 0x48) // rd16(m + 0x4A)) end end
    if low < 100 then break end
    if f % 40 == 0 then press("A", 2, 2) end
    emu.frameadvance()
  end
  return low, never
end
opt("GodMode=1")
for _, n in ipairs{ 0x02, 0x24, 0x3E, 0x47 } do local low, never = hurt(n) check(string.format("story battle %02X still hurts", n), low < 100, low .. "%, unbeatable " .. tostring(never)) end
for _, n in ipairs{ 0x29, 0x48 } do local low = hurt(n) check(string.format("story battle %02X does not hurt", n), low == 100, low .. "%") end
opt("GodMode=0")
savestate.loadslot(1) frames(3)
