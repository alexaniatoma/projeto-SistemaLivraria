#ifndef LIVROS_H
#define LIVROS_H

struct livro {
	int codigo;
	char titulo[100];
	char autor[80];
	char editora[50];
	int anoPublicacao;
	int qtdExemplares;
	int status; 
};

void cadastrarLivro(struct livro **livros, int *total, int *capacidade);
void listarLivros(struct livro *cadastros, int total);
void pesquisarLivro(struct livro *cadastros, int total);

#endif
