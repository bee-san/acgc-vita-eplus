#ifndef PC_AC_DIALOGUE_H
#define PC_AC_DIALOGUE_H

/* Only mMsg's visible dialogue draw enables capture. Other font users (names,
 * menus, choices) cannot enter the stream. No allocation, file I/O or waiting. */
void pc_ac_dialogue_begin(void);
void pc_ac_dialogue_glyph(unsigned bank, unsigned code);
void pc_ac_dialogue_newline(void);
/* page_state: the message window's state for this drawn frame. Only a
 * COMPLETE page (typewriter finished) is published, once per page. */
enum { PC_AC_DIALOGUE_OTHER = 0, PC_AC_DIALOGUE_TYPING = 1, PC_AC_DIALOGUE_COMPLETE = 2 };
void pc_ac_dialogue_end(int page_state);
void pc_ac_dialogue_clear(void);

/* Latest bounded UTF-8 visible page; empty immediately after a local clear.
 * Existing Rubi CALL hooks reject empty text and retain their previous capture. */
const char* pc_ac_dialogue_current(void);

#endif
