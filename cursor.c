#include "cursor.h"

int move_left(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_col == 0)
    {
        printf("\n[ ERROR ] Cursor is at the beginning\n\n");
        return FAILURE;
    }
    edit->cursor_col--;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_right(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_col > strlen(edit->cursor_line->txt))
    {
        printf("\n[ ERROR ] Cursor is at the last\n\n");
        return FAILURE;
    }
    edit->cursor_col++;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_sol(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_col == 0)
    {
        printf("\n[ ERROR ] Cursor is at the beginning\n\n");
        return FAILURE;
    }
    edit->cursor_col = 0;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_eol(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_col == strlen(edit->cursor_line->txt))
    {
        printf("\n[ ERROR ] Cursor is at the last\n\n");
        return FAILURE;
    }
    edit->cursor_col = strlen(edit->cursor_line->txt);
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_sof(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_line == edit->head && edit->cursor_col == 0)
    {
        printf("\n[ ERROR ] Cursor already at the beginning of first line\n\n");
        return FAILURE;
    }
    edit->cursor_line = edit->head;
    edit->cursor_col = 0;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_eof(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_line == edit->tail && edit->cursor_col == strlen(edit->cursor_line->txt))
    {
        printf("\n[ ERROR ] Cursor already at the last of last line\n\n");
        return FAILURE;
    }
    edit->cursor_line = edit->tail;
    edit->cursor_col = strlen(edit->cursor_line->txt);
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int move_up(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_line == edit->head)
    {
        printf("\n[ ERROR ] Cursor already at the first line\n\n");
        return FAILURE;
    }
    edit->cursor_line = edit->cursor_line->prev;
    
    if(edit->cursor_col > strlen(edit->cursor_line->txt))
        edit->cursor_col = strlen(edit->cursor_line->txt);

    return SUCCESS;   
}

//-----------------------------------------------------------------------------------------------------------------//

int move_down(EDITOR *edit)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(edit->cursor_line == edit->tail)
    {
        printf("\n[ ERROR ] Cursor already at the last line\n\n");
        return FAILURE;
    }
    edit->cursor_line = edit->cursor_line->next;
    
    if(edit->cursor_col > strlen(edit->cursor_line->txt))
        edit->cursor_col = strlen(edit->cursor_line->txt);

    return SUCCESS;   
}

//-----------------------------------------------------------------------------------------------------------------//
