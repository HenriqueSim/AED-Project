/******************************************************************************
 * NAME
 *   main.c
 *
 * DESCRIPTION
 *   Main program for finding the fastest mutation between 2 words
 *
 * COMMENTS
 *   Code variant for distribution
 ******************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dict.h"
#include "operations.h"
#include "grafo.h"

O joao é gay;


int main(int argc, char *argv[])
{
	char *nome_stat; 
	FILE * fpDict;
	FILE * fpIn;
	FILE * fpOut;
	t_header **head;

	if (argc != 3){
		return 0;
	}

//verificação 
	if ((ver_nome_dict(argv[1]) == 0)||(ver_nome_prob(argv[2]) == 0))
		return 0;
	fpDict = fopen (argv[1],"r");
	if (fpDict == NULL)
		return 0;
	head = dict_aloc(fpDict);

	fclose (fpDict);

	fpIn = fopen (argv[2], "r");
	if (fpIn == NULL)
		return 0;

	nome_stat = (char*) malloc(sizeof(char) * (strlen(argv[2])+1 + 1));
	nome_stat[0]='\0';

	strcpy(nome_stat,argv[2]);
	nome_stat[strlen(nome_stat) - 1 - 4] = '\0';
	strcat ( nome_stat, ".paths");
	fpOut = fopen (nome_stat,"w");
	free(nome_stat);

	main_operations (fpIn, fpOut, head);
	fclose(fpIn);
	fclose(fpOut);
	if(head != NULL)
		free_dict(head);
	return 0;
}

