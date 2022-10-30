/******************************************************************************
 * (c) 2010-2019 AED Team
 * Last modified: abl 2019-03-01
 *
 * NAME
 *   words.h
 *
 * DESCRIPTION
 *   Structure and prototypes for type t_palavra
 *   t_palavra includes a string (nome) and an int (ocorrencias)
 *
 * COMMENTS
 *   Needs list.h definitions
 ****************************************************************************/

#ifndef _DICIONARIO_H
#define _DICIONARIO_H

/* ex-utils */


/* Types of structures*/
typedef struct _t_header t_header;  //struct with the number of words in the list of words with size = (index + 1)

struct _t_header{
    int n_palavras;
    char **array_pal;
};

/* Funtion Headers fo dict file*/
int ver_nome_dict (char *nome_dict);
int belong_dict(char **array_pal, char *word, int l, int r);
void AlocateWords (int size_word, t_header **head);
void swap (char *a, char *b);
int partition(char *a[], int l, int r);
void quicksort(char *a[], int l, int r);
void InsertWord (char *word, char **p, int i);
t_header **dict_aloc (FILE * fp);
void free_dict(t_header **head);



#endif