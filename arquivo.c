#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h> // mkdir
#include "arquivo.h"

//criar pasta do backup
void criarPastaBackup() {
	#ifdef _WIN32
		mkdir("backup");
	#else
		mkdir("backup", 0777);
	#endif	
}

//salvar livros
void salvarLivros(struct livro *lista, int total) {
	int i;
	
	FILE *f = fopen("livros.txt", "w");
	if(!f) return;
	
	for(i = 0; i < total; i++) {
		fprintf(f, "%d|%s|%s|%s|%d|%d|%d\n",
		lista[i].codigo,
		lista[i].titulo,
		lista[i].autor,
		lista[i].editora,
		lista[i].anoPublicacao,
		lista[i].qtdExemplares,
		lista[i].status);
	}
	fclose(f);
}

void salvarUsuarios(struct usuario *lista, int total) {
	int i;
	
	FILE *f = fopen("usuarios.txt", "w");
	if(!f)return;
	
	for(i = 0 ; i < total; i++) {
		fprintf(f, "%d|%s|%s|%s|%02d/%02d/%04d\n",
		lista[i].matricula,
		lista[i].nome,
		lista[i].curso,
		lista[i].telefone,
		lista[i].dataCadastro.dia,
		lista[i].dataCadastro.mes,
		lista[i].dataCadastro.ano);
	}
	fclose(f);
}

//salvar emprestimos
void salvarEmprestimos(struct emprestimo *lista, int total) {
	int i;
	
	FILE *f = fopen("emprestimos.txt", "w");
	if(!f) return;
	
	for(i = 0; i < total; i++) {
		fprintf(f, "%d|%d|%d|%02d/%02d/%04d|%02d/%02d/%04d|%02d/%02d/%04d|%d\n",
            lista[i].codigoEmprestimo,
            lista[i].matriculaUsuario,
            lista[i].codigoLivro,

            lista[i].dataEmprestimo.dia,
            lista[i].dataEmprestimo.mes,
            lista[i].dataEmprestimo.ano,

            lista[i].dataPrevista.dia,
            lista[i].dataPrevista.mes,
            lista[i].dataPrevista.ano,

            lista[i].dataDevolucao.dia,
            lista[i].dataDevolucao.mes,
            lista[i].dataDevolucao.ano,

            lista[i].status);
    }
    fclose(f);
}

//carregar livros
void carregarLivros(struct livro **lista, int *total, int *capacidade) {
    FILE *f = fopen("livros.txt", "r");
    if (!f) return; // se o arquivo não existe, pula

    while (1) {
        struct livro temp;
        int ok = fscanf(f, "%d|%99[^|]|%79[^|]|%49[^|]|%d|%d|%d\n",
                   &temp.codigo, 
				   temp.titulo, 
				   temp.autor, 
				   temp.editora, 
				   &temp.anoPublicacao,
				   &temp.qtdExemplares, 
				   &temp.status);
		if(ok !=7) break;

        garantirEspacoLivros(lista, capacidade, *total);

        (*lista)[*total] = temp;
        (*total)++;
    }

    fclose(f);
}


//carregar usuarios
void carregarUsuarios(struct usuario **lista, int *total, int *capacidade) {
    FILE *f = fopen("usuarios.txt", "r");
    if (!f) return;

    while (1) {
        struct usuario temp;
        int ok = fscanf(f, "%d|%99[^|]|%49[^|]|%14[^|]|%d/%d/%d\n",
            &temp.matricula, 
			temp.nome, 
			temp.curso, 
			temp.telefone, 
			temp.dataCadastro.dia,
			temp.dataCadastro.mes,
			temp.dataCadastro.ano);
			
		if(ok !=7) break;

        garantirEspacoUsuarios(lista, capacidade, *total);

        (*lista)[*total] = temp;
        (*total)++;
    }

    fclose(f);
}

//carregar emprestimos
void carregarEmprestimos(struct emprestimo **lista, int *total, int *capacidade) {
    FILE *f = fopen("emprestimos.txt", "r");
    if (!f) return;

    while (1) {
        struct emprestimo temp;

        int ok = fscanf(f, "%d|%d|%d|%d/%d/%d|%d/%d/%d|%d/%d/%d|%d\n",
            &temp.codigoEmprestimo,
            &temp.matriculaUsuario,
            &temp.codigoLivro,

            &temp.dataEmprestimo.dia,
            &temp.dataEmprestimo.mes,
            &temp.dataEmprestimo.ano,

            &temp.dataPrevista.dia,
            &temp.dataPrevista.mes,
            &temp.dataPrevista.ano,

            &temp.dataDevolucao.dia,
            &temp.dataDevolucao.mes,
            &temp.dataDevolucao.ano,

            &temp.status
        );

        if (ok != 13) break;

        garantirEspacoEmprestimo(lista, capacidade, *total);

        (*lista)[*total] = temp;
        (*total)++;
    }

    fclose(f);
}

//backup automatico
void backupAutomatico() {
    criarPastaBackup();

    system("copy livros.txt backup\\livros_backup.txt >nul 2>&1");
    system("copy usuarios.txt backup\\usuarios_backup.txt >nul 2>&1");
    system("copy emprestimos.txt backup\\emprestimos_backup.txt >nul 2>&1");

    printf("\nBackup automático concluído!\n");
}
