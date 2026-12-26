/* Shared houses in Township: people who open no shop can live together.
 *
 * Nothing is stored in a new way. Each tenant has a flag of their own (kTown, bof2_guide_town.c), and the lists of the
 * people inside a house look at that flag alone, so two flags show two people. What keeps a second one out is the flag
 * of the house, which the list and the talk of each candidate ask for: "active while flag N is clear" ($C3:C04C) and
 * "active while flag N is set" ($C3:C05B). On the map where a candidate waits, a house that still has room for that
 * person now counts as free. The carpenters' maps ask for the same flags and have no candidate, so the town grows as always.
 *
 * Who keeps a house alone: a shop, and the one who keeps things safe, because the door then leads to the shop's own room and
 * nobody could reach the others; the one with the cats, which take every place there is for people; and all of the fifth
 * house, whose stories count the time with one and the same number ($7E:56A6).
 *
 * In two rooms people have the same place, as they never met: those get another one while others live there ($C3:BC68). */
#include "bof2_fieldguide.h"
#include "bof2_options.h"

#include "common_cpu_infra.h"
#include "common_rtl.h"

enum { MAP = 0x0C99, HOUSE = 0x50, CLEAR_YES = 0xC052, SET_YES = 0xC061, NO = 0xC064 };

int TownShared(void) { return g_bof2_opt[OPT_DE_HOUSES]; }

/* Can these two live in one house? */
int TownTogether(int a, int b)
{
    enum { SAFE = 0x6F, CATS = 0x66, FIFTH = 4 };
    if (!TownShared() || kTown[a].house == FIFTH) return 0;
    for (int i = 0; i < 2; i++, a = b)
        if (kTown[a].shops || kTown[a].flag == SAFE || kTown[a].flag == CATS) return 0;
    return 1;
}

/* Is there room for person i: an empty house, or one whose tenants all share it. */
int TownRoom(int i)
{
    int others = 0;
    if (FgFlag('N', kTown[i].flag)) return 0;
    for (int k = 0; k < TOWN_PEOPLE; k++) {
        if (kTown[k].house != kTown[i].house || !FgFlag('N', kTown[k].flag)) continue;
        if (!TownTogether(i, k)) return 0;
        others = 1;
    }
    return others || !FgFlag('N', HOUSE + kTown[i].house);
}

/* A is the flag. 1: it is the flag of a house that has room for the person who waits on this map. */
static int Room(const CpuState *cpu)
{
    const int flag = cpu->A & 0xFF, map = cpu->ram[MAP] | cpu->ram[MAP + 1] << 8;
    if (!TownShared() || flag < HOUSE || flag >= HOUSE + TOWN_HOUSES) return 0;
    for (int i = 0; i < TOWN_PEOPLE; i++)
        if (kTown[i].map == map && kTown[i].house == flag - HOUSE) return TownRoom(i);
    return 0;
}

uint32 Bof2HouseFree(CpuState *cpu, uint32 pc24)     /* before JSL $C0:5F16: is the flag clear? */
{
    return Room(cpu) ? (pc24 & 0xFF0000u) | CLEAR_YES : 0;
}

uint32 Bof2HouseTaken(CpuState *cpu, uint32 pc24)    /* the same place of "is it set?" */
{
    if (Room(cpu)) return (pc24 & 0xFF0000u) | NO;
    return g_bof2_opt[OPT_DE_BOOMBADA] ? Bof2DeBoombada(cpu, pc24) : 0;
}

/* The place in a person's record: y's low half and x's high half in the first byte, the others in the second. */
#define PLACE(x, y) ((x) >> 4 | ((y) & 15) << 4 | ((y) >> 4) << 8 | ((x) & 15) << 12)

uint32 Bof2HousePlace(CpuState *cpu, uint32 pc24)    /* before STA $1C: A is the place, X the record; its flag stands before it */
{
    static const struct { uint16 map, from, to; uint8 flag; } kMoved[] = {
        { 0xDE, PLACE(23, 22), PLACE(26, 23), 0x60 }, { 0xDE, PLACE(23, 22), PLACE(20, 22), 0x61 },
        { 0xE0, PLACE(23, 25), PLACE(25, 24), 0x6A },
    };
    const int map = cpu->ram[MAP] | cpu->ram[MAP + 1] << 8;
    (void)pc24;
    for (size_t i = 0; i < sizeof kMoved / sizeof kMoved[0]; i++) {
        if (map != kMoved[i].map || cpu->A != kMoved[i].from || cpu_read8(cpu, 0xC7, (uint16)(cpu->X - 1)) != kMoved[i].flag) continue;
        int live = 0;
        for (int k = 0; k < TOWN_PEOPLE; k++) live += kTown[k].house == map - 0xDD && FgFlag('N', kTown[k].flag);
        if (live > 1) cpu->A = kMoved[i].to;
    }
    return 0;
}

void Bof2HousesApply(void)
{
    /* always: they who moved in together stay, also with the option off */
    Bof2Arm(0xC3BC68, 1);
    Bof2Arm(0xC3C04C, g_bof2_opt[OPT_DE_HOUSES]);
    Bof2Arm(0xC3C05B, g_bof2_opt[OPT_DE_HOUSES] || g_bof2_opt[OPT_DE_BOOMBADA]);
}
