#ifndef BOF2_FIELDGUIDE_H
#define BOF2_FIELDGUIDE_H
/* The Field Guide (docs/FIELD_GUIDE.md): bof2_fieldguide.c records what the player has seen and keeps it with each
 * save; bof2_fieldguide_ui.c is the panel and the map window; bof2_gamedata.c reads the game's own data. */
#include "mod_hook.h"
#include "bof2_gamedata.h"

union SDL_Event;
struct SaveLoadInfo;
struct SnesSecondaryView;

/* ---- host wiring (main.c, game_rtl.c) */
void Bof2GuideAfterConfig(void);                          /* the pad button's default */
void Bof2GuideOnMachineReady(void);
void Bof2GuideApply(void);                                /* the options changed */
void Bof2GuideAfterFrame(void);
void Bof2GuideOnStateLoaded(void);
int Bof2GuideHandleEvent(const union SDL_Event *event);
int Bof2GuideAsk(void);                  /* opens it, switched on first if need be, or says why not; 1 = it will open */
uint32_t Bof2GuideTitleInputs(uint32_t human);
void Bof2GuideFrameWidth(int width);                      /* the game picture's width: the panel grows with it */
int Bof2GuideSecondaryView(const uint8_t *field, int width, int height, unsigned index, int dw, int dh,
                           struct SnesSecondaryView *out);
void Bof2GuideStateSave(struct SaveLoadInfo *sli);
void Bof2GuideStateLoad(struct SaveLoadInfo *sli, uint32_t version);
bool Bof2GuideStatePreflight(const void *data, size_t size);
void Bof2GuideOpenAction(void *ud);                       /* the Esc row */
extern const char *const kBof2GuideKeys[6];
uint32 Bof2GuideSlotLoaded(CpuState *cpu, uint32 pc24);   /* mod_hook callbacks, recomp/bankc0.cfg */
uint32 Bof2GuideSlotSaved(CpuState *cpu, uint32 pc24);
uint32 Bof2GuideNewGame(CpuState *cpu, uint32 pc24);
#if BOF2_TEST_TOOLS
void Bof2GuideTest(const char *args, char *out, size_t cap);
#endif

/* ---- the record */
enum { FG_NOTES = 64, FG_NOTE_KINDS = 8 };
int TownShared(void);                    /* bof2_houses.c: several people to a house */
int TownTogether(int a, int b);           /* can these two live in one house */
int TownRoom(int i);                     /* could person i still move in, as far as the house goes */
typedef struct FgNote { uint16 map; uint8 x, y, kind; } FgNote;
extern const char *const kFgNoteKinds[FG_NOTE_KINDS];

int FgSeen(int map, int x, int y);
int FgEntered(int map);
const uint8 *FgLook(int map);              /* the screen registers there, for GdMapLoad */
int FgBounds(int map, int box[4]);        /* left, top, right, bottom of what was seen; 0 when nothing was */
int FgMet(int enemy), FgBeaten(int enemy), FgKills(int enemy);
int FgNoteCount(void);
FgNote *FgNoteAt(int i);
int FgNoteAdd(int map, int x, int y, int kind);   /* 0: the list is full */
void FgNoteRemove(int i);
int FgLastArea(void);                     /* the last map that was not the world */
int FgHere(int *map, int *x, int *y);     /* where the party stands; 0 while that is not known */
int FgFree(void);                         /* the player can walk */
int FgFlag(char set, int n);              /* the game's flags: 'S' story, 'N' town, 'C' chests, 'D' searched */

/* ---- Township (bof2_guide_town.c) */
enum { TOWN_HOUSES = 6, TOWN_PEOPLE = 27 };
typedef struct TownPerson {
    uint8 house;              /* 0-5 */
    uint8 flag, late, shop, shops;   /* lives there; comes only in the last phase; first shop and how many */
    uint16 message, map;      /* who (the script's speaker); where the person waits */
    const char *gives;
} TownPerson;
extern const TownPerson kTown[TOWN_PEOPLE];
int TownFounded(void);
int TownTenant(int house);                /* index into kTown, or -1 */
int TownWaiting(int person);              /* could be asked to move in now */
void TownName(int person, char out[GD_NAME]);

/* ---- the panel */
void FgUiRegister(void);
void FgUiOpen(void);
int FgUiIsOpen(void);
/* The second screen of an Android device (launcher/android/java/SecondScreen.java shows the picture and sends the fingers).
 * The first four may be called on any thread, FgScreenAfterFrame on the game's. */
enum { FG_SCREEN_MAX_W = 768, FG_SCREEN_H = 448 };
void FgScreenSize(int w, int h);                        /* its size in pixels; 0: there is none now */
void FgScreenFinger(int step, float x, float y);        /* 0 down, 1 moved, 2 lifted; in the picture's own pixels */
int FgScreenTake(uint32_t *rgba);                       /* a new picture, bytes R G B A: its width; 0: nothing new */
void FgScreenWant(int option);                          /* the player chose what the second screen shows (OPT_SECOND) */
void FgScreenAfterFrame(void);
void FgScreenTest(const char *args, char *out, size_t cap);   /* test builds */

void FgUiTest(const char *args);          /* test builds */
void FgUiShaman(int member, char *out, size_t cap);

#endif
