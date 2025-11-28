#include <stdio.h>
#include <locale.h>
#include "livros.h"

int main () {
	setlocale(LC_ALL, "Portuguese_Brazil");
	
	struct livro *livros = NULL;
	int totalLivros = 0;
	int capacidadeLivros = 0;

	struct usuario *usuarios = NULL;
	int totalUsuarios = 0;
	int capacidadeUsuarios = 0;
	
	struct emprestimo *emprestimos = NULL;
	int totalEmprestimos = 0;
	int capacidadeEmprestimos = 0;
	
	
	
	int opcao;	
	do {
		printf("\n*** SISTEMA DE BIBLIOTECA ***\n");
		printf("1 - Cadastar livro\n");
		printf("2 - Listar livros\n");
		printf("3 - Pesquisar livro\n");
		
		printf("4 - Cadastrar usuário\n");
		printf("5 - Pequisar usuário\n");
		
		printf("6 - Realizar Emprestimo\n");
		printf("7 - Devolução do livro\n");
		printf("8 - Renovação de emprestimo\n"); 		
		printf("9 - Listar emprestimos ativos\n");
		
		printf("10 - Salvar dados\n"); 
		printf("11 - Carregar dados\n");
		printf("12 - Backup\n");
		printf("13 - Relatório: livros mais emprestados\n"); 
		printf("14 - Relatório: usuários com atraso\n"); 
		
	
		printf("0 - Sair\n");
		printf("Digite a opção desejada: ");
		scanf("%d", &opcao);
		getchar();
			
			switch(opcao) {
				case 1:
					cadastrarLivro(&livros, &totalLivros, &capacidadeLivros);
					break;
				case 2:
					listarLivros(livros, totalLivros);
					break;
					
				case 3:
					pesquisarLivro(livros, totalLivros);					
					break;
					
				case 4:
					cadastrarUsuario(&usuarios, &totalUsuarios, &capacidadeUsuarios);					
				break;
					
				case 5:
					pesquisarUsuario(usuarios, totalUsuarios);
					
					break;						
					
				case 6:
					cadastrarEmprestimo(&emprestimos, &totalEmprestimos, &capacidadeEmprestimos, usuarios, totalUsuarios, livros, totalLivros);
					break;
					
				case 7:
					devolverEmprestimo(emprestimos, totalEmprestimos);
					break;			
			
				case 8:
					renovarEmprestimo(emprestimos, totalEmprestimos);
					break;
					
				case 9:
					listarEmprestimosAtivos(emprestimos, totalEmprestimos);
					break;
					
				case 10:
					salvarUsuarios(usuarios, totalUsuarios);
    				salvarLivros(livros, totalLivros);
    				salvarEmprestimos(emprestimos, totalEmprestimos);
    				printf("Dados salvos com sucesso!\n");
					break;
					
				case 11:			
					carregarLivros(&livros, &totalLivros, &capacidadeLivros);
					carregarUsuarios(&usuarios, &totalUsuarios, &capacidadeUsuarios);
				    carregarEmprestimos(&emprestimos, &totalEmprestimos, &capacidadeEmprestimos);
				    printf("Dados carregados com sucesso!\n");
				    break;
					
				case 12:
					backupAutomatico();
					break;
					
				case 13:
					relatorioLivrosMaisEmprestados(emprestimos, totalEmprestimos, livros, totalLivros);
					break;
					
				case 14:
					relatorioUsuariosComAtraso(emprestimos, totalEmprestimos, usuarios, totalUsuarios);
					break;								
				
				case 0:					
				printf("saindo.........");
				break;
				
				default:
				printf("Opção inválida!\n");
				break;	
					
			}
	}while(opcao != 0);
	
	return 0;
	
}
