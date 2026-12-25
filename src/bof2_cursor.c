/* Cursor memory: in battle each member's menus open on what that member chose last.
 *
 * The original puts every cursor back to the top each time. Here the command (Attack, the member's own skill, Spell,
 * Item), the spell and the item are remembered for each member, from one battle to the next. A spell or an item is
 * remembered by its number and looked up in the list, so a new spell or a sorted bag does not matter; one that is gone
 * opens the list at the top. Running, the automatic battle and defending are not remembered.
 *
 * The battle's program keeps its data at $0F00: +$03 the command's row, +$1A how far a list is scrolled (in entries,
 * two to a line), +$26 the member's block. A window's cursor is its row in $0E8C (commands) or $30 to $3E in $0E9C (the
 * eight entries a list shows). Ryusui's lists, also in Portuguese and Definitive, have longer names: one to a line, four
 * shown; what Down adds to the cursor tells which. $C2:3213 is where every order ends up, with what was chosen in the member's block at +$6E
 * (2 attack, 4 spell, 6 item, 8 defend, $10 skill) and its number at +$6F.
 *
 * Nothing is written to the game's memory but the cursors. What is remembered travels with save states, rewind and
 * run-ahead as a small chunk after the Field Guide's, so a recording plays back the same. Off: no hooks, no chunk. */
#include "bof2_cursor.h"
#include "bof2_options.h"

#include <string.h>

#include "common_cpu_infra.h"
#include "common_rtl.h"
#include "snes/saveload.h"
#include "snes/snes.h"

extern Snes *g_snes;

enum { ROW = 0x0F03, SCROLL = 0x0F1A, MEMBER = 0x0F26, PARTY = 0x1000, ENEMIES = 0x1400,
       WHO = 0x46, ILL = 0x6C, SILENT = 1, ORDER = 0x6E, NUMBER = 0x6F, SKILL_ID = 0x8C, MEMBERS = 9,
       SPELLS = 0x5420, SPELL_SLOTS = 32, BAG = 0x5060, BAG_SLOTS = 48, LINES = 4, FIRST = 0x30,
       DOWN_SPELLS = 0x236BD, DOWN_BAG = 0x23E20 /* in the ROM: ADC #$04, or #$02 */ };
enum { ATTACK = 0, SKILL = 2, SPELL = 4, ITEM = 6 };   /* rows of the command window */

typedef struct Memory { uint8 magic[4], who[MEMBERS][3], opening; } Memory;   /* row, spell, item */
static const uint8 kMagic[4] = { '2', 'C', 'M', '1' };
static Memory s_mem;

static int On(void) { return g_bof2_opt[OPT_CURSOR]; }
static void Low(CpuState *cpu, int v) { cpu->A = (uint16)((cpu->A & 0xFF00) | (v & 0xFF)); }

/* The block of the member who chooses now, and the member's memory; NULL when it is nobody's. */
static const uint8 *Now(const uint8 *ram, uint8 **memory)
{
    const unsigned at = ram[MEMBER] | ram[MEMBER + 1] << 8;
    if (at < PARTY || at >= ENEMIES || ram[at + WHO] >= MEMBERS) return NULL;
    *memory = s_mem.who[ram[at + WHO]];
    return ram + at;
}

/* Where the remembered spell or item is in its list, or -1. */
static int Place(const uint8 *ram, int item)
{
    uint8 *m;
    const uint8 *b = Now(ram, &m);
    if (!b) return -1;
    if (item) {
        for (int i = 0; m[2] && i < BAG_SLOTS; i++) if (ram[BAG + 2 * i] == m[2] && ram[BAG + 2 * i + 1] & 15) return i;
    } else {
        const uint8 *list = ram + SPELLS + SPELL_SLOTS * b[WHO];
        for (int i = 0; m[1] && i < SPELL_SLOTS; i++) if ((list[i] & 0x7F) == m[1]) return i;
    }
    return -1;
}

static int Columns(int item) { return g_snes->cart->rom[item ? DOWN_BAG : DOWN_SPELLS] == 2 ? 1 : 2; }

static void Scroll(uint8 *ram, int item)
{
    const int at = Place(ram, item), columns = Columns(item);
    if (at >= LINES * columns) ram[SCROLL] = (uint8)(at - at % columns - (LINES - 1) * columns);   /* on the last line */
}

static void Entry(CpuState *cpu, int item)
{
    const int at = Place(cpu->ram, item) - cpu->ram[SCROLL];
    if (at >= 0 && at < LINES * Columns(item)) Low(cpu, FIRST + 2 * at);
}

/* $C2:01F8, the command window has just been drawn: A is the row the cursor goes to. */
uint32 Bof2CursorCommand(CpuState *cpu, uint32 pc24)
{
    uint8 *m;
    const uint8 *b = Now(cpu->ram, &m);
    (void)pc24;
    if (!b || (m[0] == SPELL && b[ILL] & SILENT) || (m[0] == SKILL && !b[SKILL_ID])) return 0;
    cpu->ram[ROW] = m[0];
    Low(cpu, m[0]);
    return 0;
}

/* $C2:3628 before the spells are drawn, $C2:362D before the cursor is. */
uint32 Bof2CursorSpells(CpuState *cpu, uint32 pc24) { (void)pc24; Scroll(cpu->ram, 0); return 0; }
uint32 Bof2CursorSpell(CpuState *cpu, uint32 pc24) { (void)pc24; Entry(cpu, 0); return 0; }

/* The same for the bag, $C2:3C80 and $C2:3CA5. The second is also where the cursor comes back from the member's own gear
 * or from "Use, Equip": there it goes to the first entry, as always. */
uint32 Bof2CursorBag(CpuState *cpu, uint32 pc24) { (void)pc24; Scroll(cpu->ram, 1); s_mem.opening = 1; return 0; }
uint32 Bof2CursorItem(CpuState *cpu, uint32 pc24)
{
    (void)pc24;
    if (s_mem.opening) Entry(cpu, 1);
    s_mem.opening = 0;
    return 0;
}

/* $C2:3215: the order is given. */
uint32 Bof2CursorChosen(CpuState *cpu, uint32 pc24)
{
    uint8 *m;
    const uint8 *b = Now(cpu->ram, &m);
    (void)pc24;
    if (!b) return 0;
    switch (b[ORDER]) {
    case 0x02: m[0] = ATTACK; break;
    case 0x10: m[0] = SKILL; break;
    case 0x04: m[0] = SPELL; m[1] = b[NUMBER]; break;
    case 0x06: m[0] = ITEM; m[2] = b[NUMBER]; break;
    }
    return 0;
}

void Bof2CursorForget(void) { memset(&s_mem, 0, sizeof s_mem); }

void Bof2CursorApply(void)
{
    static const uint32 kHooks[] = { 0xC201F8, 0xC23628, 0xC2362D, 0xC23C80, 0xC23CA5, 0xC23215 };
    for (size_t i = 0; i < sizeof kHooks / sizeof kHooks[0]; i++) Bof2Arm(kHooks[i], On());
    if (!On()) Bof2CursorForget();
}

/* ---- save states ---- */

void Bof2CursorStateSave(struct SaveLoadInfo *sli)
{
    if (!On()) return;
    memcpy(s_mem.magic, kMagic, sizeof kMagic);
    sli->func(sli, &s_mem, sizeof s_mem);
}

void Bof2CursorStateLoad(struct SaveLoadInfo *sli)
{
    const size_t left = RtlStateBytesRemaining(sli);
    Memory in = { { 0 } };
    Bof2CursorForget();
    if (left == SIZE_MAX || left < sizeof in) return;   /* made without cursor memory */
    if (sli->peek && (!sli->peek(sli, 0, in.magic, sizeof in.magic) || memcmp(in.magic, kMagic, sizeof kMagic))) return;
    sli->func(sli, &in, sizeof in);
    if (memcmp(in.magic, kMagic, sizeof kMagic)) { RtlStateStreamFail(sli); return; }
    for (int i = 0; i < MEMBERS; i++) if (in.who[i][0] > ITEM || in.who[i][0] & 1) in.who[i][0] = ATTACK;
    if (On()) s_mem = in;
}

size_t Bof2CursorStateSize(const void *data, size_t size)
{
    return data && size >= sizeof s_mem && !memcmp((const uint8 *)data + size - sizeof s_mem, kMagic, sizeof kMagic) ? sizeof s_mem : 0;
}
