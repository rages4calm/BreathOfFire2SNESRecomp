/* Controls: every key and controller button, changed inside the game.
 *
 * The Companion has the same rows, but a player who starts the game without it (--no-launcher) never
 * sees them, and the two keep separate settings. The Esc menu's CONTROLS row opens this page. A change counts at once and
 * is saved at once, in the places the engine and the Companion use:
 *
 *   keybinds.ini [player1]                 the Super Nintendo buttons on the keyboard (the engine's own rebind calls)
 *   config.ini [KeyMap]                    the hotkeys
 *   config.ini [GamepadMap]                the Super Nintendo buttons and the shortcuts on a controller
 *   config.ini [Controller] Action1/2..    the port's own two buttons: Field Guide and Change party
 *
 * The engine refuses single writes to [KeyMap] and [GamepadMap], so the line is written here, and the engine then reads
 * the section again.
 *
 * What cannot go wrong: a game button always keeps a key and a button (two that want the same one change places, and a
 * shortcut never takes one from the game); the key for the settings can be moved but not lost; Esc and eight seconds
 * without a press both leave a row as it was.
 *
 * Confirm button "A (Xbox)" lies on top of [GamepadMap] (src/bof2_confirm.c). The page shows what really happens, so with
 * it on, the A and B rows read and write each other's entry.
 *
 * Presses are taken from SDL's own events (an event watch), because the host hands a panel only the Super Nintendo word. */
#include "bof2_controls.h"
#include "bof2_fieldguide.h"
#include "bof2_options.h"
#include "bof2_toast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#include "desktop/config.h"
#include "desktop/sdl_compat.h"
#include "host_main.h"
#include "host_paths.h"
#include "keybinds.h"
#include "snes_overlay_draw.h"
#include "snes_overlay_panel.h"
#include "snes_settings_menu.h"

enum { kW = 512, kH = 448, kTop = 72, kRowH = 24, kShown = 12, kWaitMs = 8000 };
enum { ROW_A, ROW_B, ROW_SELECT = 7, ROW_GAME = 12 /* the first that is not a game button */, ROW_TURBO = 12, ROW_REWIND, ROW_SETTINGS,
       ROW_STATES, ROW_SAVE, ROW_LOAD, ROW_PARTY, ROW_GUIDE, ROW_RESET, ROW_CLOSE, ROW_COUNT };
enum { COL_KEY, COL_PAD };

/* The first twelve are in the order of keybinds.ini; `slot` is their place in [GamepadMap] Controls. */
static const struct { const char *label, *name, *key; int slot; } kRows[ROW_COUNT] = {
    { "A (confirm)", "A", "", 6 }, { "B (cancel)", "B", "", 7 }, { "X (menu)", "X", "", 8 }, { "Y", "Y", "", 9 }, { "L", "L", "", 10 }, { "R", "R", "", 11 },
    { "Start", "Start", "", 5 }, { "Select", "Select", "", 4 }, { "Up", "Up", "", 0 }, { "Down", "Down", "", 1 }, { "Left", "Left", "", 2 }, { "Right", "Right", "", 3 },
    { "Fast-forward", "Fast-forward", "Turbo", 0 }, { "Rewind", "Rewind", "Rewind", 0 }, { "These settings", "The settings", "SettingsMenu", 0 },
    { "Save-state list", "Save-state list", "SaveStateMenu", 0 }, { "Save state 1", "Save state 1", "Save", 0 }, { "Load state 1", "Load state 1", "Load", 0 },
    { "Change party", "Change party", "", 0 }, { "Field Guide", "Field Guide", "", 0 },
    { "Everything back to default", "", "", 0 }, { "Close", "", "", 0 },
};

/* Every hotkey a key can be taken from: its commands in the engine, its name in [KeyMap], and what it has without a line. */
static const struct { int cmd, count; const char *key, *normal, *label; } kHot[] = {
    { kKeys_Turbo, 1, "Turbo", "Tab", "Fast-forward" }, { kKeys_Rewind, 1, "Rewind", "F8", "Rewind" },
    { kKeys_SettingsMenu, 1, "SettingsMenu", "Escape", "The settings" }, { kKeys_SaveStateMenu, 1, "SaveStateMenu", "F7", "Save-state list" },
    { kKeys_Save, 4, "Save", "Shift+F1, Shift+F2, Shift+F3, Shift+F4", "Save state" }, { kKeys_Load, 4, "Load", "F1, F2, F3, F4", "Load state" },
    { kKeys_Fullscreen, 1, "Fullscreen", "Alt+Return", "Fullscreen" }, { kKeys_Reset, 1, "Reset", "Ctrl+r", "Reset" },
    { kKeys_Pause, 1, "Pause", "Shift+p", "Pause" }, { kKeys_PauseDimmed, 1, "PauseDimmed", "p", "Pause" },
    { kKeys_WindowBigger, 1, "WindowBigger", "", "Bigger window" }, { kKeys_WindowSmaller, 1, "WindowSmaller", "", "Smaller window" },
    { kKeys_DisplayPerf, 1, "DisplayPerf", "f", "Frame rate" }, { kKeys_ToggleRenderer, 1, "ToggleRenderer", "r", "Renderer" },
    { kKeys_ToggleWidescreen, 1, "ToggleWidescreen", "Alt+w", "Widescreen" }, { kKeys_VolumeUp, 1, "VolumeUp", "Keypad +", "Volume up" },
    { kKeys_VolumeDown, 1, "VolumeDown", "Keypad -", "Volume down" }, { kKeys_Screenshot, 1, "Screenshot", "PrintScreen", "Screenshot" },
    { kKeys_ReportProblem, 1, "ReportProblem", "F9", "Report a problem" },
};
enum { kHotCount = sizeof kHot / sizeof kHot[0], kSlots = 12, kPadButtons = kGamepadBtn_Count };

static const char kDefaultControls[] = "DpadUp, DpadDown, DpadLeft, DpadRight, Back, Start, B, A, Y, X, Lb, Rb";
/* As [GamepadMap] spells them, in the order of kGamepadBtn_ (and of SDL's buttons up to the D-pad). */
static const char *const kPadNames[kPadButtons] = { "A", "B", "X", "Y", "Back", "Guide", "Start", "L3", "R3", "Lb", "Rb",
                                                    "DpadUp", "DpadDown", "DpadLeft", "DpadRight", "L2", "R2" };

typedef struct Pad { int mod, btn; } Pad;            /* -1 is none; mod is the one held first */
static const Pad kNone = { -1, -1 };

static uint32_t s_px[kW * kH];
static int s_id = -1, s_open, s_close, s_watching;
static int s_row, s_col, s_first, s_asked_reset;     /* s_first: the row at the top of the list */
static uint32_t s_prev, s_repeat_at, s_now, s_until;
static char s_note[160];
/* Taking a press: which device is listened to, and what came. */
static int s_taking, s_quiet;                        /* s_quiet: what was just pressed is not a press on the page */
static int s_got_key, s_got_mod, s_mod_key, s_cancel;
static SDL_Scancode s_got_scan;
static uint32_t s_held, s_stale;                     /* controller buttons down; those that were down before the question */
static int s_order[2];
static Pad s_got_pad;

/* ---- config.ini -------------------------------------------------------------------------------------------------- */

static int same_text(const char *a, const char *b, size_t n) { return strlen(b) == n && !_strnicmp(a, b, n); }

/* One line of config.ini, every other byte kept. NULL takes the line out. */
static int ini_set(const char *section, const char *key, const char *value)
{
    const char *path = snesrecomp_desktop_config_path();
    char temp[1200];
    long size = 0;
    char *text = NULL;
    FILE *f = fopen(path, "rb");
    if (f) {
        fseek(f, 0, SEEK_END);
        size = ftell(f);
        fseek(f, 0, SEEK_SET);
        text = size >= 0 ? (char *)malloc((size_t)size + 1) : NULL;
        if (!text || fread(text, 1, (size_t)size, f) != (size_t)size) { free(text); fclose(f); return 0; }
        fclose(f);
        text[size] = 0;
    }
    if (snprintf(temp, sizeof temp, "%s.new", path) >= (int)sizeof temp || !(f = fopen(temp, "wb"))) { free(text); return 0; }
    const char *const eol = text && strstr(text, "\r\n") ? "\r\n" : "\n";
    int in = 0, done = value == NULL, ended = 1;
    for (const char *p = text; p && *p;) {
        const char *next = strchr(p, '\n');
        const size_t len = next ? (size_t)(next - p) + 1 : strlen(p);
        const char *a = p;
        while (*a == ' ' || *a == '\t') a++;
        if (*a == '[') {
            const char *close = strchr(a, ']');
            if (in && !done) { fprintf(f, "%s = %s%s", key, value, eol); done = 1; }
            in = close && close < p + len && same_text(a + 1, section, (size_t)(close - a - 1));
        } else if (in) {
            const char *eq = memchr(a, '=', len - (size_t)(a - p));
            const char *b = eq;
            while (b && b > a && (b[-1] == ' ' || b[-1] == '\t')) b--;
            if (eq && same_text(a, key, (size_t)(b - a))) {
                if (!done) {
                    const char *hash = memchr(eq, '#', len - (size_t)(eq - p));
                    fprintf(f, "%s = %s", key, value);
                    if (hash) fprintf(f, " %.*s", (int)(p + len - hash), hash);
                    else fputs(eol, f);
                    done = 1;
                    ended = !hash || next != NULL;
                }
                p += len;
                continue;
            }
        }
        fwrite(p, 1, len, f);
        ended = next != NULL;
        p += len;
    }
    if (!done) {
        if (!ended) fputs(eol, f);
        if (!in) fprintf(f, "%s[%s]%s", eol, section, eol);
        fprintf(f, "%s = %s%s", key, value, eol);
    }
    const int wrote = !ferror(f);
    free(text);
    if (fclose(f) != 0 || !wrote) { remove(temp); return 0; }
#ifdef _WIN32
    if (!MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { remove(temp); return 0; }
#else
    if (rename(temp, path) != 0) { remove(temp); return 0; }
#endif
    return 1;
}

/* Entry `i` of a comma list, blanks cut. Returns whether the list has it. */
static int list_get(const char *list, int i, char *out, size_t cap)
{
    const char *p = list;
    for (; i > 0; i--) {
        p = strchr(p, ',');
        if (!p) { out[0] = 0; return 0; }
        p++;
    }
    size_t n = strcspn(p, ",");
    while (n && (*p == ' ' || *p == '\t')) { p++; n--; }
    while (n && (p[n - 1] == ' ' || p[n - 1] == '\t')) n--;
    snprintf(out, cap, "%.*s", (int)n, p);
    return 1;
}

/* The list with entry `i` changed; the list grows to hold it. */
static void list_set(const char *list, int i, const char *value, char *out, size_t cap)
{
    char one[96];
    size_t n = 0;
    out[0] = 0;
    for (int k = 0; k < 24; k++) {
        const int there = list_get(list, k, one, sizeof one);
        if (!there && k > i) break;
        n += (size_t)snprintf(out + n, n < cap ? cap - n : 0, "%s%s", k ? ", " : "", k == i ? value : one);
        if (n >= cap) { out[cap - 1] = 0; return; }
    }
}

static int failed(void)
{
    snprintf(s_note, sizeof s_note, "Could not be saved. Is the game's folder read-only?");
    return 0;
}

/* ---- keyboard ---------------------------------------------------------------------------------------------------- */

static const char *key_name(SDL_Keycode key) { const char *n = SDL_GetKeyName(key); return n ? n : ""; }

static SDL_Keycode key_of_scan(SDL_Scancode sc)
{
#if SNESRECOMP_SDL3
    return SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
#else
    return SDL_GetKeyFromScancode(sc);
#endif
}

/* The name on this keyboard of the key at a place on it. */
static void scan_label(SDL_Scancode sc, char *out, size_t cap)
{
    if ((int)sc > 512 && (int)sc <= 517) { snprintf(out, cap, "Mouse %d", (int)sc - 512); return; }
    const char *n = sc == SDL_SCANCODE_UNKNOWN ? "" : key_name(key_of_scan(sc));
    if (!n[0] && sc != SDL_SCANCODE_UNKNOWN) n = SDL_GetScancodeName(sc);
    snprintf(out, cap, "%s", n);
}

static int hot_of(const char *key) { for (int i = 0; i < kHotCount; i++) if (!strcmp(kHot[i].key, key)) return i; return -1; }

static void hot_line(int hot, char *out, size_t cap)
{
    if (!snesrecomp_desktop_config_get("KeyMap", kHot[hot].key, out, cap)) snprintf(out, cap, "%s", kHot[hot].normal);
}

static int hot_write(int hot, const char *value)
{
    char version[16];
    /* Without the version the engine takes F11 and F12 for keys of an older release and moves them. */
    if (!snesrecomp_desktop_config_get("KeyMap", "KeyMapVersion", version, sizeof version) || atoi(version) < 2)
        if (!ini_set("KeyMap", "KeyMapVersion", "2")) return failed();
    if (!ini_set("KeyMap", kHot[hot].key, value)) return failed();
    ConfigReloadKeyMap(snesrecomp_desktop_config_path());
    return 1;
}

/* "Shift+F1" into a key and its modifiers. */
static SDL_Keycode parse_combo(const char *s, int *mod)
{
    *mod = 0;
    for (;;) {
        if (!_strnicmp(s, "Shift+", 6)) *mod |= KMOD_SHIFT, s += 6;
        else if (!_strnicmp(s, "Ctrl+", 5)) *mod |= KMOD_CTRL, s += 5;
        else if (!_strnicmp(s, "Alt+", 4)) *mod |= KMOD_ALT, s += 4;
        else return *s ? SDL_GetKeyFromName(s) : SDLK_UNKNOWN;
    }
}

static void combo_text(SDL_Keycode key, int mod, char *out, size_t cap)
{
    snprintf(out, cap, "%s%s%s%s", mod & KMOD_CTRL ? "Ctrl+" : "", mod & KMOD_ALT ? "Alt+" : "", mod & KMOD_SHIFT ? "Shift+" : "", key_name(key));
}

static void key_text(int row, char *out, size_t cap)
{
    out[0] = 0;
    if (row < ROW_GAME) scan_label(keybinds_get_button(1, row), out, cap);
    else if (row == ROW_PARTY) scan_label((SDL_Scancode)g_config.input_action_key[1], out, cap);
    else if (row == ROW_GUIDE) snprintf(out, cap, "%s", g_bof2_opt[OPT_GUIDE_KEY] < 5 ? kBof2GuideKeys[g_bof2_opt[OPT_GUIDE_KEY]] : "");
    else if (row < ROW_RESET) {
        char line[512], one[96];
        int mod;
        const int hot = hot_of(kRows[row].key);
        hot_line(hot, line, sizeof line);
        list_get(line, 0, one, sizeof one);
        const SDL_Keycode key = parse_combo(one, &mod);
        /* Only what the engine really does with that key: a line can lose its key to another one. */
        if (key != SDLK_UNKNOWN && FindCmdForSdlKey(key, (SDL_Keymod)mod) == kHot[hot].cmd) combo_text(key, mod, out, cap);
    }
}

/* Takes a key from the hotkey that has it. 0 when that one must keep it, or the file cannot be written. `lost` gets its name. */
static int free_hotkey(SDL_Keycode key, int mod, int mine, char *lost, size_t cap)
{
    const int cmd = FindCmdForSdlKey(key, (SDL_Keymod)mod);
    if (!cmd || cmd == mine) return 1;
    for (int i = 0; i < kHotCount; i++) {
        if (cmd < kHot[i].cmd || cmd >= kHot[i].cmd + kHot[i].count) continue;
        if (cmd == kKeys_SettingsMenu) { snprintf(s_note, sizeof s_note, "That key opens these settings. Move that one first."); return 0; }
        char line[512], out[512];
        hot_line(i, line, sizeof line);
        list_set(line, cmd - kHot[i].cmd, "None", out, sizeof out);
        if (!hot_write(i, out)) return 0;
        if (kHot[i].count > 1) snprintf(lost, cap, "%s %d", kHot[i].label, cmd - kHot[i].cmd + 1);
        else snprintf(lost, cap, "%s", kHot[i].label);
        return 1;
    }
    snprintf(s_note, sizeof s_note, "The game needs that key. Pick another one.");
    return 0;
}

static int is_guide_key(SDL_Keycode key)
{
    const int k = g_bof2_opt[OPT_GUIDE_KEY];
    if (!g_bof2_opt[OPT_GUIDE] || k >= 5 || (int)key != kBof2GuideKeys[k][0] + 32) return 0;
    snprintf(s_note, sizeof s_note, "That key opens the Field Guide. Change it on the Field Guide page first.");
    return 1;
}

static void now_is(int row, const char *what, const char *lost)
{
    if (lost[0]) snprintf(s_note, sizeof s_note, "%s: %s. %s has none now.", kRows[row].name, what, lost);
    else snprintf(s_note, sizeof s_note, "%s: %s.", kRows[row].name, what);
}

static void bind_key(int row, SDL_Scancode sc, SDL_Keycode key, int mod)
{
    char lost[64] = "", label[96];
    const char *name = SDL_GetScancodeName(sc);
    const int plain = row < ROW_GAME || row == ROW_PARTY;
    if (sc == SDL_SCANCODE_UNKNOWN || !name || !name[0]) { snprintf(s_note, sizeof s_note, "That key cannot be used. Pick another one."); return; }
    if (plain) mod = 0;
    if (!mod && is_guide_key(key)) return;
    if (row < ROW_GAME) {
        const SDL_Scancode old = keybinds_get_button(1, row);
        int other = -1;
        for (int i = 0; i < ROW_GAME; i++) if (i != row && keybinds_get_button(1, i) == sc) other = i;
        scan_label(sc, label, sizeof label);
        if (other < 0) {
            if (!free_hotkey(key, 0, 0, lost, sizeof lost)) return;
            if (g_config.input_action_key[1] == (int)sc) {
                if (snesrecomp_desktop_config_set("Controller", "Action2Key", "0") < 1) { failed(); return; }
                snprintf(lost, sizeof lost, "%s", kRows[ROW_PARTY].name);
            }
        } else keybinds_set_button(1, other, old);
        keybinds_set_button(1, row, sc);
        keybinds_save();
        now_is(row, label, lost);
        if (other >= 0) snprintf(s_note, sizeof s_note, "%s and %s changed places.", kRows[row].name, kRows[other].name);
        return;
    }
    if (!mod) for (int i = 0; i < ROW_GAME; i++)
        if (keybinds_get_button(1, i) == sc) { snprintf(s_note, sizeof s_note, "The game uses that key for %s. Pick another one.", kRows[i].name); return; }
    if (row == ROW_PARTY) {
        char number[16];
        if (!free_hotkey(key, 0, 0, lost, sizeof lost)) return;
        snprintf(number, sizeof number, "%d", (int)sc);
        if (snesrecomp_desktop_config_set("Controller", "Action2Key", number) < 1) { failed(); return; }
        scan_label(sc, label, sizeof label);
        now_is(row, label, lost);
        return;
    }
    const int hot = hot_of(kRows[row].key);
    char line[512], out[512], was[512];
    int check;
    combo_text(key, mod, label, sizeof label);
    if (strpbrk(label, ",#") || parse_combo(label, &check) != key || (key & ~(SDL_Keycode)(SDLK_SCANCODE_MASK | 0x1FF))) {
        snprintf(s_note, sizeof s_note, "That key cannot be used here. Pick another one.");   /* the file could not hold it */
        return;
    }
    if (!free_hotkey(key, mod, kHot[hot].cmd, lost, sizeof lost)) return;
    if (!mod && g_config.input_action_key[1] == (int)sc) {
        if (snesrecomp_desktop_config_set("Controller", "Action2Key", "0") < 1) { failed(); return; }
        snprintf(lost, sizeof lost, "%s", kRows[ROW_PARTY].name);
    }
    hot_line(hot, line, sizeof line);
    snprintf(was, sizeof was, "%s", line);
    list_set(line, 0, label, out, sizeof out);
    if (kHot[hot].count == 1) snprintf(out, sizeof out, "%s", label);
    if (!hot_write(hot, out)) return;
    if (FindCmdForSdlKey(key, (SDL_Keymod)mod) != kHot[hot].cmd) {
        hot_write(hot, was);
        snprintf(s_note, sizeof s_note, "That key cannot be used here. Pick another one.");
        return;
    }
    now_is(row, label, lost);
}

/* ---- controller -------------------------------------------------------------------------------------------------- */

static int same_pad(Pad a, Pad b) { return a.btn >= 0 && a.btn == b.btn && a.mod == b.mod; }

static Pad parse_pad(const char *s)
{
    Pad p = kNone;
    for (;;) {
        int hit = -1;
        size_t n = strcspn(s, "+");
        const char *next = s[n] ? s + n + 1 : NULL;
        while (n && (*s == ' ' || *s == '\t')) { s++; n--; }
        while (n && (s[n - 1] == ' ' || s[n - 1] == '\t')) n--;
        for (int i = 0; i < kPadButtons; i++) if (same_text(s, kPadNames[i], n)) hit = i;
        if (same_text(s, "L1", n)) hit = kGamepadBtn_L1;
        if (same_text(s, "R1", n)) hit = kGamepadBtn_R1;
        if (hit < 0) return kNone;
        if (!next) { p.btn = hit; return p; }
        if (p.mod >= 0) return kNone;                /* three at once: by hand only */
        p.mod = hit;
        s = next;
    }
}

static void pad_word(Pad p, char *out, size_t cap)
{
    if (p.btn < 0) out[0] = 0;
    else snprintf(out, cap, "%s%s%s", p.mod >= 0 ? kPadNames[p.mod] : "", p.mod >= 0 ? "+" : "", kPadNames[p.btn]);
}

/* The engine's number for a button of the port's own: SDL's button plus one, 109 and 111 for the triggers. */
static int pad_code(int btn) { return btn < 0 ? 0 : btn == kGamepadBtn_L2 ? 109 : btn == kGamepadBtn_R2 ? 111 : btn + 1; }
static int pad_of_code(int code) { for (int i = 0; i < kPadButtons; i++) if (pad_code(i) == code) return i; return -1; }

static int slot_of(int row)
{
    const int slot = kRows[row].slot;
    return g_bof2_opt[OPT_CONFIRM] && (slot == 6 || slot == 7) ? 13 - slot : slot;
}

static void controls_line(char *out, size_t cap)
{
    if (!snesrecomp_desktop_config_get("GamepadMap", "Controls", out, cap) || !out[0]) snprintf(out, cap, "%s", kDefaultControls);
}

static Pad pad_get(int row)
{
    char line[512], one[64];
    if (row == ROW_PARTY || row == ROW_GUIDE) return (Pad){ -1, pad_of_code(g_config.input_action_pad[row == ROW_PARTY]) };
    if (row < ROW_GAME) { controls_line(line, sizeof line); list_get(line, slot_of(row), one, sizeof one); return parse_pad(one); }
    if (row >= ROW_RESET || !snesrecomp_desktop_config_get("GamepadMap", kRows[row].key, line, sizeof line)) return kNone;
    list_get(line, 0, one, sizeof one);
    return parse_pad(one);
}

static int pad_put(int row, Pad p)
{
    char line[512] = "", out[512], word[32];
    int ok;
    pad_word(p, word, sizeof word);
    if (row == ROW_PARTY || row == ROW_GUIDE) {
        char number[16];
        snprintf(number, sizeof number, "%d", pad_code(p.btn));
        return snesrecomp_desktop_config_set("Controller", row == ROW_PARTY ? "Action2Pad" : "Action1Pad", number) == 1 ? 1 : failed();
    }
    if (row < ROW_GAME) {
        controls_line(line, sizeof line);
        list_set(line, slot_of(row), word, out, sizeof out);
        ok = ini_set("GamepadMap", "Controls", out);
    } else {
        char rest[64];
        snesrecomp_desktop_config_get("GamepadMap", kRows[row].key, line, sizeof line);
        const int more = (row == ROW_SAVE || row == ROW_LOAD) && list_get(line, 1, rest, sizeof rest);   /* the other slots', set by hand */
        list_set(more ? line : "", 0, word, out, sizeof out);
        ok = ini_set("GamepadMap", kRows[row].key, more || word[0] ? out : NULL);
    }
    Bof2ConfirmReload();
    return ok ? 1 : failed();
}

/* What the buttons are called on the controller in use. */
static const char *pad_label(int btn)
{
    static const char *const kXbox[kPadButtons] = { "A", "B", "X", "Y", "Select", "Guide", "Start", "L3", "R3", "LB", "RB",
                                                    "D-pad up", "D-pad down", "D-pad left", "D-pad right", "LT", "RT" };
#if SNESRECOMP_SDL3
    int n = 0;
    const char *own = NULL;
    SDL_JoystickID *all = SDL_GetGamepads(&n);
    SDL_Gamepad *pad = NULL;
    for (int i = 0; all && i < n && !pad; i++) pad = SDL_GetGamepadFromID(all[i]);   /* the ones the host opened */
    SDL_free(all);
    const SDL_GamepadType type = pad ? SDL_GetGamepadType(pad) : SDL_GAMEPAD_TYPE_UNKNOWN;
    const int sony = type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
    const int nintendo = type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO || type == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
    if (btn >= 0 && btn < 4 && pad) switch (SDL_GetGamepadButtonLabel(pad, (SDL_GamepadButton)btn)) {
    case SDL_GAMEPAD_BUTTON_LABEL_A: own = "A"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_B: own = "B"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_X: own = "X"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_Y: own = "Y"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_CROSS: own = "Cross"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_CIRCLE: own = "Circle"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_SQUARE: own = "Square"; break;
    case SDL_GAMEPAD_BUTTON_LABEL_TRIANGLE: own = "Triangle"; break;
    default: break;
    }
    if (own) return own;
    if (sony || nintendo) switch (btn) {
    case kGamepadBtn_L1: return sony ? "L1" : "L";
    case kGamepadBtn_R1: return sony ? "R1" : "R";
    case kGamepadBtn_L2: return sony ? "L2" : "ZL";
    case kGamepadBtn_R2: return sony ? "R2" : "ZR";
    default: break;
    }
#endif
    return btn >= 0 && btn < kPadButtons ? kXbox[btn] : "";
}

static void pad_text(Pad p, char *out, size_t cap)
{
    if (p.btn < 0) out[0] = 0;
    else if (p.mod < 0) snprintf(out, cap, "%s", pad_label(p.btn));
    else { char a[24]; snprintf(a, sizeof a, "%s", pad_label(p.mod)); snprintf(out, cap, "%s+%s", a, pad_label(p.btn)); }
}

static void bind_pad(int row, Pad p)
{
    char label[64], lost[64] = "";
    pad_text(p, label, sizeof label);
    if (row < ROW_GAME || row == ROW_PARTY || row == ROW_GUIDE) p.mod = -1;
    if (row < ROW_GAME) {
        const Pad old = pad_get(row);
        for (int i = 0; i < ROW_GAME; i++)
            if (i != row && same_pad(pad_get(i), p)) {
                if (pad_put(i, old) && pad_put(row, p)) snprintf(s_note, sizeof s_note, "%s and %s changed places.", kRows[row].name, kRows[i].name);
                return;
            }
    } else {
        if (p.mod < 0) for (int i = 0; i < ROW_GAME; i++)
            if (same_pad(pad_get(i), p)) {
                snprintf(s_note, sizeof s_note, row >= ROW_PARTY ? "The game uses that for %s. Pick another one." : "The game uses that for %s. Pick another one, or hold two together.", kRows[i].name);
                return;
            }
        const int select = pad_get(ROW_SELECT).btn;
        const int with = p.mod == select ? p.btn : p.btn == select ? p.mod : -1;
        if (p.mod >= 0 && with >= 0) {
            const char *what = with == pad_get(4).btn ? "opens these settings" : with == pad_get(5).btn ? "opens the save states" : with == kGamepadBtn_R3 ? "rewinds" : NULL;
            if (what) { snprintf(s_note, sizeof s_note, "%s already %s. Pick another pair.", label, what); return; }
        }
    }
    for (int i = ROW_GAME; i < ROW_RESET; i++)
        if (i != row && same_pad(pad_get(i), p)) {
            if (!pad_put(i, kNone)) return;
            snprintf(lost, sizeof lost, "%s", kRows[i].name);
        }
    if (pad_put(row, p)) now_is(row, label, lost);
}

/* ---- both -------------------------------------------------------------------------------------------------------- */

static void clear_cell(void)
{
    if (s_row >= ROW_RESET) return;
    if (s_row < ROW_GAME) { snprintf(s_note, sizeof s_note, "The game needs %s. Pick another one instead.", kRows[s_row].name); return; }
    if (s_col == COL_PAD) { if (pad_put(s_row, kNone)) now_is(s_row, "no button", ""); return; }
    if (s_row == ROW_SETTINGS) { snprintf(s_note, sizeof s_note, "These settings need a key. Pick another one instead."); return; }
    if (s_row == ROW_GUIDE) { snprintf(s_note, sizeof s_note, "Its key is on the Field Guide page."); return; }
    if (s_row == ROW_PARTY) { if (snesrecomp_desktop_config_set("Controller", "Action2Key", "0") < 1) { failed(); return; } }
    else {
        char line[512], out[512];
        const int hot = hot_of(kRows[s_row].key);
        hot_line(hot, line, sizeof line);
        list_set(line, 0, "None", out, sizeof out);
        if (!hot_write(hot, kHot[hot].count == 1 ? "None" : out)) return;
    }
    now_is(s_row, "no key", "");
}

static void reset_all(void)
{
    int ok = 1;
    keybinds_reset_player(1);
    keybinds_save();
    /* No line means the default. Bigger and smaller window have none in the engine and are left alone. */
    for (int i = 0; i < kHotCount; i++) if (kHot[i].normal[0]) ok &= ini_set("KeyMap", kHot[i].key, kHot[i].normal);
    ok &= ini_set("KeyMap", "KeyMapVersion", "2");
    for (int r = ROW_TURBO; r <= ROW_LOAD; r++) ok &= ini_set("GamepadMap", kRows[r].key, NULL);
    ok &= ini_set("GamepadMap", "Controls", kDefaultControls);
    ok &= snesrecomp_desktop_config_set("Controller", "Action2Key", "8") == 1;      /* E, L3 and R3: src/bof2_party.c, src/bof2_fieldguide.c */
    ok &= snesrecomp_desktop_config_set("Controller", "Action2Pad", "8") == 1;
    ok &= snesrecomp_desktop_config_set("Controller", "Action1Pad", "9") == 1;
    ConfigReloadKeyMap(snesrecomp_desktop_config_path());
    Bof2ConfirmReload();
    if (ok) snprintf(s_note, sizeof s_note, "Every key and button is back to default.");
    else failed();
}

static int pad_there(void)
{
    if (s_held) return 1;
#if SNESRECOMP_SDL3
    int n = 0;
    SDL_free(SDL_GetJoysticks(&n));
    return n > 0;
#else
    return SDL_NumJoysticks() > 0;
#endif
}

static void take(void)
{
    s_note[0] = 0;
    if (s_row == ROW_CLOSE) { s_close = 1; return; }
    if (s_row == ROW_RESET) {
        if (s_asked_reset) reset_all();
        else snprintf(s_note, sizeof s_note, "This resets every key and button. Press again to do it.");
        s_asked_reset ^= 1;
        return;
    }
    if (s_row == ROW_GUIDE && s_col == COL_KEY) { snprintf(s_note, sizeof s_note, "Its key is on the Field Guide page."); return; }
    if (s_col == COL_PAD && !pad_there()) { snprintf(s_note, sizeof s_note, "No controller is connected."); return; }
    s_taking = 1;
    s_got_key = s_got_mod = s_mod_key = s_cancel = 0;
    s_got_scan = SDL_SCANCODE_UNKNOWN;
    s_got_pad = kNone;
    s_stale = s_held;
    s_order[0] = s_order[1] = -1;
    s_until = s_now + kWaitMs;
}

/* ---- presses ----------------------------------------------------------------------------------------------------- */

static void pad_event(int btn, int down)
{
    if (btn < 0 || btn >= kPadButtons) return;
    const uint32_t bit = 1u << btn;
    if (!!(s_held & bit) == !!down) return;
    s_held ^= bit;
    if (!s_taking || s_col != COL_PAD || s_got_pad.btn >= 0) return;
    if (s_stale & bit) { s_stale &= ~bit; return; }
    if (down) {
        if (s_order[0] < 0) s_order[0] = btn;
        else if (s_order[1] < 0) s_order[1] = btn;
        if (s_row < ROW_GAME || s_row >= ROW_PARTY) s_got_pad = (Pad){ -1, btn };   /* one button: nothing to wait for */
    } else if (s_order[0] >= 0) {
        /* The first one let go ends it: two that were down together are a pair, the one held first comes first. */
        s_got_pad = s_order[1] >= 0 ? (Pad){ s_order[0], s_order[1] } : (Pad){ -1, s_order[0] };
    }
}

static int is_modifier(SDL_Keycode key)
{
    return key == SDLK_LSHIFT || key == SDLK_RSHIFT || key == SDLK_LCTRL || key == SDLK_RCTRL || key == SDLK_LALT || key == SDLK_RALT;
}

static void key_event(const SDL_Event *e, int down)
{
    if (!s_taking || s_got_key || (down && SNESRECOMP_SDL_EVENT_REPEAT(*e))) return;
    const SDL_Keycode key = SNESRECOMP_SDL_EVENT_KEY(*e);
    if (down && key == SDLK_ESCAPE && !(s_col == COL_KEY && s_row == ROW_SETTINGS)) { s_cancel = 1; return; }
    if (s_col != COL_KEY) return;
    if (down && is_modifier(key) && s_row >= ROW_GAME && s_row != ROW_PARTY) { s_mod_key = (int)key; return; }   /* Shift+... may follow */
    if (!down && (!s_mod_key || (int)key != s_mod_key)) return;
    s_got_key = (int)key;
    s_got_mod = down && !is_modifier(key) ? (int)SNESRECOMP_SDL_EVENT_MOD(*e) : 0;
#if SNESRECOMP_SDL3
    s_got_scan = e->key.scancode;
#else
    s_got_scan = e->key.keysym.scancode;
#endif
}

/* A controller SDL has no layout for reports plain joystick events, which the host reads in the Xbox order. */
static int is_plain_stick(SDL_JoystickID id)
{
#if SNESRECOMP_SDL3
    return !SDL_IsGamepad(id);
#else
    return SDL_GameControllerFromInstanceID(id) == NULL;
#endif
}

/* SDL calls this on the thread that pumps events, the main one, as each event arrives. What came is acted on in poll_nav. */
#if SNESRECOMP_SDL3
static bool SDLCALL on_event(void *ud, SDL_Event *e)
#else
static int SDLCALL on_event(void *ud, SDL_Event *e)
#endif
{
    (void)ud;
    if (!s_open || s_close) return 1;
    switch (e->type) {
    case SDL_KEYDOWN: key_event(e, 1); break;
    case SDL_KEYUP: key_event(e, 0); break;
    case SDL_CONTROLLERBUTTONDOWN:
    case SDL_CONTROLLERBUTTONUP: {
        const int b = SNESRECOMP_SDL_EVENT_BUTTON(*e);
        if (b <= kGamepadBtn_DpadRight) pad_event(b, e->type == SDL_CONTROLLERBUTTONDOWN);
        break;
    }
    case SDL_CONTROLLERAXISMOTION: {
        const int axis = SNESRECOMP_SDL_EVENT_AXIS(*e), v = SNESRECOMP_SDL_EVENT_AXIS_VALUE(*e);
        const int btn = axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? kGamepadBtn_L2 : axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT ? kGamepadBtn_R2 : -1;
        if (btn >= 0 && (v >= 16000 || v < 8000)) pad_event(btn, v >= 16000);
        break;
    }
    case SDL_JOYBUTTONDOWN:
    case SDL_JOYBUTTONUP:
        if (e->jbutton.button <= kGamepadBtn_DpadRight && is_plain_stick(e->jbutton.which)) pad_event(e->jbutton.button, e->type == SDL_JOYBUTTONDOWN);
        break;
    case SDL_JOYHATMOTION:
        if (e->jhat.hat == 0 && is_plain_stick(e->jhat.which)) {
            pad_event(kGamepadBtn_DpadUp, e->jhat.value & SDL_HAT_UP);
            pad_event(kGamepadBtn_DpadDown, e->jhat.value & SDL_HAT_DOWN);
            pad_event(kGamepadBtn_DpadLeft, e->jhat.value & SDL_HAT_LEFT);
            pad_event(kGamepadBtn_DpadRight, e->jhat.value & SDL_HAT_RIGHT);
        }
        break;
    case SDL_CONTROLLERDEVICEREMOVED:
    case SDL_JOYDEVICEREMOVED:
        s_held = s_stale = 0;
        break;
    default: break;
    }
    return 1;
}

static void watch(int on)
{
    if (on == s_watching) return;
    s_watching = on;
    if (on) { SDL_AddEventWatch(on_event, NULL); return; }
#if SNESRECOMP_SDL3
    SDL_RemoveEventWatch(on_event, NULL);
#else
    SDL_DelEventWatch(on_event, NULL);
#endif
}

/* ---- drawing ----------------------------------------------------------------------------------------------------- */

static const uint32_t kBack = 0xF4101A28u, kEdge = 0xFFC8D0E0u, kWhite = 0xFFFFFFFFu, kDim = 0xFF98A6B8u,
                      kGold = 0xFFFFD24Du, kBox = 0xFF22344Cu, kLit = 0xFF46648Cu;
static const int kColX[2] = { 262, 382 }, kColW[2] = { 114, 114 };

static void text(int x, int y, const char *s, uint32_t colour, int scale) { snes_ovl_font_draw_text(s_px, kW, kH, x, y, s, colour, scale); }

/* A box with a name in it, in small letters when it is long. */
static void cell(int col, int y, const char *s, int lit, int dead)
{
    const int x = kColX[col], w = kColW[col], small = snes_ovl_font_text_width(s, 2) > w - 12;
    char shown[64];
    size_t n = (size_t)snprintf(shown, sizeof shown, "%s", s);
    if (n >= sizeof shown) n = sizeof shown - 1;
    while (n > 1 && small && snes_ovl_font_text_width(shown, 1) > w - 12) shown[--n] = 0;
    snes_ovl_fill_rect(s_px, kW, kH, x, y, w, kRowH - 2, lit ? kLit : kBox);
    if (lit) snes_ovl_stroke_rect(s_px, kW, kH, x, y, w, kRowH - 2, kGold);
    text(x + 6, y + (small ? 6 : 0), shown[0] ? shown : "-", dead || !shown[0] ? kDim : kWhite, small ? 1 : 2);
}

/* The note in one or two lines of large letters. */
static void note(const char *s, int y)
{
    char line[160];
    size_t cut = 0;
    if (snes_ovl_font_text_width(s, 2) <= kW - 40) { text(20, y, s, kGold, 2); return; }
    for (size_t i = 0; s[i] && i < sizeof line - 1; i++) {
        if (s[i] != ' ') continue;
        snprintf(line, sizeof line, "%.*s", (int)i, s);
        if (snes_ovl_font_text_width(line, 2) > kW - 40) break;
        cut = i;
    }
    snprintf(line, sizeof line, "%.*s", (int)cut, s);
    text(20, y, line, kGold, 2);
    text(20, y + 22, s + cut + 1, kGold, snes_ovl_font_text_width(s + cut + 1, 2) > kW - 40 ? 1 : 2);
}

static void render(void)
{
    const SnesOvlFont *before = snes_ovl_get_font();
    snes_ovl_set_font(snes_ovl_font_latin1());   /* small letters too: the host's own has capitals only */
    snes_ovl_fill_rect(s_px, kW, kH, 0, 0, kW, kH, kBack);
    snes_ovl_stroke_rect(s_px, kW, kH, 6, 6, kW - 12, kH - 12, kEdge);
    text(20, 14, "Controls", kGold, 2);
    text(kColX[COL_KEY] + 6, 44, "Key", kDim, 2);
    text(kColX[COL_PAD] + 6, 44, "Gamepad", kDim, 2);
    for (int i = 0; i < kShown; i++) {
        const int row = s_first + i, y = kTop + kRowH * i, on = row == s_row;
        char value[96];
        if (row >= ROW_RESET) {
            if (on) snes_ovl_fill_rect(s_px, kW, kH, 14, y, snes_ovl_font_text_width(kRows[row].label, 2) + 12, kRowH - 2, kLit);
            text(20, y, kRows[row].label, on ? kWhite : kGold, 2);
            continue;
        }
        text(20, y, kRows[row].label, on ? kWhite : kEdge, 2);
        for (int col = 0; col < 2; col++) {
            const int lit = on && col == s_col;
            if (col == COL_KEY) key_text(row, value, sizeof value);
            else pad_text(pad_get(row), value, sizeof value);
            cell(col, y, lit && s_taking ? "press..." : value, lit, row == ROW_GUIDE && col == COL_KEY);
        }
    }
    /* Where the list stands. */
    snes_ovl_fill_rect(s_px, kW, kH, 500, kTop, 3, kRowH * kShown - 2, kBox);
    snes_ovl_fill_rect(s_px, kW, kH, 500, kTop + (kRowH * kShown - 2) * s_first / ROW_COUNT, 3, (kRowH * kShown - 2) * kShown / ROW_COUNT, kEdge);
    if (s_taking) {
        char ask[160];
        const int left = (int)(s_until - s_now + 999) / 1000;
        const int pair = s_row >= ROW_GAME && s_row < ROW_PARTY;
        if (s_col == COL_KEY) snprintf(ask, sizeof ask, "%s: press a key%s. %d", kRows[s_row].name, pair ? ", or Shift, Ctrl or Alt and a key" : "", left);
        else snprintf(ask, sizeof ask, "%s: press a button%s. %d", kRows[s_row].name, pair ? ", or two together" : " on the controller", left);
        note(ask, 366);
    } else if (s_note[0]) note(s_note, 366);
    text(20, 416, !s_taking ? "A or Enter: change.  X or Delete: take away.  B or Esc: close."
                  : s_row == ROW_SETTINGS && s_col == COL_KEY ? "Wait to keep the old one." : "Esc, or waiting, keeps the old one.", kDim, 1);
    text(20, 428, "The left stick always works as the D-pad. Changes are saved at once.", kDim, 1);
    snes_ovl_set_font(before == snes_ovl_font_builtin() ? NULL : before);
}

/* ---- panel ------------------------------------------------------------------------------------------------------- */

static void move(uint32_t pad)
{
    const int was = s_row;
    if (pad & SNES_PAD_UP) s_row = s_row ? s_row - 1 : ROW_COUNT - 1;
    if (pad & SNES_PAD_DOWN) s_row = s_row + 1 < ROW_COUNT ? s_row + 1 : 0;
    if (pad & (SNES_PAD_LEFT | SNES_PAD_RIGHT)) s_col = (pad & SNES_PAD_RIGHT) != 0;
    if (s_row < s_first) s_first = s_row;
    if (s_row >= s_first + kShown) s_first = s_row - kShown + 1;
    if (s_row != was) s_note[0] = 0, s_asked_reset = 0;
}

static int any_key(void)
{
    int n = 0;
#if SNESRECOMP_SDL3
    const bool *k = SDL_GetKeyboardState(&n);
#else
    const uint8_t *k = SDL_GetKeyboardState(&n);
#endif
    for (int i = 0; i < n; i++) if (k[i] && i != SDL_SCANCODE_CAPSLOCK && i != SDL_SCANCODE_NUMLOCKCLEAR && i != SDL_SCANCODE_SCROLLLOCK) return 1;
    return 0;
}

static void poll_nav(uint32_t pad, uint32_t ticks)
{
    const uint32_t arrows = pad & (SNES_PAD_UP | SNES_PAD_DOWN | SNES_PAD_LEFT | SNES_PAD_RIGHT);
    const uint32_t press = pad & ~s_prev;
    s_now = ticks;
    s_prev = pad;
    if (!s_open || s_close) return;
    if (s_taking) {
        if (s_cancel || (int32_t)(ticks - s_until) >= 0) snprintf(s_note, sizeof s_note, "%s: nothing changed.", kRows[s_row].name);
        else if (s_col == COL_KEY && s_got_key) bind_key(s_row, s_got_scan, (SDL_Keycode)s_got_key, s_got_mod & (KMOD_SHIFT | KMOD_CTRL | KMOD_ALT));
        else if (s_col == COL_PAD && s_got_pad.btn >= 0) bind_pad(s_row, s_got_pad);
        else return;
        s_taking = 0;
        s_quiet = 1;
        return;
    }
    if (s_quiet) { s_quiet = pad || s_held || any_key(); return; }
    if (press & arrows) { move(press & arrows); s_repeat_at = ticks + SNES_OVL_REPEAT_DELAY; }
    else if (arrows && (int32_t)(ticks - s_repeat_at) >= 0) { move(arrows); s_repeat_at = ticks + SNES_OVL_REPEAT_RATE; }
    if (press & SNES_PAD_A) take();
    else if (press & SNES_PAD_X) clear_cell();
    else if (press & SNES_PAD_B) s_close = 1;
}

/* Keys that are not one of the game's buttons; those come in through poll_nav. */
static void handle_key(int key, int repeat)
{
    if (s_taking || s_quiet) return;
    if (key == SDLK_UP) move(SNES_PAD_UP);
    else if (key == SDLK_DOWN) move(SNES_PAD_DOWN);
    else if (key == SDLK_LEFT) move(SNES_PAD_LEFT);
    else if (key == SDLK_RIGHT) move(SNES_PAD_RIGHT);
    else if (repeat) return;
    else if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) take();
    else if (key == SDLK_DELETE) clear_cell();
    else if (key == SDLK_ESCAPE || key == SDLK_BACKSPACE) s_close = 1;
}

static void handle_mouse(const SnesOverlayMouse *m)
{
    if (s_taking) return;
    if (m->event == kSnesOverlayMouse_Wheel) { move(m->wheel_y > 0 ? (s_row ? SNES_PAD_UP : 0) : s_row + 1 < ROW_COUNT ? SNES_PAD_DOWN : 0); return; }
    if (m->event != kSnesOverlayMouse_Down || m->button != 1 || !m->inside || m->y < kTop || m->y >= kTop + kRowH * kShown) return;
    const int row = s_first + (m->y - kTop) / kRowH;
    if (row != s_row) s_asked_reset = 0;
    s_row = row;
    if (row < ROW_RESET && m->x < kColX[COL_KEY]) return;
    s_col = m->x >= kColX[COL_PAD];
    take();
}

static int is_open(void) { return !s_close; }
bool Bof2ControlsIsOpen(void) { return s_open && !s_close; }

static void on_close(void)
{
    watch(0);
    s_open = s_taking = 0;
}

#if BOF2_TEST_TOOLS && SNESRECOMP_SDL3
/* Test builds: BOF2_CONTROLS_TEST gives the game a made-up controller and plays this script once the page is open, one word every few
 * pumps. +N and -N press and let go controller button N (kGamepadBtn_), kNAME and KNAME press and let go a key ("Shift+F2", "_" for a
 * blank), = writes every row to the log, pFILE the page as a picture, . waits. "c" as the first word opens the page at the start. */
static SDL_Joystick *s_test_pad;
static const char *s_test;
static void test_pad(void)
{
    s_test = getenv("BOF2_CONTROLS_TEST");
    if (!s_test) return;
    SDL_VirtualJoystickDesc d;
    SDL_INIT_INTERFACE(&d);
    d.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.vendor_id = d.product_id = 1;
    d.naxes = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons = 15;
    d.name = "Test pad";
    const SDL_JoystickID id = SDL_AttachVirtualJoystick(&d);
    s_test_pad = id ? SDL_OpenJoystick(id) : NULL;
    if (!s_test_pad) fprintf(stderr, "[controls] ERROR: no test pad: %s\n", SDL_GetError());
    else for (int a = SDL_GAMEPAD_AXIS_LEFT_TRIGGER; a <= SDL_GAMEPAD_AXIS_RIGHT_TRIGGER; a++) SDL_SetJoystickVirtualAxis(s_test_pad, a, -32768);
    if (*s_test == 'c') { s_test++; Bof2ControlsOpen(); }
}

static void test_step(void)
{
    static int pump;
    char word[256], one[96];
    if (!s_test || ++pump % 4) return;
    while (*s_test == ' ') s_test++;
    if (!*s_test) return;
    const size_t n = strcspn(s_test, " ");
    snprintf(word, sizeof word, "%.*s", (int)n, s_test);
    s_test += n;
    if (word[0] == '+' || word[0] == '-') {
        const int b = atoi(word + 1), down = word[0] == '+';
        if (b < 15) SDL_SetJoystickVirtualButton(s_test_pad, b, down);
        else SDL_SetJoystickVirtualAxis(s_test_pad, b == 15 ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, down ? 32767 : -32768);
    } else if (word[0] == 'k' || word[0] == 'K') {
        SDL_Event e;
        int mod;
        for (char *c = word; *c; c++) if (*c == '_') *c = ' ';
        memset(&e, 0, sizeof e);
        e.type = word[0] == 'k' ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        e.key.key = parse_combo(word + 1, &mod);
        e.key.mod = (SDL_Keymod)mod;
        e.key.scancode = SDL_GetScancodeFromKey(e.key.key, NULL);
        e.key.down = word[0] == 'k';
        SDL_PushEvent(&e);
    } else if (word[0] == 'p') {
        FILE *f = fopen(word + 1, "wb");
        if (!f) return;
        fprintf(f, "P6 %d %d 255\n", kW, kH);
        for (int i = 0; i < kW * kH; i++) { const uint8_t c[3] = { (uint8_t)(s_px[i] >> 16), (uint8_t)(s_px[i] >> 8), (uint8_t)s_px[i] }; fwrite(c, 1, 3, f); }
        fclose(f);
    } else if (word[0] == '=') {
        fprintf(stderr, "[controls]");
        for (int r = 0; r < ROW_RESET; r++) { key_text(r, one, sizeof one); fprintf(stderr, "%s%s", r ? "|" : " ", one); pad_word(pad_get(r), one, sizeof one); fprintf(stderr, "/%s", one); }
        fprintf(stderr, "\n[controls] engine");
        for (int b = 0; b < kPadButtons; b++) fprintf(stderr, " %d", FindCmdForGamepadButton(b, 1u << b));
        fprintf(stderr, " note: %s\n", s_note);
        fflush(stderr);
    }
}
#endif

static int image(const uint32_t **px, int *w, int *h)
{
    if (!s_open) {
        s_open = 1;
        s_row = s_first = s_taking = s_quiet = s_asked_reset = 0;
        s_prev = ~0u;                                /* what opened the page is not a press on it */
        s_held = s_stale = 0;
        s_note[0] = 0;
        s_col = 0;
        watch(1);
    }
#if BOF2_TEST_TOOLS && SNESRECOMP_SDL3
    test_step();
#endif
    render();
    *px = s_px; *w = kW; *h = kH;
    return 1;
}

/* The Companion's guided setup of a controller SDL does not know, or knows wrongly: lines in SDL's own format. SDL reads the file
 * as its gamepads start, so it is named before that; a controller plugged in later is covered too. */
void Bof2ControlsAfterConfig(void)
{
    char path[1100];
    if (!snesrecomp_exe_dir_path("controller-mappings.txt", path, sizeof path)) return;
    FILE *f = fopen(path, "rb");
    if (!f) return;
    fclose(f);
    SDL_SetHint("SDL_GAMECONTROLLERCONFIG_FILE", path);
    fprintf(stderr, "[controls] using controller-mappings.txt\n");
}

void Bof2ControlsOpen(void)
{
    if (s_id < 0) return;
    s_close = 0;
    snes_settings_menu_close();
    snes_overlay_panel_open(s_id);
}

static void open_page(void *ud) { (void)ud; Bof2ControlsOpen(); }

/* Its row in the Esc menu; the caller counts it. */
void Bof2ControlsMenuRow(void)
{
    s_id = snes_overlay_panel_register(&(SnesOverlayPanel){
        .name = "controls", .is_open = is_open, .close = on_close, .poll_nav = poll_nav, .handle_key = handle_key,
        .handle_mouse = handle_mouse, .image = image, .after_shader = 1 });
    snes_settings_menu_add(&(SnesSettingItem){ .kind = kSnesSetting_Action, .label = "CONTROLS", .action = open_page,
        .help = "Change any key or controller button, with fast-forward, rewind and save states." });
#if BOF2_TEST_TOOLS && SNESRECOMP_SDL3
    test_pad();
#endif
}

/* The first three starts say where the settings are and how to fast-forward. Without the Companion nothing else does. */
void Bof2ControlsHint(void)
{
#ifndef __ANDROID__
    char text[16] = "", settings[96], turbo[96];
    snesrecomp_desktop_config_get("Gameplay", "KeysShown", text, sizeof text);
    const int shown = atoi(text);
    if (shown >= 3) return;
    snprintf(text, sizeof text, "%d", shown + 1);
    snesrecomp_desktop_config_set("Gameplay", "KeysShown", text);
    key_text(ROW_SETTINGS, settings, sizeof settings);
    key_text(ROW_TURBO, turbo, sizeof turbo);
    if (!strcmp(settings, "Escape")) snprintf(settings, sizeof settings, "Esc");
    if (!settings[0]) return;
    if (turbo[0]) Bof2Toast("Settings and controls: " TOAST_ITEM "%s" TOAST_PLAIN " or " TOAST_ITEM "Select+L" TOAST_PLAIN ". Fast-forward: hold " TOAST_ITEM "%s", settings, turbo);
    else Bof2Toast("Settings and controls: " TOAST_ITEM "%s" TOAST_PLAIN " or " TOAST_ITEM "Select+L", settings);
    Bof2ToastHold(9000);
#endif
}
