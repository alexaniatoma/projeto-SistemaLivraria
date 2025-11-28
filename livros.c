#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "livros.h"

void garantirEspacoLivros(struct livro **livros, int *capacidade, int total) {
	if(total >= *capacidade) {
		int novaCapacidade = (*capacidade == 0)? 10 : (*capacidade * 2);
		
		*livros = realloc(*livros, novaCapacidade * sizeof(struct livro));
		*capacidade = novaCapacidade;
	}
}


void cadastrarLivro(struct livro **livros, int *total, int *capacidade) {
	garantirEspacoLivros(livros, capacidade, *total);	

	
	int i = *total;
	
	printf("\n--- CADASTRO DE LIVRO  ---\n");

	printf("Digite o código do livro: ");
	scanf("%d", &(*livros)[i].codigo);
	getchar();

	printf("Digite o título do livro: ");
	fgets((*livros)[i].titulo, 100, stdin);
	(*livros)[i].titulo[strcspn((*livros)[i].titulo, "\n")] = 0;
	
	printf("Digite o nome do autor do livro: ");
	fgets((*livros)[i].autor, 80, stdin);
	(*livros)[i].autor[strcspn((*livros)[i].autor, "\n")] = 0;
	
	printf("Digite o nome da editora: ");
	fgets((*livros)[i].editora, 80, stdin);
	(*livros)[i].editora[strcspn((*livros)[i].editora, "\n")] = 0;
	
	printf("Digite o ano de publicação: ");
	scanf("%d", &(*livros)[i].anoPublicacao);
	
	printf("Digite a quantidade de exemplares: ");
	scanf("%d", &(*livros)[i].qtdExemplares);
	
	printf("Status (1 = disponível, 0 indisponível): ");
	scanf("%d", &(*livros)[i].status);
	
	(*total)++;
	
	printf("\nLivro cadastrado com sucesso!\n");

	
}

void listarLivros(struct livro *cadastros, int total) {
	int i;
	
	if(total == 0) {
		printf("\nNenhum livro cadastrado ainda.\n");
		
	}
	
	printf("\n--- LISTA DE LIVROS CADASTRADOS ---\n");
	for(i = 0; i < total; i++) {
		printf("\nLivro: %d\n", i + 1);
		printf("Código: %d\n", cadastros[i].codigo);
		printf("Título: %s\n", cadastros[i].titulo);
		printf("Autor: %s\n", cadastros[i].autor);
		printf("Editora: %s\n" , cadastros[i].editora);
		printf("Ano de publicação: %d\n", cadastros[i].anoPublicacao);
		printf("Quantidade de exemplares: %d\n", cadastros[i].qtdExemplares);
		printf("Status: %s\n", cadastros[i].status == 1 ? "Disponível" : "Indisponível");
	}	
}

void pesquisarLivro(struct livro *cadastros, int total) {
	
	int opcao;
	int i;
	char termo[100];
	int codigo;
	int encontrado = 0;
	
	printf("\n--- PESQUISAR LIVROS ---\n");
	printf("1 - Pesquisar por código\n");
	printf("2 - Pesquisar por título\n");
	printf("3 - Pesquisar por autor\n");
	printf("Digite a opção desejada: ");
	scanf("%d", &opcao);
	getchar();
	
	switch(opcao) {
		case 1:
			printf("Digite o código do livro: ");
			scanf("%d", &codigo);
			getchar();
			
			for(i = 0; i < total; i++) {
				if(cadastros[i].codigo == codigo) {
					printf("\nLivro encontrado: %d\n", i + 1);
					printf("Código: %d\n", cadastros[i].codigo);
					printf("Título: %s\n", cadastros[i].titulo);
					printf("Autor: %s\n", cadastros[i].autor);
					printf("Editora: %s\n" , cadastros[i].editora);
					printf("Ano de publicação: %d\n", cadastros[i].anoPublicacao);
					printf("Quantidade de exemplares: %d\n", cadastros[i].qtdExemplares);
					printf("Status: %s\n", cadastros[i].status == 1 ? "Disponível" : "Indisponível");
					encontrado = 1;
					break;					
				}
			}
			
		if(!encontrado) {
			printf("\nNenhum livro encontrado com esse código.\n");
		}
		break;
		
		case 2:
			printf("Digite o título do livro: ");
			fgets(termo, 100, stdin);
			termo[strcspn(termo, "\n")] = '\0';
			
			printf("\n--- RESULTADOS ---\n");
			for(i = 0; i < total; i++) {
				if(strstr(cadastros[i].titulo, termo) != NULL) {
					printf("Código: %d\n", cadastros[i].codigo);
					printf("Título: %s\n", cadastros[i].titulo);
					printf("Autor: %s\n", cadastros[i].autor);
					printf("Editora: %s" , cadastros[i].editora);
					printf("Ano de publicação: %d\n", cadastros[i].anoPublicacao);
					printf("Quantidade de exemplares: %d\n", cadastros[i].qtdExemplares);
					printf("Status: %s\n", cadastros[i].status == 1 ? "Disponível" : "Indisponível");
					encontrado = 1;
					break;					
				}
			}
			
		if(!encontrado) {
			printf("\nNenhum livro encontrado com esse título.\n");
		}
		break;
		
		case 3:
			printf("Digite o nome do autor: ");
			fgets(termo, 100, stdin);
			termo[strcspn(termo, "\n")] = '\0';
			
			printf("\n--- RESULTADOS ---\n");
			for(i = 0; i < total; i++) {
				if(strstr(cadastros[i].autor, termo) != NULL) {
					printf("Código: %d\n", cadastros[i].codigo);
					printf("Título: %s\n", cadastros[i].titulo);
					printf("Autor: %s\n", cadastros[i].autor);
					printf("Editora: %s" , cadastros[i].editora);
					printf("Ano de publicação: %d\n", cadastros[i].anoPublicacao);
					printf("Quantidade de exemplares: %d\n", cadastros[i].qtdExemplares);
					printf("Status: %s\n", cadastros[i].status == 1 ? "Disponível" : "Indisponível");
					encontrado = 1;
					break;					
				}
			}
			
		if(!encontrado) {
			printf("\nNenhum livro encontrado com esse autor.\n");
		}
		break;
		
		default:
			printf("Opção inválida.\n");		
		
	}
	
}
