/* Experience and zenny from battles: 1x to 8x, 16x, and for experience also 32x, 64x and the most there is.
 *
 * Every enemy that falls adds its EXP to $0F34 (24-bit, at most 99999) and its zenny to $0F32 (16-bit, at most
 * 65535). When the battle is won, $C2:0DF0 starts the results; the hook at $C2:0DFF, which runs once, multiplies
 * both totals. The game then does the rest: each living member gets the total (more when far below the enemies'
 * level), levels go up one by one with their messages, 9,999,999 stays the most a member and the purse can hold,
 * and the numbers shown are the numbers given.
 *
 * The screen has six digits for the party's EXP together. 160000 x 4 members x the 1.56 bonus is 998400, so that is
 * the ceiling here. MAX gives it for every battle: level 29 or so after the first one, 99 after about fifty. */
#include "bof2_options.h"
#include "bof2_lang.h"
#include "mod_operand.h"

#define HOOK 0xC20DFFu
enum { ZENNY = 0x0F32, EXP = 0x0F34, EXP_TOP = 160000 };

enum { MAX = 11 };   /* the last choice of experience */
static uint32 Times(int opt) { const uint32 v = g_bof2_opt[opt]; return v < 8 ? v + 1 : 16u << (v - 8); }   /* 1x to 8x, then 16x, 32x, 64x */

uint32 Bof2RewardsTotal(CpuState *cpu, uint32 pc24)
{
    uint8 *ram = cpu->ram;
    uint32 zenny = (ram[ZENNY] | (uint32)ram[ZENNY + 1] << 8) * Times(OPT_ZENNY);
    uint32 exp = (ram[EXP] | (uint32)ram[EXP + 1] << 8 | (uint32)ram[EXP + 2] << 16) * Times(OPT_EXP);
    (void)pc24;
    if (zenny > 0xFFFF) zenny = 0xFFFF;
    if (exp > EXP_TOP || g_bof2_opt[OPT_EXP] == MAX) exp = EXP_TOP;
    for (int i = 0; i < 2; i++) ram[ZENNY + i] = (uint8)(zenny >> 8 * i);
    for (int i = 0; i < 3; i++) ram[EXP + i] = (uint8)(exp >> 8 * i);
    Bof2ShareStart(ram);
    return 0;
}

void Bof2RewardsApply(void) { Bof2Arm(HOOK, g_bof2_opt[OPT_EXP] || g_bof2_opt[OPT_ZENNY] || g_bof2_opt[OPT_SHARE]); }

/* Skip inside the queen of Tunlan. $7E:5621 on holds how many fights are left in each of her fourteen rooms, with bit 7
 * set. The scene there adds them up all the time ($C4:9348, without bit 7) and ends when nothing is left. With AND #0 in
 * place of AND #$7F it finds nothing at once, and goes on as it does after the last fight. */
void Bof2QueenApply(void)
{
    enum { LEFT = 0xC4934C, NONE = 0 };
    if (g_bof2_opt[OPT_SKIP_QUEEN] && Bof2LangSameBytes(LEFT)) snes_mod_operand_set(LEFT, NONE);
    else snes_mod_operand_clear(LEFT);
}
