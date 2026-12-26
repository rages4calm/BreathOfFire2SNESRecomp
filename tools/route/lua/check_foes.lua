-- Enemy toughness and enemy damage (src/bof2_foes.c). From a field save with a full party (late45).
local function opt(v) game.command("option", v) end
local function w16(a, v) mainmemory.write_u16_le(a, v) end
local STATS, NEVER = 0x59000, 0xFFFF
local PERCENT = { [0] = 50, 75, 100, 125, 150, 200, 300 }
local function record(id) return rom16(STATS + 32 * id + 8) end
local function scaled(v, p) if v == NEVER then return v end return math.min(32767, (v * p + 50) // 100) end
local function start(f, scripted)
  savestate.loadslot(7) emu.frameadvance() encounters(false)
  if not scripted then battle(f, nil, true) else
    mainmemory.write_u8(0x0CA7, f) w16(0x0CA8, 0x2C0) mainmemory.write_u8(A_STEPS, 0) mainmemory.write_u8(A_REQ, 4)
    for _ = 1, 400 do if in_battle() then break end emu.frameadvance() end
  end
  for _ = 1, 300 do if rd8(0xF00) == 2 and rd8(0xF01) == 6 then break end emu.frameadvance() end
  frames(4)
end
savestate.saveslot(7) emu.frameadvance()

-- HP, for every step of the option. $29 is a scripted battle.
local seen, bad = 0, {}
for o = 0, 6 do
  opt("EnemyToughness=" .. o)
  for _, f in ipairs{ 0x0E, 0x55, 0xE8 } do
    start(f)
    for i = 0, 4 do local a = 0x1400 + 0x80 * i
      if rd8(a) ~= 0 then
        local want = scaled(record(rd8(a + 0x0E)), PERCENT[o])
        seen = seen + 1
        if rd16(a + 0x4A) ~= want or rd16(a + 0x48) ~= want then
          bad[#bad + 1] = string.format("option %d, enemy %d: %d of %d, not %d", o, rd8(a + 0x0E), rd16(a + 0x48), rd16(a + 0x4A), want)
        end
      end
    end
  end
end
check("HP is the record's, times the option", seen > 20 and #bad == 0, seen .. " enemies " .. table.concat(bad, "; "))

-- Bosses that go by fixed numbers. Barubary: his attack is 100, 125 or 150 percent above 2500, above 1250 and below.
local function find(id)                                      -- the scripted battles this enemy is in
  for f = 1, 0x48 do if f ~= 0x46 then
    start(f, true)
    if rd8(0x140E) == id and rd8(0x1400) ~= 0 then return f end
  end end
end
opt("EnemyToughness=2") start(0x48, true)
check("the last Barubary fight", rd8(0x140E) == 129 and rd16(0x1448) == 3750 and rd16(0x144A) == record(129),
  rd8(0x140E) .. " " .. rd16(0x1448) .. "/" .. rd16(0x144A))
opt("EnemyToughness=5") start(0x48, true)
check("twice as tough: he begins with 7500 of 10000", rd16(0x1448) == 7500 and rd16(0x144A) == 10000, rd16(0x1448) .. "/" .. rd16(0x144A))

local function rounds(n, hp)                                 -- everyone attacks, nobody falls
  local seen, last = {}, game.command("foe")
  for f = 1, n do
    for i = 0, 3 do local a = 0x1000 + 0xA0 * i if rd8(a) > 0 then for _, o in ipairs{ 0x48, 0x4A } do w16(a + o, 900) end end end
    w16(0x1448, hp)
    if f % 15 < 3 then joypad.set({ A = true }, 1) end
    emu.frameadvance()
    local s = game.command("foe")
    if s ~= last then seen[#seen + 1] = s last = s end
  end
  return seen
end
local function looks(o, hp, most)
  opt("EnemyToughness=" .. o) start(0x48, true)
  local seen = rounds(900, hp)
  local ok = #seen > 0
  for _, s in ipairs(seen) do local a, b, c = string.match(s, "(%d+) (%d+) (%d+)")
    if tonumber(b) ~= most or tonumber(c) ~= tonumber(a) * 5000 // most then ok = false end end
  check(string.format("at %d of %d he looks at his HP as if it were of 5000", hp, most), ok, table.concat(seen, "; "))
end
looks(5, 6000, 10000) looks(2, 3000, 5000) looks(0, 1500, 2500)

-- Damage to members, the same fight and the same dice each time.
local function taken(o)
  opt("EnemyDamage=" .. o)
  savestate.loadslot(8) emu.frameadvance()
  local blows, last = {}, {}
  for f = 1, 1500 do
    for i = 0, 3 do local a = 0x1000 + 0xA0 * i
      if rd8(a) > 0 then
        local b = rd16(a + 0x72)
        if b ~= (last[i] or 0) and b > 0 and b < 0x8000 then blows[#blows + 1] = b end
        last[i] = b
        w16(a + 0x48, 900) w16(a + 0x4A, 900)
      end
    end
    for i = 0, 4 do local a = 0x1400 + 0x80 * i if rd8(a) > 0 then w16(a + 0x48, 9999) w16(a + 0x4A, 9999) end end
    if f % 15 < 3 then joypad.set({ A = true }, 1) end
    emu.frameadvance()
  end
  return blows
end
opt("EnemyToughness=2") start(0xE8) savestate.saveslot(8) emu.frameadvance()
local plain = taken(2)
check("enemies hit the party", #plain >= 2, #plain)
for o = 0, 6 do
  local now = taken(o)
  local first, want = now[1], math.min(999, math.max(1, (plain[1] * PERCENT[o] + 50) // 100))
  check("damage at " .. PERCENT[o] .. "%", first == want, tostring(first) .. ", normally " .. plain[1])
end
opt("EnemyDamage=2")
