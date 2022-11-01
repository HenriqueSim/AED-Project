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
#define maxWT 100000000

struct _elem{
    int v;
    int weight;
};

struct _path{
    int num;
};




void Path_Finder(Graph *G, int s, int e, int st[], int wt[])
{
	int v, w; 
	LinkedList *t;
	elem *fakeElem;
	Heap *H;

	fakeElem = (elem*)malloc(sizeof(elem)* (V_num(G)));
	if (fakeElem == NULL)
		exit(0);
	for (v=0;v<V_num(G);v++){
		fakeElem[v].v = v;
		fakeElem[v].weight = maxWT;
	}


	H = NewHeap(V_num(G), lessPrio);
	for (v = 0; v < V_num(G); v++){					/*Inicializar os vetores st e wt*/
		st[v] = -1;
		wt[v] = maxWT;
		Insert(H, (Item)&fakeElem[v]);
	}

	wt[s] = 0;
	fakeElem[s].weight = 0;
	printf("Made it all the way through num of vertices= %d\n", v);
	printf("NewValue of weight for index: %d\n",fakeElem[0].weight);
	Modify(H, s, (Item)&fakeElem[s]);
	printf("Even got through the first Modify, s= %d\n",s);
	printf("We want to land in vertice= %d\n", e);
	while ((!isemptyHeap(H))||(v != e)){
		v = ((elem*)RemoveMax(H))->v;
		printf("v = %d\n",v );
		if (wt[v] != maxWT){
			for (t = (LinkedList*)getAdjList(G,v); t != NULL; t = getNextNodeLinkedList(t)){
				if (wt[w = v_Node(getItemLinkedList(t))] > P){
					wt[w] = P;
					fakeElem[w].weight = P;
					Modify(H, w, (Item)&fakeElem[w]);
					st[w] = v;
				}
			}
		}			
	}
	FreeHeap(H);
}


void Print_Path(int s, int e, int st[], int wt[], char **arr_pal, FILE *fpOut)
{
	LinkedList *p, *aux;
	int i;
	path *E;

	if (st[e] == -1 ){
		fake_problem(arr_pal[s],arr_pal[e], fpOut);
	}
	p = initLinkedList();
	E = (path*)malloc(sizeof(path));
	E->num = e;
	p = insertUnsortedLinkedList(p, (Item)E);
	i = e;
	while (st[i] != s){
		E->num = st[i];
		p = insertUnsortedLinkedList(p, (Item)E);
		i = st[i];
	}
	i = ((path*)(getItemLinkedList(p)))->num;
	fprintf(fpOut,"%s %d\n", arr_pal[i], wt[e]);
	printf("%s %d\n", arr_pal[i], wt[e]);
	aux = p;
	while (getNextNodeLinkedList(aux)!= NULL){
		aux = getNextNodeLinkedList(aux);
		i = ((path*)(getItemLinkedList(aux)))->num;
		fprintf(fpOut, "%s\n", arr_pal[i] );
		printf("%s\n", arr_pal[i]);
	}


	for(aux = p; aux != NULL; p = aux)	/*free the path list*/
    {
        aux = getNextNodeLinkedList(aux);; 
        freeLinkedList(p, free);                 
    }
    free(E);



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