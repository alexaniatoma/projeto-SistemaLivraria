#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "usuarios.h"
#include "data.h"

void garantirEspacoUsuarios(struct usuario **usuarios, int *capacidade, int total) {
	if(total >= *capacidade) {
		int novaCapacidade = (*capacidade == 0) ? 10 : (*capacidade * 2);
		
		*usuarios = realloc(*usuarios, novaCapacidade *sizeof(struct usuario));
		*capacidade = novaCapacidade;
	}
}

void cadastrarUsuario(struct usuario **usuarios, int *total, int *capacidade) {
	garantirEspacoUsuarios(usuarios, capacidade, *total);
	
	int i = *total;
	
	printf("Digite sua matricula: ");
	scanf("%d", &(*usuarios)[i].matricula);
	getchar();
	
	printf("Digite seu nome: ");
	fgets((*usuarios)[i].nome, 100, stdin);
	(*usuarios)[i].nome[strcspn((*usuarios)[i].nome, "\n")] = 0; 
	
	printf("Digite o curso: ");
	fgets((*usuarios)[i].curso, 50, stdin);
	(*usuarios)[i].curso[strcspn((*usuarios)[i].curso, "\n")] = 0;
	
	printf("Digite o numero do seu telefone/celular: ");
	fgets((*usuarios)[i].telefone, 15, stdin);
	(*usuarios)[i].telefone[strcspn((*usuarios)[i].telefone, "\n")] = 0;	

	(*usuarios)[i].dataCadastro = obterDataAtual();
	
	printf("\nUsuário cadastrado com sucesso em: %02d/%02d/%04d!\n",
	(*usuarios)[i].dataCadastro.dia,
	(*usuarios)[i].dataCadastro.mes,
	(*usuarios)[i].dataCadastro.ano);
	
	(*total)++;		

		
}

void pesquisarUsuario(struct usuario *cadastros, int total) {
	
	int opcao;
	int i;
	char termo[100];
	int matricula;
	int encontrado = 0;
	
	printf("\n--- PESQUISAR USUÁRIOS ---\n");
	printf("1 - Pesquisar por matricula\n");
	printf("2 - Pesquisar por nome\n");
	scanf("%d", &opcao);
	getchar();
	
	switch(opcao) {
		case 1:
			printf("Digite a matricula do aluno: ");
			scanf("%d", &matricula);
			getchar();
			
			for(i = 0; i < total; i++) {
				if(cadastros[i].matricula == matricula) {
					printf("\n------------------------------------------\n");
					printf("\nUsuário encontrado: %d\n", i + 1);
					printf("Matricula: %d\n", cadastros[i].matricula);
					printf("Nome: %s\n", cadastros[i].nome);
					printf("Curso: %s\n", cadastros[i].curso);				
					printf("Telefone: %s\n", cadastros[i].telefone);
					printf("Data cadastro %02d/%02d/%04d!\n",
						cadastros[i].dataCadastro.dia,
						cadastros[i].dataCadastro.mes,
						cadastros[i].dataCadastro.ano);						
					encontrado = 1;
					break;					
				}
			}
			
		if(!encontrado) {
			printf("\nNenhum usuário encontrado com essa matrícula.\n");
		}
		break;
		
		case 2:
			printf("Digite o nome do usuário: ");
			fgets(termo, 100, stdin);
			termo[strcspn(termo, "\n")] = '\0';
			
			printf("\n--- RESULTADOS ---\n");
			for(i = 0; i < total; i++) {
				if(strstr(cadastros[i].nome, termo) != NULL) {
						printf("\nUsuário encontrado: %d\n", i + 1);
					printf("Matricula: %d\n", cadastros[i].matricula);
					printf("Nome: %s\n", cadastros[i].nome);
					printf("Curso: %s\n", cadastros[i].curso);				
					printf("Telefone: %s\n", cadastros[i].telefone);
					printf("Data cadastro %02d/%02d/%04d!\n",
						cadastros[i].dataCadastro.dia,
						cadastros[i].dataCadastro.mes,
						cadastros[i].dataCadastro.ano);		
					encontrado = 1;
					break;									
				}
			}
			
		if(!encontrado) {
			printf("\nNenhum livro encontrado com esse título.\n");
		}
		break;	
		
		default:
			printf("Opção inválida.\n");	
		
	}
	
}
