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

int V_num(Graph *G)
{
	return G->V;
}

int v_Node(Item node)
{
	return ((Node*)node)->v;
}

int wt_Node(Item node)
{
	return ((Node*)node)->wt;
}

	
Graph *GRAPHinit(int V)
{
	int v;
	Graph *G = (Graph*) malloc(sizeof(Graph));
	G->V = V;
	G->adj = (LinkedList **) malloc(V * sizeof(LinkedList*));
	for (v = 0; v < V; v++)
		G->adj[v] = initLinkedList();
	return G;
}



void GRAPHinsertE(Graph *G, Node *n1, Node *n2)
{
	int v1 = n1->v, v2 = n2->v;
	//if (v1 == 1476)
		//printf("We still got here\n" );
	G->adj[v1] = insertUnsortedLinkedList(G->adj[v1], (Item)n2);
	G->adj[v2] = insertUnsortedLinkedList(G->adj[v2], (Item)n1);
}

void GRAPHfree(Graph *G)
{
	int V,v;
	V = G->V;
	for (v = 0; v < V; v++)
		freeLinkedList(G->adj[v], free);
	free(G->adj);
	free (G);

}


Graph *verCreation(int n_words, int max_cost, int wrd_sz, char **arr_pal, int last_cost, Graph *G)
{
	Node *n1, *n2;
	int i,j,wt;
	if (last_cost == 0){
		G = GRAPHinit(n_words);
	}
	if (max_cost <= last_cost)
		return G;
	for(i=0;i<n_words - 1;i++){
		for(j=i+1;j<n_words;j++){
			wt = cost(arr_pal[i], arr_pal[j],wrd_sz);
			if (((wt) <= max_cost) && (wt > last_cost)){
				n1 = (Node*)malloc(sizeof(Node));
				n2 = (Node*)malloc(sizeof(Node));
				n1->v = i;
				n2->v = j;
				n1->wt = wt;
				n2->wt = wt;
				GRAPHinsertE(G, n1, n2);
			}
		}
		
		//printf("Numb Words%d\n", n_words-i );
	}
	return G;
}

/*Creating Graph*/

Graph *main_Graph(int wrd_sz,  t_header *arr_head, int max_cost, int last_cost, Graph *G)
{
	G = verCreation(arr_head->n_palavras, max_cost, wrd_sz, arr_head->array_pal, last_cost, G);
	return G;
} 

void *getAdjList(Graph *G, int idx)
{
    return G->adj[idx];
}









/*Searching in Graph*/