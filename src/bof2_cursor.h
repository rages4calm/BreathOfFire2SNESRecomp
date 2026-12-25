#ifndef BOF2_CURSOR_H
#define BOF2_CURSOR_H
/* Cursor memory in battle (bof2_cursor.c). Its chunk is the last one of a save state. */
#include <stddef.h>

struct SaveLoadInfo;
void Bof2CursorForget(void);                                  /* another game begins */
void Bof2CursorStateSave(struct SaveLoadInfo *sli);
void Bof2CursorStateLoad(struct SaveLoadInfo *sli);
size_t Bof2CursorStateSize(const void *data, size_t size);    /* bytes of the chunk at the end of a state, or 0 */
#endif
