/* Graph*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"
#include "Path_Finder.h"
#include "Item.h"
#include "grafo.h"

struct _Graph{
    int V;
    LinkedList **adj;
};

struct _Node{
    int v;
    int wt;
};



int cost(char *word1,char *word2, int wrd_sz)
{
	int count=0;
	for(int i=0; i<wrd_sz; i++){
		if(word1[i] != word2[i])
			count ++;
	}
	return count*count;
}
	
Graph *GRAPHinit(int V)
{
	int v;
	Graph *G = (Graph*) malloc(sizeof(struct graph));
	G->V = V;
	G->adj = (LinkedList **) malloc(V * sizeof(LinkedList*));
	for (v = 0; v < V; v++)
		G->adj[v] = initLinkedList();
	return G;
}


void GRAPHinsertE(Graph *G, Node *n1, Node *n2)
{
	int v1 = n1->v, v2 = n2->v;
	G->adj[v1] = insertUnsortedLinkedList(G->adj[v1], (Item)n2);
	G->adj[v2] = insertUnsortedLinkedList(G->adj[v2], (Item)n1);
	G->E++;
}

void GRAPHfree(Graph *G)
{
	int V;
	V = G->V;
	for (v = 0; v < V; v++)
		freeLinkedList(G->adj[v], free);
	free (G);

}


void verCreation(int n_words, int max_cost, int wrd_sz, char **arr_pal, int last_cost, Graph *G)
{
	Node *n1, *n2;
	if (last_cost[wrd_sz- 1] == 0)
		G = GRAPHinit(n_words);
	for(i=0;i<n_words - 1;i++){
		for(j=i+1;j<n_words;j++){
			if (((wt = cost(arr_pal[i], arr_pal[j],wrd_sz)) <= max_cost) && (cost>last_cost)){
				n1->v = i;
				n2->v = j;
				n1->wt = wt;
				n2->wt = wt; 
				GRAPHinsertE(Graph *G, Node *n1, Node *n2);
			}
		}
	} 
	return;
}

/*Creating Graph*/

void main_Graph(int wrd_sz,  t_header *arr_head, int max_cost, int last_cost, Graph *G)
{
	verCreation(arr_head->n_palavras, max_cost, wrd_sz, arr_head->array_pal, last_cost, G);
	return;
}








/*Searching in Graph*/