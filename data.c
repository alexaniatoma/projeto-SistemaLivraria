#include <time.h>
#include "data.h"

struct Data obterDataAtual() {
	time_t t = time(NULL);
	struct tm now = *localtime(&t);
	
	struct Data d;
	d.dia = now.tm_mday;
	d.mes = now.tm_mon + 1;
	d.ano = now.tm_year + 1900;
	
	return d;
}

struct Data adicionarDias(struct Data d, int dias) {
	struct tm tempo = {0};
	
	tempo.tm_mday = d.dia;
	tempo.tm_mon = d.mes - 1;
	tempo.tm_year = d.ano - 1900;
	
	tempo.tm_mday += dias;
	
	mktime(&tempo);
	
	struct Data nova;
	nova.dia = tempo.tm_mday;
	nova.mes = tempo.tm_mon + 1;
	nova.ano = tempo.tm_year + 1900;
	
	return nova;
}
