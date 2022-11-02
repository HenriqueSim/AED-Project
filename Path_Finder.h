/******************************************************************************
 * NAME
 *   Path_Finder
 *
 ******************************************************************************/


#ifndef _PATHFINDER_H
#define _PATHFINDER_H

/* ex-utils */
#include "grafo.h"
#include "Item.h"

/* Types of structures*/
typedef struct _elem elem;
typedef struct _path path;


/* Funtion Headers fo grafo file*/
void Path_Finder(Graph *G, int s, int e, int st[], int wt[], int max_cost);
void Print_Path(int s, int e, int st[], int wt, char **arr_pal, FILE *fpOut);
int lessPrio (Item t1, Item t2);
void swap_Items (Item *t1, Item *t2,int id1, int id2);

#endif
