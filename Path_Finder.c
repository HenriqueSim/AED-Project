/* Path_Finder*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "LinkedList.h"
#include "grafo.h"
#include "Path_Finder.h"
#include "heap.h"
#include "Item.h"

#define P (wt[v] + wt_Node(getItemLinkedList(t)))
#define P2 (wt[v] + cost (head->array_pal[v],head->array_pal[i]))
#define maxWT 100000000

struct _elem{
    int v;
    int weight;
    int index;
};

struct _path{
    int num;
};




void Path_Finder(Graph *G, int s, int e, int st[], int wt[], int max_cost)
{
	int v, w, v_num; 
	LinkedList *t;
	elem *fakeElem;
	Heap *H;

	fakeElem = (elem*)malloc(sizeof(elem)* (V_num(G)));
	if (fakeElem == NULL)
		exit(0);
	for (v=0;v<V_num(G);v++){
		fakeElem[v].v = v;
		fakeElem[v].index = v;
		fakeElem[v].weight = maxWT;
	}


	H = NewHeap(V_num(G), lessPrio, swap_Items);
	v_num = V_num(G);
	for (v = 0; v < v_num; v++){					/*Inicializar os vetores st e wt*/
		st[v] = -1;
		wt[v] = maxWT;
		Insert(H, (Item)&fakeElem[v]);
	}

	wt[s] = 0;
	fakeElem[s].weight = 0;
	Modify(H, s, (Item)&fakeElem[s]);
	//printf("Starting in vertice: %d\n",s );
	//printf("Ending in vertice: %d\n",e );
	while ((v != e) && (!isemptyHeap(H))){
		v = ((elem*)RemoveMax(H))->v;
		//printf ("v = %d\n",v);
		if (wt[v] != maxWT){
			for (t = (LinkedList*)getAdjList(G,v); t != NULL; t = getNextNodeLinkedList(t)){
				if ((wt_Node(getItemLinkedList(t))) <=  max_cost){
					if (wt[w = v_Node(getItemLinkedList(t))] > P){
						//printf("w = %d\n",w );
						//printf("index = %d\n", fakeElem[w].index);
						wt[w] = P;
						fakeElem[w].weight = P;
						st[w] = v;
						Modify(H, fakeElem[w].index, (Item)&fakeElem[w]);
					}
				}
			}
		}		
	}
	FreeHeap(H);
	free (fakeElem);
}

	


void print_aux( int i, int s, int st[], char **arr_pal, FILE *fpOut)
{
	if (st[i] != s)
		print_aux(st[i], s, st, arr_pal, fpOut);

	fprintf(fpOut, "%s\n", arr_pal[i] );
}


void Print_Path( int s, int e, int st[], int wt, char **arr_pal, FILE *fpOut)
{
	int i;

	if (st[e] == -1 ){
		fake_problem(arr_pal[s],arr_pal[e], fpOut);
	}
	else{
		i=e;
		while (st[i] != -1){
			i = st[i];
		}
			fprintf(fpOut, "%s %d\n", arr_pal[i], wt );
		i = e;
		print_aux( i, s, st, arr_pal, fpOut);
	}
		
}


void swap_Items (Item *t1, Item *t2, int id1, int id2)
{
	Item aux;
	aux = *t1;
	((elem *)*t1)->index = id2;
	((elem *)*t2)->index = id1;
	*t1 = *t2;
	*t2 = aux;

	/*t = t1;
    t1 = t2;
    t2 = t;
    k = j; */ 
return;
}

int lessPrio (Item t1, Item t2)				//Tricky function, if i > j means it has less prio
{
	int i,j;
	i = ((elem *)t1)->weight;
	j = ((elem *)t2)->weight;

	if (i > j)
		return 1 ;
	return 0;
}