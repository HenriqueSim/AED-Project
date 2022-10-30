/******************************************************************************
 * NAME
 *   dict.c
 *
 * DESCRIPTION
 *   Program that reads the dictionary from the file ".dict" and alocates it memory.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"


#define MAX_STR 100

int ver_nome_dict (char *nome_dict)
{
    int i=0, m=0;
    char reff[] = {".dict"};

    i = strlen(nome_dict) - 1;
    for (m = 4; m >= 0 ; m-- , i--)
    {
        if (nome_dict[i] != reff [m])
            return 0;
    }
    return 1;
}



int belong_dict(char **array_pal, char *word, int l, int r)
{
    
    while (r>=l){
        int m= (l+r)/2;
        if (strcmp(word,array_pal[m]) == 0)
            return m;
        if (strcmp(word,array_pal[m]) < 0) 
            r = m - 1;
        else
            l = m + 1;
    }
return -1;
}



/*******************************************
 * Alocar espaço para cada palavra (está na "coluna" i logo tem i+1 comprimento e depois +1 para o \0);
 * Alocar de trás para a frente;
 * 
 * **************************************************/

void AlocateWords (int size_word, t_header **head)
{
    int i = 0, m = 0;
    for (i=0; i<size_word ; i++){
        if (head[i]->n_palavras != 0){
            head[i]->array_pal = (char**)malloc(sizeof(char*)*(head[i]->n_palavras));  // Alocar o array de palavras
                if (head[i]->array_pal == NULL)
                    exit(0);
        }
        for (m = head[i]->n_palavras; m > 0; m--){
            head[i]->array_pal[m-1] = (char*)malloc(sizeof(char)*(i+1 + 1));
                if (head[i]->array_pal[m-1] == NULL)
                    exit(0);
        }
        head[i]->n_palavras = 0;
    }
    return;
}



void InsertWord (char *word, char **p, int i)
{   
    strcpy(p[i],word);
}


void free_dict(t_header **head)
{
    int i = 0;
    while (i < 100){        
        for (int m = head[i]->n_palavras -1; m >=0; m--){
            free (head[i]->array_pal[m]);
        }
        if (head[i]->n_palavras != 0){
            free(head[i]->array_pal);
        }
        free(head[i]);
        i++;
    }
    free(head);
}

/******************************************************************************
 * dict_aloc ()
 *
 * Arguments: FILE pointer
 * Returns: none
 * Side-Effects: initializes de structers with the number of word information
 *
 * Description: alocates memory for the tabel with the list header the (index + 1)  of the table tells the size the words in that list 
 *****************************************************************************/

t_header **dict_aloc (FILE * fp)
{   

    int size_word=0, i=0, count=0;
    char pal[MAX_STR];
    t_header **head;

    pal[0]='\0';    // initialization of pal


    head = (t_header**) malloc (100 * sizeof(t_header*));  //Assumir que não há palavras com mais de 100 letras
    if (head == NULL){
        exit(0);
    }
    for (i=0; i<100;i++){
        head[i]= (t_header*) malloc (sizeof(t_header));
        if (head[i] == NULL)
            exit(0);
        head[i]->n_palavras = 0;   // inicializar o valor da cabeça de lista com o valor 0 uma vez que ainda não está lá nenhuma palavra guardada
    }

    while (fscanf (fp, "%s", pal) == 1){
        count++;
        i = strlen(pal);
        head[i-1]->n_palavras ++;
        if (size_word < i){
            size_word = i;
        }
    }
    if (count == 0){
        for (i = 0; i < 100; i++)
        {
            free(head[i]);
        }
        free (head);
        return NULL;  
    }
    AlocateWords(size_word, &(*head));

    /* Segunda parte, copiar as palavras*/
    rewind (fp); 

    while (fscanf (fp, "%s", pal) == 1){
        i = strlen(pal) - 1;
        InsertWord(pal, head[i]->array_pal, head[i]->n_palavras); // Função para inserir palavras na tabela de palavras
        head[i]->n_palavras++;
    }

return head;
}
