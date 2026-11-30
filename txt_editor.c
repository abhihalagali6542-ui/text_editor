#include "txt_editor.h"
#include "txt_ops.h"
#include "file_ops.h"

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
    printf("\nText Editor Commands:\n"); 
    printf("1. insert <text> - Add text as a new line at the end\n");
    printf("2. delete <num_chars> - Delete characters before the cursor\n"); 
    printf("3. copy  <startpos> <endpos> - Copy selected characters to clipboard\n");
    printf("4. cut   <startpos> <endpos> - Cut selected characters and store in clipboard\n");
    printf("5. paste - Insert clipboard content at cursor position\n");
    printf("6. find <text> - Search for the given text in the document\n\n");
    printf("7. replace <old_text> <new_text> - Replace the specified text with new text\n");
    printf("8. undo - Undo the last operation\n");
    printf("9. redo - Redo the last undone operation\n"); 
    printf("10. save <file_name> - Save the current document to a file\n");
    printf("11. open  <file_name> - Open an existing .txt file\n");
    printf("12. close - Close the current document\n");
    printf("13. print - Print the current document\n");
    printf("14. exit - Exit the text editor Enter command:\n\n");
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
