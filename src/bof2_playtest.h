#pragma once
/* Playtest diagnostics (src/bof2_playtest.c): off unless diagnostics/bof2-marks.txt is beside the exe, which no release has. */
#include "desktop/sdl_compat.h"

void Bof2PlaytestStart(void);
int Bof2PlaytestEvent(const SDL_Event *event);   /* B, N and comma; 1: taken */
void Bof2PlaytestBeforeFrame(void);
/* The robot's B, N and comma in one, before the next frame (tools/robot). 0: diagnostics are off. */
int Bof2PlaytestMark(const char *note);
/* Zeroes what the stacks leave behind and the idle counter in a copy of work RAM: the same game can differ there. */
void Bof2BlankDeadStack(uint8_t *ram);
void Bof2PlaytestCut(void);                      /* the robot wrote memory: buttons from before this do not lead here */              /* real frames */
void Bof2PlaytestAfterDraw(void);
void Bof2PlaytestPanelPump(const char *panel);    /* B while a menu or panel freezes the game; every pump */
