/* Path_Finder*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"

#define P (wt[v] + t->wt)
#define mawxWT 1000






int lessWeight (Item t1, Item t2)
{

	if (((Node *)t1)->wt < ((Node *)t2)->wt)
		return 1 ;
	return 0;


}









void Path_Finder(Graph *G, int s, int st[], double wt[], int wrd_sz)
{
	int v, w; 
	LinkedList *t;
	Heap *H;
	H = NewHeap(G->V, less);
	for (v = 0; v < G->V; v++){
		st[v] = -1;
		wt[v] = maxWT;
		Insert(H, G->adj[wrd_sz]);
	}
	wt[s] = 0.0;
	Modify(H, s, );
	while (!isemptyHeap(H)){
		if (wt[v = RemoveMax(H)] != maxWT){
			for (t = G->adj[v]; t != NULL; t = t->next){
				if (wt[w = t->v] > P){
					wt[w] = P;
					Modify(w);
					st[w] = v;
				}
			}
		}
	}
}