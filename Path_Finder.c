/* Path_Finder*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"
#include "grafo.h"
#include "Path_Finder.h"

#define P (wt[v] + ((Node*)(t->this))->wt)
#define maxWT 100000000

struct _elem{
    int v;
    int weight;
};


void Path_Finder(Graph *G, int s, int e, int st[], int wt[])
{
	int v, w; 
	LinkedList *t;
	elem *fakeElem;
	Heap *H;

	fakeElem = (elem*)malloc(sizeof(elem)* (G->V));
	if (fakeElem == NULL)
		exit(0);
	for (v=0;v<G->V;v++)
		fakeElem[v].v = v;
		fakeElem[v].weight = maxWT


	H = NewHeap(G->V, lessWeight);
	st = (int*)malloc(sizeof(int)*(G->V));		/*informação de vertices já visitados e vindos de onde*/
	wt = (int*)malloc(sizeof(int)*(G->V));	
	for (v = 0; v < G->V; v++){					/*Inicializar os vetores st e wt*/
		st[v] = -1;
		wt[v] = maxWT;
		Insert(H, (Item)&fakeElem[v]);
	}
	wt[s] = 0;
	Modify(H, s, (Item)&fakeElem[s]);
	while ((!isemptyHeap(H))||(v != e)){
		v = ((elem*)RemoveMax(H))->v;
		if (wt[v] != maxWT){
			for (t = G->adj[v]; t != NULL; t = t->next){
				if (wt[w = ((Node *)(t->this))->v] > P){
					wt[w] = P;
					fakeElem[w].weight = P;
					Modify(H, w, (Item)&fakeElem[w]);
					st[w] = v;
				}
			}
		}			
	}
	freeHeap(H);
}


void Print_Path(int s, int e, int st[], int wt[], char **arr_pal, FILE *fpOut)
{
	LinkedList *p, *aux;
	int i;

	if (st[e] == -1 ){
		fake_problem(arr_pal[s],arr_pal[e], fpOut);
	}

	p = initLinkedList();
	p = insertUnsortedLinkedList(p, (Item)e);
	i = e;

	while (st[i] != s){
		p = insertUnsortedLinkedList(p, (Item) st[i]);
		i = st[i];
	}
	fprintf(fpOut,"%s %d\n", arr_pal[(int)(p->this)], wt[e]);
	printf("%s %d\n", arr_pal[(int)(p->this)], wt[e]);
	aux = p;
	while (getNextNodeLinkedList(aux)!= NULL){
		aux = getNextNodeLinkedList(aux);
		fprintf(fpOut, "%s\n", arr_pal[(int)(aux->this)] );
		printf("%s\n", arr_pal[(int)(aux->this)]);
	}


	for(aux = p; aux != NULL; p = aux)	/*free the path list*/
    {
        aux = aux->next; 
        free(p);                 
    }



}


int lessWeight (Item t1, Item t2)
{

	if (((elem *)t1)->weight < ((elem *)t2)->weight)
		return 1 ;
	return 0;


}