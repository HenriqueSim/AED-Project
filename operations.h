/******************************************************************************
 * NAME
 *   operations.h
 *
 ******************************************************************************/


#ifndef _OPERATIONS_H
#define _OPERATIONS_H

/* ex-utils */


/* Funtion Headers fo dict file*/
int ver_nome_prob (char *nome_prob);
void fake_problem(char *word1,char *word2, FILE *fp);
void main_operations(FILE *fpIn, FILE *fpOut, t_header **head);



#endif



