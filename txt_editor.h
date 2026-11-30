#ifndef TXT_EDITOR_H
#define TXT_EDITOR_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX 1000
#define SUCCESS 0
#define FAILURE -1

typedef long int l_int;

typedef struct node
{
    char *txt;
    struct node *prev;
    struct node *next;
}LINE;

typedef struct
{
    LINE *head;
    LINE *tail;
    LINE *cursor_line;
    
    l_int cursor_col;

    char *clipboard;

    char *fname;
    FILE *fptr;

}EDITOR;

//-----------------------------------------------------------------------------------------------------------------//

int start_editor(EDITOR *);
void print_banner();
void print_menu();
void editor_init(EDITOR *);
int display_document(EDITOR *);


//-----------------------------------------------------------------------------------------------------------------//

#endif