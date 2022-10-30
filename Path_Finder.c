/* Path_Finder*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"

#define P (wt[v] + t->wt)

void Path_Finder(Graph *G, int s, int st[], double wt[])
{
	int v, w; link *t;
	PQinit(G->V);
	for (v = 0; v < G->V; v++){
		st[v] = -1;
		wt[v] = maxWT;
		PQinsert(v);
	}
	wt[s] = 0.0;
	PQdec(s);
	while (!PQempty()){
		if (wt[v = PQdelmin()] != maxWT){
			for (t = G->adj[v]; t != NULL; t = t->next){
				if (wt[w = t->v] > P){
					wt[w] = P;
					PQdec(w);
					st[w] = v;
				}
			}
		}
	}
}