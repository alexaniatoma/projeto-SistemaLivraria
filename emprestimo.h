#ifndef EMPRESTIMOS_H
#define EMPRESTIMOS_H
#include "data.h"
#include "livros.h"
#include "usuarios.h"

#define EMPRESTIMO_ATIVO 1
#define EMPRESTIMO_DEVOLVIDO 0

struct emprestimo {
	int codigoEmprestimo;
	int matriculaUsuario;
	int codigoLivro;
	struct Data dataEmprestimo;
	struct Data dataDevolucao;
	struct Data dataPrevista;
	
	int status;	//1 = ativo, 0 = devolvido;
	
};

void cadastrarEmprestimo(struct emprestimo **lista, int *total, int *capacidade);
void devolverEmprestimo(struct emprestimo *lista, int total);
void listarEmprestimosAtivos(struct emprestimo *lista, int total);
void renovarEmprestimo(struct emprestimo *lista, int total);
void relatorioLivrosMaisEmprestados(struct emprestimo *emprestimos, int totalEmprestimo, struct livro *livros, int totalLivros);
void relatorioUsuariosComAtraso(struct emprestimo *emprestimos, int totalEmp, struct usuario *usuarios, int totalUsuarios);

#endif
