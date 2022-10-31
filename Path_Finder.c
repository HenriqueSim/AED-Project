/* Path_Finder*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"

#define P (wt[v] + ((Node*)(t->this))->wt)
#define mawxWT 100000000

struct _elem{
    int v;
};

void Path_Finder(Graph *G, int s, int e)
{
	int v, w; 
	LinkedList *t, *elem;
	int *st,*wt;
	Heap *H;

	H = NewHeap(G->V, less);
	st = (int*)malloc(sizeof(int)*(G->V));
	wt = (int*)malloc(sizeof(int)*(G->V));	
	for (v = 0; v < G->V; v++){
		st[v] = -1;
		wt[v] = maxWT;
		Insert(H, );
	}
	wt[s] = 0;
	Modify(H, s, );
	while (!isemptyHeap(H))||(v != e){
		if (wt[v = RemoveMax(H)] != maxWT){
			for (t = G->adj[v]; t != NULL; t = t->next){
				if (wt[w = ((Node *)(t->this))->v] > P){
					wt[w] = P;
					Modify(w);
					st[w] = v;
				}
			}
		}
	}
	Print_Path(st,wt);
	free (st);
	free(wt);
}


void Print_Path(int st[], int wt[], char **head)
{



}


int lessWeight (Item t1, Item t2)
{

	if (((Node *)t1)->wt < ((Node *)t2)->wt)
		return 1 ;
	return 0;


}