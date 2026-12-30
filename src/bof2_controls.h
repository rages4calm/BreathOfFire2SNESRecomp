#ifndef BOF2_CONTROLS_H
#define BOF2_CONTROLS_H
/* The Controls page of the Esc menu (src/bof2_controls.c): every key and controller button. */
#include <stdbool.h>

void Bof2ControlsAfterConfig(void); /* before SDL starts */
void Bof2ControlsMenuRow(void);     /* its row, at machine ready */
void Bof2ControlsOpen(void);
bool Bof2ControlsIsOpen(void);
void Bof2ControlsHint(void);        /* the first starts: where the settings are, how to fast-forward */

#endif
