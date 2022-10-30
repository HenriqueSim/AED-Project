/******************************************************************************
 * NAME
 *   operations.c
 *
 * DESCRIPTION
 *   Program that reads the problems from the file ".pals" and calculate the solution.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"




int ver_nome_prob (char *nome_prob)
{
    int i=0, m=0;
    char reff[] = {".pals"};

    i = strlen(nome_prob) - 1;
    for (m = 4; m >= 0 ; m-- , i--)
    {
        if (nome_prob[i] != reff[m])
            return 0;
    }
    return 1;
}



void problem_1 (char* word1, FILE *fp, t_header **head)
{
    int i=0;
    i = strlen (word1)-1;
    fprintf(fp, "%s %d\n", word1, head[i]->n_palavras);
}

void problem_2 (char *word1, char *word2, int word_positions[], FILE*fp)
{
    fprintf(fp, "%s %d\n", word1, word_positions[0]);
    fprintf(fp, "%s %d\n", word2, word_positions[1]);
}


void fake_problem(char *word1,char *word2,int mode, FILE *fp)
{
    fprintf(fp, "%s %s %d\n", word1, word2, mode);
    return;
}

static int cmpstringp(const void *p1, const void *p2)
{
           return strcmp(* (char * const *) p1, * (char * const *) p2);
}



void main_operations(FILE *fpIn, FILE *fpOut, t_header **head)
{   
    
    char word1[100], word2[100];
    int mode=0, i=0, word_positions[2], f_prob = 0;
    int *q_cmp_done;
    Graph **G;

    G_arr = (Graph **) malloc(sizeof(Graph) * 100);
    
    word1[0]='\0';
    word2[0]='\0';

    q_cmp_done = (int*)malloc(sizeof(int)*100);

    for (i=0;i<100;i++)
        q_cmp_done[i]= 0;

    if (head == NULL){
        f_prob = 1; }

        while(fscanf(fpIn,"%s %s %d",word1,word2,&mode) == 3 ){
            if (f_prob == 1) 
                fake_problem(word1, word2, mode, fpOut);
            else{
                i=strlen(word1) - 1;
                if (q_cmp_done[i] == 0){                //Se ainda não foi ordenado temos de ordenar
                    qsort(head[i]->array_pal, head[i]->n_palavras, sizeof(char *), cmpstringp);
                    q_cmp_done[i]=1;
                }
                word_positions[0] = belong_dict(head[i]->array_pal, word1, 0, head[i]->n_palavras -1); //verificar se pertence ao dicionário, se sim guardar posições
                word_positions[1] = belong_dict(head[i]->array_pal, word2, 0, head[i]->n_palavras -1);
                if ((word_positions[0] == -1 )||( word_positions[1] == -1))
                    fake_problem(word1, word2, mode, fpOut);
                else{
                    main_Graph(i+1, head[i], mode, last_cost, word_positions, G);
                }
            }
        fprintf(fpOut, "\n");
        }
    free (q_cmp_done);
    for(i=0;i<100;i++){
        if(G[i] != NULL)
            GRAPHfree(G[i]);
    }
return;
}


