#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "livros.h"
#include "usuarios.h"
#include "emprestimo.h"

//função salvar
void salvarLivros(struct livro *lista, int total);
void salvarUsuarios(struct usuario *lista, int total);
void salvarEmprestimos(struct emprestimo *lista, int total);

//função carregar
void carregarLivros(struct livro **lista, int *total, int *capacidade);
void carregarUsuarios(struct usuario **lista, int *total, int *capacidade);
void carregarEmprestimos(struct emprestimo **lista, int *total, int *capacidade);

//backup automático
void backupAutomatico();

#endif
