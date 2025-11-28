#ifndef USUARIOS_H
#define USUARIOS_H
#include "data.h"

struct usuario {
	int matricula;
	char nome[100];
	char curso[50];
	char telefone[15];
	struct Data dataCadastro;	
};

void cadastrarUsuario(struct usuario **usuarios, int *total, int *capacidade);
void pesquisarUsuario(struct usuario *cadastros, int total);	  

#endif
