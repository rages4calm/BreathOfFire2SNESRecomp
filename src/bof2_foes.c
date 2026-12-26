/* How tough enemies are: their HP and the damage they do, from half to three times.
 *
 * HP. $C0:E186 writes the HP read from the enemy's record into its block, as what it has and as its most. Enemies
 * with 65535 HP cannot be beaten and keep that. 32767 is the most: with more, the game takes what is left after a blow
 * for a negative number.
 * Two bosses go by fixed numbers. Barubary's fight as an adult begins with 3750 HP ($C2:78C4), and he hits harder and
 * acts otherwise under 2500 and 1250 ($C2:78E9, $C2:5108, $C2:528D); Deathevn changes under 5000 ($C2:6842). Those looks see the
 * HP as if it had never been changed. What the option was at the start of the fight is told by the block itself, against
 * the record, so a change in the middle of a fight or a save state cannot upset it.
 *
 * Damage. An attack ends in STA $72,X at $C2:4BF5, a spell at $C2:4CE6, with the attacker in $26 and the target in X.
 * Only what an enemy does to a member counts. Healing (a negative blow), poison and attacks that take a share of the HP
 * are left alone. */
#include "bof2_options.h"

#include "common_cpu_infra.h"
#include "common_rtl.h"
#if BOF2_TEST_TOOLS
#include <stdio.h>
char g_bof2_foe_seen[32];   /* the last look at a boss's HP: what it is, the most, what it counts as */
#endif

enum { ENEMIES = 0x1400, KINDS = 200, KIND = 0x0E, HP = 0x48, MOST_HP = 0x4A, ATTACKER = 0x26, NEVER = 0xFFFF,
       MOST = 0x7FFF, DAMAGE_TOP = 999, NORMAL = 2 };
static const uint16 kPercent[] = { 50, 75, 100, 125, 150, 200, 300 };

static unsigned Get(const uint8 *p) { return p[0] | p[1] << 8; }
static unsigned Scaled(unsigned v, int option, unsigned top)
{
    const unsigned n = (v * kPercent[g_bof2_opt[option]] + 50) / 100;
    return !v ? 0 : n < 1 ? 1 : n > top ? (v > top ? v : top) : n;
}

uint32 Bof2FoeHp(CpuState *cpu, uint32 pc24)         /* before STA $48 ; STA $4A */
{
    (void)pc24;
    if (cpu->A != NEVER) cpu->A = (uint16)Scaled(cpu->A, OPT_FOE_HP, MOST);
    return 0;
}

uint32 Bof2FoeStart(CpuState *cpu, uint32 pc24)      /* before STX $48: the HP a scripted fight begins with */
{
    (void)pc24;
    cpu->X = (uint16)Scaled(cpu->X, OPT_FOE_HP, MOST);
    return 0;
}

uint32 Bof2FoeMark(CpuState *cpu, uint32 pc24)       /* before CMP #number: A is the HP of the enemy in the first block */
{
    const uint8 *e = cpu->ram + ((pc24 & 0xFFFF) == 0x78E9 ? cpu->D : ENEMIES);
    const unsigned most = Get(e + MOST_HP), kind = e[KIND];
    const uint32 record = 0x9008 + 32 * kind;
    if (kind >= KINDS || !most || most == NEVER || cpu->A == NEVER) return 0;
    const unsigned real = cpu_read8(cpu, 0xC5, (uint16)record) | cpu_read8(cpu, 0xC5, (uint16)(record + 1)) << 8;
    if (real && real != NEVER && real != most) {
        const unsigned hp = (unsigned)((uint64_t)cpu->A * real / most);
        cpu->A = (uint16)(hp > MOST ? MOST : hp);
    }
#if BOF2_TEST_TOOLS
    snprintf(g_bof2_foe_seen, sizeof g_bof2_foe_seen, "%u %u %u", Get(e + HP), most, cpu->A);
#endif
    return 0;
}

uint32 Bof2FoeBlow(CpuState *cpu, uint32 pc24)       /* before STA $0072,X */
{
    (void)pc24;
    if (Get(cpu->ram + (uint16)(cpu->D + ATTACKER)) >= ENEMIES && cpu->X < ENEMIES && cpu->A < 0x8000)
        cpu->A = (uint16)Scaled(cpu->A, OPT_FOE_DAMAGE, DAMAGE_TOP);
    return 0;
}

void Bof2FoesApply(void)
{
    static const uint32 kMarks[] = { 0xC278E9, 0xC25108, 0xC2528D, 0xC26842 };
    Bof2Arm(0xC0E186, g_bof2_opt[OPT_FOE_HP] != NORMAL);
    Bof2Arm(0xC278C4, g_bof2_opt[OPT_FOE_HP] != NORMAL);
    /* always: a fight can go on after the option was set back, and they do nothing to an enemy of the usual size */
    for (int i = 0; i < 4; i++) Bof2Arm(kMarks[i], 1);
    Bof2Arm(0xC24BF5, g_bof2_opt[OPT_FOE_DAMAGE] != NORMAL);
    Bof2Arm(0xC24CE6, g_bof2_opt[OPT_FOE_DAMAGE] != NORMAL);
}
