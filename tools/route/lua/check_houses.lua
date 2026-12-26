-- Shared houses (src/bof2_houses.c). From a field save (late45). PART = 1 (who is offered a place) or 2 (life in the houses), or both.
local T = 0x55E0
local function flag(n, v) local a, m = T + n // 8, 1 << (n % 8) local b = rd8(a) mainmemory.write_u8(a, v and (b | m) or (b & ~m & 255)) end
local function has(n) return rd8(T + n // 8) >> (n % 8) & 1 == 1 end
-- flag, house, map where the person waits, needs the grown town; those who live alone
local P = {
  { 0x58, 1, 0x093 }, { 0x59, 1, 0x07E }, { 0x5A, 1, 0x10C }, { 0x5B, 1, 0x07F }, { 0x5C, 1, 0x12C },
  { 0x5D, 2, 0x0CD }, { 0x5E, 2, 0x065 }, { 0x5F, 2, 0x03A }, { 0x60, 2, 0x020 }, { 0x61, 2, 0x027 },
  { 0x62, 3, 0x0C3 }, { 0x63, 3, 0x08A }, { 0x64, 3, 0x024 }, { 0x65, 3, 0x07C }, { 0x66, 3, 0x133 },
  { 0x67, 4, 0x10C }, { 0x68, 4, 0x118 }, { 0x69, 4, 0x100 }, { 0x6A, 4, 0x0CB },
  { 0x6B, 5, 0x093 }, { 0x6C, 5, 0x103 }, { 0x6D, 5, 0x0B2 }, { 0x6E, 5, 0x108 },
  { 0x6F, 6, 0x131 }, { 0x70, 6, 0x105 }, { 0x71, 6, 0x0F8 }, { 0x72, 6, 0x0D0 },
}
local ALONE = { [0x58] = 1, [0x5D] = 1, [0x62] = 1, [0x66] = 1, [0x67] = 1, [0x6B] = 1, [0x6C] = 1, [0x6D] = 1, [0x6E] = 1, [0x6F] = 1, [0x72] = 1 }
local function walkable_at(x, y) local k = terrain(x, y) return k == 0 or k == 6 or k == 14 end
savestate.saveslot(7) emu.frameadvance()
local function town(tenants, on)
  game.command("option", "DeHouses=" .. (on and 1 or 0))
  savestate.loadslot(7) emu.frameadvance() encounters(false)
  for n = 0x50, 0x72 do flag(n, false) end
  flag(0x0F, true) flag(0x20, true)
  for _, p in ipairs(tenants) do flag(p[1], true) flag(0x4F + p[2], true) end
end
-- The people on the map, by their record in the list.
local function there()
  local s, n = {}, 0
  for i = 0, 11 do local a = PEOPLE + 0x40 * i if rd8(a) ~= 0 then local r = rd16(a + 0x3E) s[r] = (s[r] or 0) + 1 n = n + 1 end end
  return s, n
end
local function same(a, b) for k in pairs(a) do if not b[k] then return false end end for k in pairs(b) do if not a[k] then return false end end return true end

if not PART or PART == 1 then
  local asked, refused, bad = 0, {}, {}
  for n, p in ipairs(P) do if not HALF or n % 2 == HALF then
    local other
    for _, q in ipairs(P) do if q[2] == p[2] and q[1] ~= p[1] and not ALONE[q[1]] and q[3] ~= p[3] then other = q end end
    other = other or { p[1] == 0x6B and 0x6C or 0x6B, 5, 0 }
    local seen, door = {}, entrances()[p[3]]             -- 12C has none: look, but do not walk up
    for k, c in ipairs{ { {}, false }, { { other }, false }, { { other }, true } } do
      town(c[1], c[2]) if door then tp(p[3], nil, nil, nil, true) else tp(p[3], 8, 8, 2, true) end seen[k] = there()
    end
    local want = ALONE[p[1]] and seen[2] or seen[1]
    if not same(seen[3], want) then bad[#bad + 1] = string.format("%02X", p[1]) end
    -- Ask that person for the house, empty and shared. The face is the one from the house (bytes 1 and 2 of the record).
    if not ALONE[p[1]] then
      local function yes(tenants, on, face)
        town(tenants, on) tp(p[3], door and door[1] or 8, door and door[2] or 8, 2, true)
        for i = 0, 11 do local a = PEOPLE + 0x40 * i
          if rd8(a) ~= 0 and rom16(0x70001 + rd16(a + 0x3E)) == face then
            for _, d in ipairs{ { 0, 1, "Up", 0 }, { 0, -1, "Down", 2 }, { 1, 0, "Left", 3 }, { -1, 0, "Right", 1 }, { 0, 2, "Up", 0 } } do
              local x, y = person(i)
              if walkable_at(x + d[1], y + d[2]) then
                tp(p[3], x + d[1], y + d[2], d[4], true) press(d[3], 2, 0) press(d[3] .. "+A", 4, 20)
                for _ = 1, 60 do if has(p[1]) or free() then break end press("A", 2, 12) end
                if has(p[1]) then return true end
                if not free() then return false end
              end
            end
          end
        end
        return false
      end
      town({ p }, false) tp(0xD3 + p[2], 23, 27, 0, true)
      local face
      for i = 0, 11 do local a = PEOPLE + 0x40 * i if rd8(a) ~= 0 and person(i) > 0 then face = rom16(0x70001 + rd16(a + 0x3E)) end end
      local alone = yes({}, false, face)
      local both = alone and yes({ other }, true, face) and has(other[1])
      if alone then asked = asked + 1 if not both then refused[#refused + 1] = string.format("%02X", p[1]) end end
      print(string.format("note: %02X %s", p[1], not alone and "says no yes from here" or both and string.format("moves in with %02X", other[1]) or "does not move in"))
    end
  end end
  check("who waits: as with a free house for those who can share, as before for the others", #bad == 0, table.concat(bad, " "))
  check("who says yes to an empty house says yes to a shared one", asked >= 3 and #refused == 0, asked .. " asked; " .. table.concat(refused, " "))
end

if not PART or PART == 2 then
  local bad, met = {}, 0
  for _, base in ipairs{ 0xD4, 0xDD, 0xE6 } do for h = 1, 6 do if h ~= 5 then
    local who = {}
    for _, p in ipairs(P) do if p[2] == h and not ALONE[p[1]] then who[#who + 1] = p end end
    local m = base + h - 1
    town(who, true) tp(m, 23, 27, 0, true)
    local function here(i) return rd8(PEOPLE + 0x40 * i) ~= 0 and person(i) > 0 end   -- D4 has a thing at 0,0
    local at, n = {}, 0
    for i = 0, 11 do if here(i) then local x, y = person(i) local k = x .. "," .. y
      if at[k] then bad[#bad + 1] = string.format("%X: two at %s", m, k) end at[k] = true n = n + 1 end end
    if n ~= #who then bad[#bad + 1] = string.format("%X: %d of %d", m, n, #who) end
    savestate.saveslot(8) emu.frameadvance()
    for i = 0, 11 do
      savestate.loadslot(8) emu.frameadvance()
      if here(i) then
        talk(i) met = met + 1
      end
    end
  end end end
  check("everyone has a place of their own and answers", #bad == 0 and met >= 45, met .. " " .. table.concat(bad, "; "))
end
game.command("option", "DeHouses=0")
