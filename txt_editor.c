#include "txt_editor.h"
#include "txt_ops.h"
#include "file_ops.h"
#include "cursor.h"

//-----------------------------------------------------------------------------------------------------------------//

int start_editor(EDITOR *edit)
{
    char input[MAX];
    char *cmd;
    char *arg;

    while(1)
    {
        printf("Enter Command: ");
        fgets(input,sizeof(input),stdin);

        cmd = strtok(input," \n");
        if(cmd == NULL)
        {
            continue;
        }
        arg = strtok(NULL,"\n");

        if(!strcmp(cmd,"insert"))
        {
            if(arg==NULL)
            {
                if(insert_txt(edit,"")==SUCCESS)
                {
                    printf("\n[ SUCCESS ] blank inserted\n\n");
                }
                continue;
            }
            if(insert_txt(edit,arg)==SUCCESS)
            {
                printf("\n[ SUCCESS ] text inserted\n\n");
            }
        }
        else if(!strcmp(cmd,"print"))
        {
            display_document(edit);
        }
        else if(!strcmp(cmd,"delete"))
        {
            if(arg==NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("delete <num_chars> - Delete characters before the cursor\n\n");
                continue;
            }
            int pos = atoi(arg);
            if(delete_txt(edit,pos)==SUCCESS)
                printf("\n[ SUCCESS ] text deleted\n\n");

        }
        else if(!strcmp(cmd,"copy"))
        {
            char *start = strtok(arg," ");
            char *end = strtok(NULL,"");
            if(start == NULL || end == NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("copy <startpos> <endpos> - Copy selected characters to clipboard\n\n");
                continue;
            }
            // printf("start: %s\nend: %s\n",start,end);
            if(copy_txt(edit,atoi(start),atoi(end))==SUCCESS)
                printf("\n[ SUCCESS ] text copied\n\n");
        }
        else if(!strcmp(cmd,"cut"))
        {
            char *start = strtok(arg," ");
            char *end = strtok(NULL,"");
            if(start == NULL || end == NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("cut <startpos> <endpos> - Cut selected characters and store in clipboard\n\n");
                continue;
            }
            if(cut_txt(edit,atoi(start),atoi(end))==SUCCESS)
                printf("\n[ SUCCESS ] text cut\n\n");
        }
        else if(!strcmp(cmd,"paste"))
        {
            if(paste_txt(edit)==SUCCESS)
                printf("\n[ SUCCESS ] text pasted\n\n");
        }
        else if(!strcmp(cmd,"replace"))
        {
            if(arg == NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("replace <old_text> <new_text> - Replace the specified text with new text\n\n");
                continue;
            }
            char *old_txt = strtok(arg," ");
            char *new_txt = strtok(NULL,"");

            replace_txt(edit,old_txt,new_txt);
        }
        else if(!strcmp(cmd,"find"))
        {
            if(arg == NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("find <text> - Search for the given text in the document\n\n");
                continue;
            }
            find_txt(edit,arg);
        }
        else if(!strcmp(cmd,"save"))
        {
            if(arg==NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("save <file_name> - Save the current document to a file\n\n");
                continue;
            }
            if(save_file(edit,arg)==SUCCESS)
                printf("\n[ SUCCESS ] file saved\n\n");
        }
        else if(!strcmp(cmd,"open"))
        {
            if(arg==NULL)
            {
                printf("\n[ ERROR ] Invalid input:\n");
                printf("open  <file_name> - Open an existing .txt file\n\n");
                continue;
            }
            if(open_file(edit,arg)==SUCCESS)
                printf("\n[ SUCCESS ] file opned\n\n");
        }
        else if(!strcmp(cmd,"close"))
        {
            close_file(edit);
        }
        else if(!strcmp(cmd,"left"))
        {
            move_left(edit);
        }
        else if(!strcmp(cmd,"right"))
        {
            move_right(edit);
        }
        else if(!strcmp(cmd,"sol"))
        {
            move_sol(edit);
        }
        else if(!strcmp(cmd,"eol"))
        {
            move_eol(edit);
        }
        else if(!strcmp(cmd,"sof"))
        {
            move_sof(edit);
        }
        else if(!strcmp(cmd,"eof"))
        {
            move_eof(edit);
        }
        else if(!strcmp(cmd,"up"))
        {
            move_up(edit);
        }
        else if(!strcmp(cmd,"down"))
        {
            move_down(edit);
        }
        else if(!strcmp(cmd,"exit"))
        {
            printf("exiting...\n");
            return SUCCESS;
        }
        else if(!strcmp(cmd,"help"))
        {
            printf("[ HELP MENU ] \n");
            print_menu();
        }
        else
        {
            printf("\n[ ERROR ] invalid! re-try:\n\n");
        }
    }
}


//-----------------------------------------------------------------------------------------------------------------//

void print_banner()
{
    printf("\n|=============================================================================================|\n");
    printf("                                    TEXT EDITOR v1.0\n");
    printf("|=============================================================================================|\n");
}

//-----------------------------------------------------------------------------------------------------------------//

void print_menu()
{
   printf("\nText Editor Commands\n\n");
    printf("insert              -> Create new blank line\n");
    printf("insert <text>       -> Insert text\n");
    printf("delete <num_chars>  -> Delete characters before cursor\n");
    printf("copy <start> <end>  -> Copy selected text\n");
    printf("cut <start> <end>   -> Cut selected text\n");
    printf("paste               -> Paste copied text\n");
    printf("find <text>         -> Search text\n");
    printf("replace <old> <new> -> Replace text\n");
    printf("left / right        -> Move cursor left / right\n");
    printf("sol / eol           -> Move to start / end of line\n");
    printf("sof / eof           -> Move to start / end of file\n");
    printf("up / down           -> Move cursor up / down\n");
    printf("undo                -> Undo operation\n");
    printf("redo                -> Redo operation\n");
    printf("save <file_name>    -> Save document\n");
    printf("open <file_name>    -> Open existing file\n");
    printf("close               -> Close document\n");
    printf("print               -> Display document\n");
    printf("help                -> Display commands\n");
    printf("exit                -> Exit editor\n\n");
}

//-----------------------------------------------------------------------------------------------------------------//

void editor_init(EDITOR *edit)
{
    edit->head=NULL;
    edit->tail=NULL;
    edit->cursor_line=NULL;
    edit->cursor_col=0;
    edit->clipboard=NULL;
    edit->fname=NULL;
    edit->fptr=NULL;
}

//-----------------------------------------------------------------------------------------------------------------//

int display_document(EDITOR *edit)
{
    printf("\n|----------------------------------------------------------------------------------------------------|\n");
    LINE *temp = edit->head;
    if(temp==NULL)
        printf("[ INFO ] Empty document\n");
    int line = 1,cursor_line = 1;
    while(temp)
    {
        printf("line %d: ",line);
        printf("%s\n",temp->txt);
        if(temp == edit->cursor_line)
        {
            cursor_line = line;
        }
        line++;
        temp=temp->next;
    }
    printf("Cursor position: Line %d, Column %ld\n",cursor_line,edit->cursor_col);
    printf("|----------------------------------------------------------------------------------------------------|\n\n");
}

//-----------------------------------------------------------------------------------------------------------------//
