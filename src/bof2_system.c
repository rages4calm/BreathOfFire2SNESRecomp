/* Toolkit features this port offers, and their rows in the in-game settings (Esc).
 *
 * The launcher has the same rows (launcher/NativeConfig.cs). Both write the engine's own config.ini keys:
 * [Rewind] Enabled and Depth, [General] Autosave, TurboSpeed and RetroAchievements. The engine reads [Rewind] only for
 * a title that sets SnesDesktopHostGame.rewind_settings (src/main.c does).
 *
 * The battery save. The engine writes saves/save.srm when the game closes, so a crash, a power cut or a killed process
 * lost every save since the start. Here the save RAM is compared after each frame, and once the game has changed it and
 * left it alone for half a second, it is written through the engine's own writer (temporary file, then swap; the one
 * before is kept as .bak). Guest memory is only read. A save state brings its own save RAM: loading one is not a save,
 * so it is not written until the game itself saves again or closes, as before.
 */
#include "bof2_system.h"
#include "bof2_ap.h"
#include "bof2_jukebox.h"
#include "bof2_lang.h"
#include "bof2_options.h"
#include "bof2_rando.h"
#include "bof2_toast.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "achievements/snes_ra.h"
#include "common_rtl.h"
#include "host_main.h"
#include "snes_osd.h"
#include "snes_rewind.h"
#include "snes/snes.h"
#include "snes_settings_menu.h"

#ifndef SNES_GAME_VERSION
#define SNES_GAME_VERSION "dev"
#endif

extern Snes *g_snes;

static char s_rom_path[1024];

const char *Bof2RomPath(void) { return s_rom_path; }

int Bof2SystemPrepareRom(uint8_t **rom, size_t *size, const char *path)
{
    Bof2JukeboxOnRomLoaded(*rom, *size);   /* played as read; the jukebox keeps a copy */
    snprintf(s_rom_path, sizeof s_rom_path, "%s", path ? path : "");
    return 1;
}

/* ---- the opening of a new game ----------------------------------------------------------------------------------- */

/* A new game opens on an eye that takes 31 seconds to come out of the black, and its text then stands still with no sign
 * that it waits for a button. That is the original's own scene, but it is easily taken for a freeze. One message for
 * each, once, and only right after the title: the dark part on its way, the text when nobody has pressed for a while. */
static void opening_hints(void)
{
    enum { kTitle = 0x26C, kEye = 0x260, kText = 4, kDarkFrames = 240, kWaitFrames = 600 };
    static int map = -1, from, on_map, idle, told;
    const int now = g_ram[0x0C99] | g_ram[0x0C9A] << 8;
    if (now != map) { from = map; map = now; on_map = idle = 0; }
    if (map != kEye || from != kTitle || told == 3) return;
    on_map++;
    if (g_ram[0x0C80] != kText) {
        if (on_map < kDarkFrames || told & 1) return;
        told |= 1;
        Bof2Toast("The story begins in the dark. The first words come after half a minute");
        Bof2ToastHold(8000);
        return;
    }
    told |= 1;
    idle = g_snes->input1_currentState || g_snes->input2_currentState ? 0 : idle + 1;
    if (idle < kWaitFrames) return;
    told |= 2;
    Bof2Toast("Press a button to read on");
    Bof2ToastHold(10000);
}

/* ---- battery save ------------------------------------------------------------------------------------------------ */

enum { kSettleFrames = 30, kSramMax = 0x2000 };
static uint8_t s_seen[kSramMax];   /* the save RAM one frame ago */
static uint8_t s_saved[kSramMax];  /* as last written, read or loaded */
static size_t s_sram;              /* 0: not started */
static int s_still;                /* frames since the last change */

static void sram_baseline(void)
{
    s_sram = g_sram && g_sram_size > 0 && g_sram_size <= kSramMax ? (size_t)g_sram_size : 0;
    memcpy(s_seen, g_sram, s_sram);
    memcpy(s_saved, g_sram, s_sram);
    s_still = 0;
}

void Bof2SystemAfterFrame(void)
{
    if (!RtlSpeculativeFrame()) opening_hints();
    if (!s_sram || RtlSpeculativeFrame()) return;   /* run-ahead frames are taken back */
    if (memcmp(s_seen, g_sram, s_sram) != 0) {
        memcpy(s_seen, g_sram, s_sram);
        s_still = 0;
        return;
    }
    if (++s_still != kSettleFrames || memcmp(s_saved, g_sram, s_sram) == 0) return;
    memcpy(s_saved, g_sram, s_sram);
    if (!RtlTryWriteSram()) snes_osd_push("The save could not be written to disk", 6000);
}

void Bof2SystemOnStateLoaded(int source) { (void)source; sram_baseline(); }

/* The game keeps nothing but its saves there ($C0:3838 reads, $C0:3A08 writes), each with the tag the game checks. */
bool Bof2SystemHasSave(const uint8_t *sram, size_t size)
{
    for (size_t i = 0; i + 8 <= size; i++)
        if (!memcmp(sram + i, "SAN!BOF2", 8) || !memcmp(sram + i, "D4S!BOF2", 8) /* translations with their own code */) return true;
    return false;
}

static int file_has_save(const char *folder)
{
    static uint8_t data[kSramMax];
    char path[600];
    snprintf(path, sizeof path, "%s/save.srm", folder);
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    const size_t n = fread(data, 1, sizeof data, f);
    fclose(f);
    return Bof2SystemHasSave(data, n);
}

/* A folder with one folder for each seed or room. */
static int any_has_save(const char *folder)
{
    DIR *d = opendir(folder);
    int found = 0;
    for (struct dirent *e; d && !found && (e = readdir(d)) != NULL;) {
        char path[500];
        if (e->d_name[0] == '.' || snprintf(path, sizeof path, "%s/%s", folder, e->d_name) >= (int)sizeof path) continue;
        found = file_has_save(path);
    }
    if (d) closedir(d);
    return found;
}

void Bof2SystemSaveNotice(void)
{
    const char *const here = RtlSaveBaseRoot(), *code = Bof2LangCode(), *name, *where = NULL;
    const int special = Bof2ApOn() || Bof2RandoOn();
    char own[80], path[100];
    if (Bof2LangFailed() || file_has_save(here)) return;
    snprintf(own, sizeof own, strcmp(code, "en") ? "saves/%s" : "saves", code);
    if (special && file_has_save(own)) where = "the normal game";
    snprintf(path, sizeof path, "%s/rando", own);
    if (!where && any_has_save(path)) where = special && !Bof2ApOn() ? "another randomizer game" : "the randomizer";
    snprintf(path, sizeof path, "%s/ap", own);
    if (!where && any_has_save(path)) where = Bof2ApOn() ? "another Archipelago room" : "Archipelago";
    if (!where && strcmp(own, "saves") && file_has_save("saves")) where = "English";
    for (int i = 0; !where && (code = Bof2LangFolder(i, &name)) != NULL; i++) {
        snprintf(path, sizeof path, "saves/%s", code);
        if (strcmp(path, own) && file_has_save(path)) where = name;
    }
    if (!where) return;
    Bof2Toast("No save here. You have one in " TOAST_ITEM "%s", where);
    Bof2ToastHold(10000);
    fprintf(stderr, "[saves] %s has no save yet; there is one in %s\n", here, where);
}

/* ---- rows -------------------------------------------------------------------------------------------------------- */

static int config_int(const char *section, const char *key, int fallback)
{
    char text[32];
    return snesrecomp_desktop_config_get(section, key, text, sizeof text) && text[0] ? atoi(text) : fallback;
}

static void config_put(const char *section, const char *key, int value)
{
    char text[16];
    snprintf(text, sizeof text, "%d", value);
    if (snesrecomp_desktop_config_set(section, key, text) < 0) snes_osd_push("Setting could not be saved", 4000);
}

static const int kDepths[] = { 60, 120, 240 };   /* snapshots, one every 6 frames */
static const char *const kDepthNames[] = { "6 SECONDS", "12 SECONDS", "24 SECONDS" };

/* The ring is rebuilt, so what it held is gone. */
static void rewind_apply(void)
{
    snes_rewind_set_defaults(config_int("Rewind", "Enabled", 1), config_int("Rewind", "Depth", 60), config_int("Rewind", "Interval", 6));
    snes_rewind_shutdown();
    snes_rewind_configure();
}
static int rewind_get(void *ud) { (void)ud; return config_int("Rewind", "Enabled", 1) != 0; }
static void rewind_set(void *ud, int v) { (void)ud; config_put("Rewind", "Enabled", v != 0); rewind_apply(); }
static int depth_get(void *ud)
{
    (void)ud;
    const int depth = config_int("Rewind", "Depth", 60);
    return depth >= 240 ? 2 : depth >= 120 ? 1 : 0;
}
static void depth_set(void *ud, int v) { (void)ud; config_put("Rewind", "Depth", kDepths[v < 0 || v > 2 ? 0 : v]); rewind_apply(); }
static int rewind_off(void *ud) { return !rewind_get(ud); }

static int resume_get(void *ud) { (void)ud; return config_int("General", "Autosave", 0) != 0; }
static void resume_set(void *ud, int v) { (void)ud; config_put("General", "Autosave", v != 0); }

static const int kSpeeds[] = { 0, 2, 3, 4, 6, 8, 16 };
static const char *const kSpeedNames[] = { "NO LIMIT", "2X", "3X", "4X", "6X", "8X", "16X" };
enum { kSpeedCount = sizeof kSpeeds / sizeof kSpeeds[0] };
static int speed_get(void *ud)
{
    (void)ud;
    const int speed = snesrecomp_desktop_turbo_speed();
    int best = 0;
    for (int i = 1; i < kSpeedCount; i++) if (speed >= kSpeeds[i]) best = i;
    return best;
}
static void speed_set(void *ud, int v) { (void)ud; config_put("General", "TurboSpeed", kSpeeds[v < 0 || v >= kSpeedCount ? 0 : v]); }

static int whole_get(void *ud) { (void)ud; return config_int("Graphics", "IntegerScaling", 0) != 0; }
static void whole_set(void *ud, int v) { (void)ud; config_put("Graphics", "IntegerScaling", v != 0); }

static int ra_get(void *ud) { (void)ud; return config_int("General", "RetroAchievements", 1) != 0; }
static void ra_set(void *ud, int v)
{
    (void)ud;
    config_put("General", "RetroAchievements", v != 0);
    SnesRa_SetEnabled(v && SnesRa_HasToken());
    if (SnesRa_Enabled()) {
        SnesRa_Init("Breath of Fire II", SNES_GAME_VERSION);
        SnesRa_LoadGameFromFile(Bof2RomPath());
    }
}

static void row(SnesSettingItem item) { snes_settings_menu_add(&item); }

void Bof2SystemOnMachineReady(void)
{
    /* The product name in the User-Agent of every achievements request (letters only). */
    SnesRa_SetClientName("BreathOfFireIIRecomp");
    sram_baseline();

    row((SnesSettingItem){ .kind = kSnesSetting_Header, .label = "SAVES AND SPEED" });
    row((SnesSettingItem){ .kind = kSnesSetting_Toggle, .label = "REWIND", .get = rewind_get, .set = rewind_set,
        .help = "STEP BACK A FEW SECONDS WITH F8 OR SELECT+R3. OFF USES A LITTLE LESS MEMORY." });
    row((SnesSettingItem){ .kind = kSnesSetting_Choice, .label = "REWIND LENGTH", .indent = 1, .get = depth_get, .set = depth_set,
        .choices = kDepthNames, .count = 3, .dimmed = rewind_off,
        .help = "HOW FAR BACK YOU CAN GO. LONGER USES MORE MEMORY." });
    row((SnesSettingItem){ .kind = kSnesSetting_Toggle, .label = "RESUME ON START", .get = resume_get, .set = resume_set,
        .help = "QUITTING SAVES THE MOMENT IN SLOT 1, AND THE NEXT START GOES ON FROM IT. WHAT YOU KEEP IN SLOT 1 IS REPLACED." });
    row((SnesSettingItem){ .kind = kSnesSetting_Choice, .label = "FAST-FORWARD SPEED", .get = speed_get, .set = speed_set,
        .choices = kSpeedNames, .count = kSpeedCount,
        .help = "How fast the game runs while you hold the fast-forward key: Tab, or the one you chose under Controls." });

    row((SnesSettingItem){ .kind = kSnesSetting_Toggle, .label = "WHOLE-NUMBER SCALING", .get = whole_get, .set = whole_set,
        .page = Bof2OptionsPage(PAGE_PICTURE),
        .help = "Every pixel is the same size. Leaves a border on most screens." });

    row((SnesSettingItem){ .kind = kSnesSetting_Header, .label = "ACHIEVEMENTS SIGN-IN" });
    row((SnesSettingItem){ .kind = kSnesSetting_Toggle, .label = "USE RETROACHIEVEMENTS", .get = ra_get, .set = ra_set,
        .help = "CASUAL MODE ONLY. WITHOUT A SIGN-IN THE GAME NEVER CONTACTS THE SITE." });
    Bof2SignInOnMachineReady();
}
