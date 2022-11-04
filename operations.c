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
#include "grafo.h"
#include "Item.h"
#include "Path_Finder.h"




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

void fake_problem(char *word1,char *word2, FILE *fp)
{
    fprintf(fp, "%s -1 \n%s\n", word1, word2);

    return;
}

/*void zen_problem(t_header *head, int word_positions[], int mode, FILE *fpOut)
{
    int v;
    int *st,*wt;
    v = head->n_palavras;
    st = (int*)malloc(sizeof(int)*v);
    wt = (int*)malloc(sizeof(int)*v);
    Path_Finder_Dict(head, word_positions[0], word_positions[1], st, wt, mode);
    Print_Path (word_positions[0], word_positions[1], st, wt[word_positions[1]], head->array_pal, fpOut);
    free (st);
    free(wt);

    return;
}
 */

void O_problem(char *word1,char *word2, FILE *fp)
{
    fprintf(fp, "%s 0 \n%s\n", word1, word2);

    return;
}

void One_problem(char *word1,char *word2, FILE *fp)
{
    fprintf(fp, "%s 1 \n%s\n", word1, word2);

    return;
}

static int cmpstringp(const void *p1, const void *p2)
{
           return strcmp(* (char * const *) p1, * (char * const *) p2);
}



void main_operations(FILE *fpIn, FILE *fpOut, t_header **head)
{   
    
    char word1[100], word2[100];
    int mode=0, i=0, word_positions[2], f_prob = 0, v, md;
    int *last_cost;
    int *st,*wt;
    Graph **G;

    G = (Graph **) malloc(sizeof(Graph*) * 100);

    
    word1[0]='\0';
    word2[0]='\0';

    last_cost = (int*)malloc(sizeof(int)*100);

    for (i=0;i<100;i++)
        last_cost[i]= -1;

    if (head == NULL){
        f_prob = 1; }

    while(fscanf(fpIn,"%s %s %d",word1,word2,&mode) == 3 ){
        if ((f_prob == 1) || (mode < 1) || (strlen(word1) != strlen (word2)));
        else{
            i=strlen(word1) - 1;
            if (last_cost[i] == -1){                //Se ainda não foi ordenado temos de ordenar
                qsort(head[i]->array_pal, head[i]->n_palavras, sizeof(char *), cmpstringp);
                last_cost[i]=0;
            }
            if ((word_positions[0] = belong_dict(head[i]->array_pal, word1, 0, head[i]->n_palavras -1)) == -1);

            else if ((word_positions[1] = belong_dict(head[i]->array_pal, word2, 0, head[i]->n_palavras -1)) == -1);

            else{
                md = cost(word1,word2,i+1,mode);
                if (md > 1){
                    if ((md < mode) && (md >= last_cost[i]))
                        last_cost[i] = md;
                    else if (mode > last_cost[i])
                        last_cost[i] = mode;
                }
            }
        }
    }
    for (i=0;i<100;i++){
        if (last_cost[i] > 0){
            G[i] = main_Graph(i+1, head[i], last_cost[i], G[i]);
            //printf("last_cost[%d] = %d\n", i, last_cost[i]);
        }
    }
    rewind(fpIn);
    while(fscanf(fpIn,"%s %s %d",word1,word2,&mode) == 3 ){
        if ((f_prob == 1) || (mode < 1) || (strlen(word1) != strlen (word2)))
            fake_problem(word1, word2, fpOut);
        else{
            i=strlen(word1) - 1;
            /*if (last_cost[i] == -1){                //Se ainda não foi ordenado temos de ordenar
                qsort(head[i]->array_pal, head[i]->n_palavras, sizeof(char *), cmpstringp);
                last_cost[i]=0;
            } */
            if ((word_positions[0] = belong_dict(head[i]->array_pal, word1, 0, head[i]->n_palavras -1)) == -1) //verificar se pertence ao dicionário, se sim guardar posições
                fake_problem(word1, word2, fpOut);
            else if ((word_positions[1] = belong_dict(head[i]->array_pal, word2, 0, head[i]->n_palavras -1)) == -1)
                fake_problem(word1, word2, fpOut);
            else{
                mode = mode * mode;
                //G[i] = main_Graph(i+1, head[i], last_cost[i], last_cost[i], G[i]);
                //last_cost[i] = mode;
                if (last_cost[i] > 0){
                    if (strcmp(word1,word2) == 0)
                        O_problem(word1, word2, fpOut);
                    else{
                        v = V_num(G[i]);
                        st = (int*)malloc(sizeof(int)*v);
                        wt = (int*)malloc(sizeof(int)*v);
                        Path_Finder(G[i], word_positions[0], word_positions[1], st, wt, mode);
                        Print_Path (word_positions[0], word_positions[1], st, wt[word_positions[1]], head[i]->array_pal, fpOut);
                        free (st);
                        free(wt);
                    }
                }
                else if (strcmp(word1,word2) == 0)
                    O_problem(word1, word2, fpOut);
                else
                    One_problem(word1, word2, fpOut); 
            }
        }
    fprintf(fpOut, "\n");
    }
    
    for(i=0;i<100;i++){
        if(last_cost[i] > 0)
            GRAPHfree(G[i]);
    }
    free (G);
    free (last_cost);
return;
}


