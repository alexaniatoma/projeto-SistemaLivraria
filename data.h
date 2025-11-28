#ifndef DATA_H
#define DATA_H

struct Data {
	int dia;
	int mes;
	int ano;
};

struct Data obterDataAtual();
struct Data adicionarDias(struct Data d, int dias);
int compararDatas(struct Data a, struct Data b);

#endif
