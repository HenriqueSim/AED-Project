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
void problem1(char *word1, FILE *fp, t_header **head);
void problem_2 (char *word1, char *word2, int word_positions[], FILE*fp);
void fake_problem(char *word1,char *word2,int mode, FILE *fp);
void main_operations(FILE *fpIn, FILE *fpOut, t_header **head);



#endif



