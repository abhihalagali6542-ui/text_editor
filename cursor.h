#ifndef CURSOR_H
#define CURSOR_H

#include "txt_editor.h"

//-----------------------------------------------------------------------------------------------------------------//

int move_left(EDITOR *);
int move_right(EDITOR *);
int move_sol(EDITOR *);
int move_eol(EDITOR *);
int move_sof(EDITOR *);
int move_eof(EDITOR *);
int move_up(EDITOR *);
int move_down(EDITOR *);

//-----------------------------------------------------------------------------------------------------------------//

#endif