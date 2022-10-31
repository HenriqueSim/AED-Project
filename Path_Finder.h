/******************************************************************************
 * NAME
 *   Path_Finder
 *
 ******************************************************************************/


#ifndef _PATHFINDER_H
#define _PATHFINDER_H

#include "grafo.h"

/* ex-utils */


/* Types of structures*/
typedef struct _elem elem;
typedef struct _Graph Graph;

/* Funtion Headers fo grafo file*/
void Path_Finder(Graph *G, int s, int e, int st[], int wt[]);
void Print_Path(int s, int e, int st[], int wt[], char **arr_pal, FILE *fpOut);
int lessWeight (Item t1, Item t2);

#endif
