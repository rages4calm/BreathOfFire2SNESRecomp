/* Two cheats: the party cannot be hurt, and items are not used up.
 *
 * God mode. A blow waits in the target's block at +$72 and comes off its HP in two places, once for the gauge
 * ($C2:1334) and once for good ($C2:13BB), both SBC $72 with the target in D. For a member the same amount is added
 * first, so the number is shown and the HP stays. A negative blow is healing and is left alone. Instant death is a
 * blow of all the HP there is ($C2:58CA), so it does nothing either. HP and AP of everyone who is up are filled in every
 * frame, in the menu and on the field too; that covers poison, harmful ground and the cost of spells.
 * The story needs some fights to be lost: Barubary's as a child (story battle 2; the one before it is scripted too), and
 * those against an enemy with 65535 HP, who cannot be beaten (Ray, Tiga, Deathevn until Anfini). There everything is as
 * in the original.
 *
 * Endless items. Using one in the menu takes one off its place at $C3:7BE9, Smoke does it itself at $C0:6FFC, and in
 * battle one is taken when it is chosen ($C2:41B3) and given back at $C2:0B20 when it is of the kind that lasts; now
 * every kind takes that way. What is sold, dropped or given to somebody is gone as always. */
#include "bof2_lang.h"
#include "bof2_options.h"

#include "common_cpu_infra.h"
#include "common_rtl.h"

enum { MODE = 0x0C80, FIELD = 2, MENU = 6, BATTLE = 8, SCRIPT = 0x0CA7, BEAK = 1, BARUBARY = 2,
       PARTY = 0x1000, MEMBER = 0xA0, ENEMIES = 0x1400, ENEMY = 0x80, RECORDS = 0x51E0, RECORD = 0x40, MEMBERS = 9,
       /* in a fighter's block; a member's record has the same 0x40 lower */
       DOWN = 0x45, WHO = 0x46, HP = 0x48, MOST_HP = 0x4A, AP = 0x4C, MOST_AP = 0x4E, BLOW = 0x72,
       NEVER = 0xFFFF, TOP = 999 };

static unsigned Get(const uint8 *p) { return p[0] | p[1] << 8; }

static int MustLose(const uint8 *ram)
{
    if (ram[SCRIPT] == BEAK || ram[SCRIPT] == BARUBARY) return 1;
    for (int i = 0; i < 5; i++) {
        const uint8 *e = ram + ENEMIES + ENEMY * i;
        if (e[0] && Get(e + MOST_HP) == NEVER) return 1;
    }
    return 0;
}

static int Safe(const uint8 *ram) { return g_bof2_opt[OPT_GOD] && !(ram[MODE] == BATTLE && MustLose(ram)); }

uint32 Bof2GodBlow(CpuState *cpu, uint32 pc24)       /* before SBC $72, D is the target */
{
    (void)pc24;
    if (cpu->D >= PARTY && cpu->D < ENEMIES && Safe(cpu->ram)) {
        const unsigned blow = Get(cpu->ram + cpu->D + BLOW);
        if (blow < 0x8000) cpu->A = (uint16)(cpu->A + blow);
    }
    return 0;
}

static void Fill(uint8 *block)
{
    const unsigned hp = Get(block + MOST_HP), ap = Get(block + MOST_AP);
    if (block[DOWN] & 0x80 || !hp || hp > TOP || ap > TOP) return;
    for (int i = 0; i < 2; i++) { block[HP + i] = block[MOST_HP + i]; block[AP + i] = block[MOST_AP + i]; }
}

void Bof2CheatsAfterFrame(void)
{
    const int mode = g_ram[MODE];
    if (!g_bof2_opt[OPT_GOD] || RtlSpeculativeFrame() || (mode != FIELD && mode != MENU && mode != BATTLE) || !Safe(g_ram)) return;
    for (int i = 0; i < 4; i++) {
        uint8 *b = g_ram + PARTY + MEMBER * i;
        /* on the field a block can be somebody else's for a scene: it has to agree with its member's record */
        int same = mode == BATTLE;
        for (int k = 0; k < MEMBERS && !same; k++) {
            const uint8 *r = g_ram + RECORDS + RECORD * k - 0x40;
            same = r[WHO] == b[WHO] && Get(r + MOST_HP) == Get(b + MOST_HP);
        }
        if (b[0] && same) Fill(b);
    }
    if (mode != BATTLE) for (int i = 0; i < MEMBERS; i++) Fill(g_ram + RECORDS + RECORD * i - 0x40);
}

uint32 Bof2ItemKept(CpuState *cpu, uint32 pc24)      /* before DEC A, 8 bits */
{
    (void)pc24;
    cpu->A = (uint16)((cpu->A & 0xFF00) | ((cpu->A + 1) & 0xFF));
    return 0;
}
uint32 Bof2ItemBack(CpuState *cpu, uint32 pc24) { (void)cpu; return (pc24 & 0xFF0000u) | 0x0B20; }

void Bof2CheatsApply(void)
{
    Bof2Arm(0xC21334, g_bof2_opt[OPT_GOD]);
    Bof2Arm(0xC213BB, g_bof2_opt[OPT_GOD]);
    Bof2Arm(0xC37BE9, g_bof2_opt[OPT_ITEMS]);
    Bof2Arm(0xC06FFC, g_bof2_opt[OPT_ITEMS]);
    Bof2Arm(0xC20B07, g_bof2_opt[OPT_ITEMS]);
}
