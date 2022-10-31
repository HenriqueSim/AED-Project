/******************************************************************************
 * NAME
 *   grafo.h
 *
 ******************************************************************************/


#ifndef _GRAFO_H
#define _GRAFO_H

/* ex-utils */

/* Types of structures*/
typedef struct _Graph Graph;
typedef struct _Node Node;


/* Funtion Headers fo grafo file*/

void verCreation(int n_words, int max_cost, int wrd_sz, char **arr_pal, int last_cost, Graph *G);
void GRAPHfree(Graph *G);
void GRAPHinsertE(Graph *G, Node *n1, Node *n2);
Graph *GRAPHinit(int V);
int cost(char *word1,char *word2, int wrd_sz);
void main_Graph(int wrd_sz,  t_header *arr_head, int max_cost, int last_cost, Graph *G);

#endif