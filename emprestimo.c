#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "data.h"
#include "emprestimo.h"
#include "livros.h"
#include "usuarios.h"


void garantirEspacoEmprestimo(struct emprestimo **v, int *capacidade, int total) {
	if(total >= *capacidade) {
		int nova = (*capacidade == 0) ? 10 : (*capacidade *2);
		*v = realloc(*v, nova * sizeof(struct emprestimo));
		*capacidade = nova;
	}
}

void cadastrarEmprestimo(struct emprestimo **lista, int *total, int *capacidade) {
	garantirEspacoEmprestimo(lista, capacidade, *total);
	
	int i = *total;
	
	printf("Código do emprestimo: ");
	scanf("%d", &(*lista)[i].codigoEmprestimo);
	getchar();
	
	printf("Matricula do usuário: ");
	scanf("%d", &(*lista)[i].matriculaUsuario);
	getchar();
	
	printf("Código do livro: ");
	scanf("%d", &(*lista)[i].codigoLivro);
	getchar();
	
	(*lista)[i].dataEmprestimo = obterDataAtual();
	
	(*total)++;
	
	printf("\nEmprestimo registrado em %02d/%02d/%04d!\n",
	(*lista)[i].dataEmprestimo.dia,
	(*lista)[i].dataEmprestimo.mes,
	(*lista)[i].dataEmprestimo.ano);
	
	(*lista)[i].status = EMPRESTIMO_ATIVO;
	
	(*lista)[i].dataPrevista = adicionarDias((*lista)[i].dataEmprestimo, 7);
	printf("\nData prevista de devolução: %02d/%02d/%04d!\n",
	(*lista)[i].dataPrevista.dia, 
	(*lista)[i].dataPrevista.mes, 
	(*lista)[i].dataPrevista.ano); 
	
}

void devolverEmprestimo(struct emprestimo *lista, int total) {
	int codigo, i;
	int encontrado = 0;
	
	printf("\nDigite o código do emprestimo para devolução: ");
	scanf("%d", &codigo);
	getchar();
	
	for(i = 0 ; i < total; i++){
		if(lista[i].codigoEmprestimo == codigo &&
		lista[i].status == EMPRESTIMO_ATIVO) {
			
			encontrado = 1;
			
			lista[i].status = EMPRESTIMO_DEVOLVIDO;
			lista[i].dataDevolucao = obterDataAtual();
			
			printf("\n------------------------------------------\n");
			printf("\nDevolução registrada com sucesso!\n");
			printf("Código emprestimo: %d\n", lista[i].codigoEmprestimo);
			printf("Matricula: %d\n", lista[i].matriculaUsuario);
			printf("Código do livro: %d\n", lista[i].codigoLivro);
			
			printf("Data prevista: %02d/%02d/%04d!\n",
			lista[i].dataPrevista.dia,
			lista[i].dataPrevista.mes,
			lista[i].dataPrevista.ano);
			
			printf("Data de devolução real: %02d/%02d/%04d!\n",
			lista[i].dataDevolucao.dia, 
			lista[i].dataDevolucao.mes, 
			lista[i].dataDevolucao.ano); 
			
			break;		
		}
	}
	
	if(!encontrado) {
		printf("\nNenhum emprestimo ativo encontrado com esse código");
	}
}

void listarEmprestimosAtivos(struct emprestimo *lista, int total) {
	int i;
	int encontrou = 0;
	
	printf("\n--- LISTA DE EMPRESTIMOS ATIVOS ---");
	
	for(i = 0; i < total; i++) {
		if(lista[i].status == EMPRESTIMO_ATIVO) {
			
			encontrou = 1;
			
			printf("\n----------------------------------\n");
			printf("Código do emprestimo: %d\n", lista[i].codigoEmprestimo);
			printf("Matricula do usuário: %d\n", lista[i].matriculaUsuario);
			printf("Código do livro: %d\n", lista[i].codigoLivro);
			printf("Data do emprestimo: %02d/%02d/%04d!\n",
				lista[i].dataEmprestimo.dia,
				lista[i].dataEmprestimo.mes,
				lista[i].dataEmprestimo.ano);
			printf("Data prevista da devolução:  %02d/%02d/%04d!\n",
				lista[i].dataPrevista.dia,
				lista[i].dataPrevista.mes,
				lista[i].dataPrevista.ano);
			printf("Status: ATIVO\n");			
		}
	}
	if(!encontrou) {
		printf("\nNenhum emprestimo ativo encontrado.\n");
	}
}

void renovarEmprestimo(struct emprestimo *lista, int total) {
	int codigo;
	int i, encontrou = 0;
	
	printf("\nDigite o código do emprestimo para renovação: ");
	scanf("%d", &codigo);
	getchar();
	
	for(i = 0; i <total; i++) {
		if(lista[i].codigoEmprestimo == codigo &&
		lista[i].status == EMPRESTIMO_ATIVO) {
			encontrou = 1;
			
			printf("\n--- Renovação de Emprestimo ---\n");
			printf("Código: %d\n", lista[i].codigoEmprestimo);
			
			printf("Data prevista atual %02d/%02d/%04d\n",
				lista[i].dataPrevista.dia,
				lista[i].dataPrevista.mes,
				lista[i].dataPrevista.ano);
				
				lista[i].dataPrevista = adicionarDias(lista[i].dataPrevista, 7);
				
				printf("Nova data prevista - após renovação:  %02d/%02d/%04d\n",
                   lista[i].dataPrevista.dia,
                   lista[i].dataPrevista.mes,
                   lista[i].dataPrevista.ano);

            printf("\nRenovação concluída com sucesso!\n");
            
            break;
		}		
	}
	
	if(!encontrou) {
		printf("\nNenhum emprestimo ativo encontrado com esse código.\n");
	}
}

void relatorioLivrosMaisEmprestados(struct emprestimo *emprestimos, int totalEmprestimo, struct livro *livros, int totalLivros){
    if (totalEmprestimo == 0) {
        printf("\nNenhum empréstimo registrado ainda.\n");
        return;
    }

    int *count = calloc(totalLivros, sizeof(int));
    struct livro *copia = malloc(totalLivros * sizeof(struct livro));

    int i, j;
    //copiar livros
    for (i = 0; i < totalLivros; i++) {
        copia[i] = livros[i];
    }

    //contar empréstimos
    for (i = 0; i < totalEmprestimo; i++) {
        if (emprestimos[i].status == EMPRESTIMO_ATIVO ||
            emprestimos[i].status == EMPRESTIMO_DEVOLVIDO)
        {
            for (j = 0; j < totalLivros; j++) {
                if (copia[j].codigo == emprestimos[i].codigoLivro) {
                    count[j]++;
                    break;
                }
            }
        }
    }

    //ordenar baseado em count
    for (i = 0; i < totalLivros - 1; i++) {
        for (j = i + 1; j < totalLivros; j++) {
            if (count[j] > count[i]) {

                int tempC = count[i];
                count[i] = count[j];
                count[j] = tempC;

                struct livro tempL = copia[i];
                copia[i] = copia[j];
                copia[j] = tempL;
            }
        }
    }

    printf("\n--- RELATÓRIO: Livros Mais Emprestados ---\n");

    for (i = 0; i < totalLivros; i++) {
        if (count[i] > 0) {        	
            printf("\nLivro: %s", copia[i].titulo);
            printf("\nCódigo: %d", copia[i].codigo);
            printf("\nTotal de Empréstimos: %d\n", count[i]);
            printf("\n------------------------------------------\n");
        }
    }

    free(count);
    free(copia);
}

int compararDatas(struct Data a, struct Data b) {
    if (a.ano != b.ano) return a.ano - b.ano;
    if (a.mes != b.mes) return a.mes - b.mes;
    return a.dia - b.dia;
}

void relatorioUsuariosComAtraso(struct emprestimo *emprestimos, int totalEmp, struct usuario *usuarios, int totalUsuarios) {
    struct Data hoje = obterDataAtual();
    int i, j;
    int encontrou = 0;

    printf("\n--- RELATÓRIO: Usuários com Atrasos ---\n");

    for (i = 0; i < totalEmp; i++) {

        if (emprestimos[i].status == EMPRESTIMO_ATIVO &&
            compararDatas(hoje, emprestimos[i].dataPrevista) > 0)
        {
            encontrou = 1;

            // Buscar o usuário correspondente
            for (j = 0; j < totalUsuarios; j++) {
                if (usuarios[j].matricula == emprestimos[i].matriculaUsuario) {

                    printf("\n------------------------------------------\n");
                    printf("Usuário: %s\n", usuarios[j].nome);
                    printf("Matrícula: %d\n", usuarios[j].matricula);
                    printf("Telefone: %s\n", usuarios[j].telefone);

                    printf("Livro atrasado - Código: %d\n",
                           emprestimos[i].codigoLivro);

                    printf("Data Prevista: %02d/%02d/%04d\n",
                           emprestimos[i].dataPrevista.dia,
                           emprestimos[i].dataPrevista.mes,
                           emprestimos[i].dataPrevista.ano);

                    printf("Data Atual: %02d/%02d/%04d\n",
                           hoje.dia, hoje.mes, hoje.ano);
                    break;
                }
            }
        }
    }

    if (!encontrou) {
        printf("\nNenhum usuário com atraso.\n");
    }
}

