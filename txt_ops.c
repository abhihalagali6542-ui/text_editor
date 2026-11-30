#include "txt_ops.h"

//-----------------------------------------------------------------------------------------------------------------//

int insert_txt(EDITOR *edit,char *txt)
{
    LINE *newnode = malloc(sizeof(LINE));
    if(newnode == NULL)
    {
        printf("\n[ FAILURE ] Unable to insert txt\n\n");
        return FAILURE;
    }

    newnode->txt = malloc(strlen(txt)+1);
    if(newnode->txt == NULL)
    {
        free(newnode);
        return FAILURE;
    }

    strcpy(newnode->txt,txt);
    newnode->prev = NULL;
    newnode->next = NULL;

    if(edit->head == NULL && edit->tail == NULL)
    {
        edit->head = newnode;
        edit->tail = newnode;
        edit->cursor_line = newnode;
        edit->cursor_col = strlen(txt);
        return SUCCESS;
    }
    LINE *temp = edit->tail;
    temp->next = newnode;
    newnode->prev = temp;
    edit->tail = newnode;
    
    edit->cursor_line = newnode;
    edit->cursor_col = strlen(txt);
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int delete_txt(EDITOR *edit,int pos)
{
    LINE *temp = edit->cursor_line;
    if(temp == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(pos<=0 || edit->cursor_col<pos)
    {
        printf("\n[ ERROR ] Invalid input:\ndelete's num_chars should be positive\n\n");
        return FAILURE;
    }

    int start = edit->cursor_col - pos;
    int len = strlen(temp->txt);

    for(int i = start; i <= len - pos; i++)
    {
        temp->txt[i] = temp->txt[i + pos];
    }

    edit->cursor_col = start;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int copy_txt(EDITOR *edit,int start,int end)
{
    //printf("start: %d\nend: %d\n",start,end);
    if(start < 0 || end <= start || end > edit->cursor_col)
    {
        printf("\n[ ERROR ] Invalid position\n\n");
        return FAILURE;
    }
    LINE *temp = edit->cursor_line;
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }

    int j=0;
    
    char *clipboard = malloc((end-start)+1);
    
    for(int i=start;i<end;i++)
    {
       clipboard[j++] = temp->txt[i];
    }

    clipboard[j]='\0';
    
    free(edit->clipboard);
    edit->clipboard = clipboard;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int cut_txt(EDITOR *edit,int start,int end)
{
    //printf("start: %d\nend: %d\n",start,end);
    if(start < 0 || end <= start || end > edit->cursor_col)
    {
        printf("\n[ ERROR ] Invalid position\n\n");
        return FAILURE;
    }
    if(copy_txt(edit,start,end)==FAILURE)
    {
        return FAILURE;
    }
    LINE *temp = edit->cursor_line;
    if(temp == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    strcpy(&temp->txt[start],&temp->txt[end]);
    
    if(edit->cursor_col > start)
    {
        edit->cursor_col = start;
    }
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int paste_txt(EDITOR *edit)
{
    if(edit->clipboard == NULL)
    {
        printf("\n[ INFO ] Clipboard is empty\n\n");
        return FAILURE;
    }
    LINE *temp = edit->cursor_line;
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    int len = strlen(temp->txt);
    int clip_len = strlen(edit->clipboard);

    for(int i = len; i >= edit->cursor_col; i--)
    {
        temp->txt[i + clip_len] = temp->txt[i];
    }

    for(int i = 0; i < clip_len; i++)
    {
        temp->txt[edit->cursor_col + i] = edit->clipboard[i];
    }

    edit->cursor_col += clip_len;
    return SUCCESS;
}

//-----------------------------------------------------------------------------------------------------------------//

int find_txt(EDITOR *edit,char *txt)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    LINE *temp = edit->head;
    int line = 1;
    int col = 0;
    while(temp)
    {
        char *txt_exits = strstr(temp->txt,txt);
        if(txt_exits!=NULL)
        {
            col = txt_exits - temp->txt;
            printf("\n[ SUCCESS ] Text found at line %d, column %d\n",line,col);
            return SUCCESS;
        }
        line++;
        temp = temp->next;
    }
    printf("\n[ FAILURE ] Text not found\n");
    return FAILURE;
}

//-----------------------------------------------------------------------------------------------------------------//

int replace_txt(EDITOR *edit, char *old_txt, char *new_txt)
{
    if(edit->head == NULL)
    {
        printf("\n[ ERROR ] Document is empty\n\n");
        return FAILURE;
    }
    if(new_txt == NULL)
    {
        return FAILURE;
    }
    LINE *temp = edit->head;
    while(temp)
    {
        char *txt_exits = strstr(temp->txt,old_txt);
        if(txt_exits!=NULL)
        {
            int start = txt_exits - temp->txt;
            int line_len = strlen(temp->txt);
            int old_len = strlen(old_txt);
            int new_len = strlen(new_txt);

            int new_size = line_len - old_len + new_len;

            char *updated_line = malloc(new_size + 1);

            if(updated_line == NULL)
                return FAILURE;

            int j = 0;
            for(int i = 0; i < start; i++)
            {
                updated_line[j++] = temp->txt[i];
            }

            for(int i = 0; i < new_len; i++)
            {
                updated_line[j++] = new_txt[i];
            }

            for(int i = start + old_len; i < line_len; i++)
            {
                updated_line[j++] = temp->txt[i];
            }

            updated_line[j] = '\0';

            free(temp->txt);
            temp->txt = updated_line;

            if(edit->cursor_line == temp)
            {
                if(edit->cursor_col > start)
                    edit->cursor_col = start + new_len;
                else if(edit->cursor_col >= start + old_len)
                    edit->cursor_col += new_len - old_len;
            }

            printf("Text replacement Successful\n");
            return SUCCESS;
        } 
        temp = temp->next;
    }
    printf("\n[ FAILURE ] Text replacement failed: specified text not found in the document\n\n");
}

//-----------------------------------------------------------------------------------------------------------------//
