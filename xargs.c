#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#ifndef NARGS
#define NARGS 4
#endif

void
executar(char *args[])
{
	pid_t pid = fork();

	if (pid < 0) {
		perror("Error al crear el fork.");
		exit(-1);
	} 
	
	if (pid == 0) {
		execvp(args[0], args);
		perror("Error en execvp");
		exit(-1);
	} else {
		wait(NULL);   // Proceso padre espera a que el hijo ejecute
	}
}

int
main(int argc, char *argv[])
{
	if (argc < 2) {
		exit(-1);
	}

	char *linea = NULL;
	size_t largo_linea = 0;
	int caracteres_leidos;

	char *args[NARGS + 2] = { 0 };
	args[0] = argv[1];

	int cant_args = 1;

	for ( ; (caracteres_leidos = getline(&linea, &largo_linea, stdin)) != -1; ){
		if (linea[caracteres_leidos - 1] == '\n') {
			linea[caracteres_leidos - 1] = '\0';
		}

		args[cant_args] = linea;
		cant_args++;

		if (cant_args == NARGS + 1) {
			executar(args);
			cant_args = 1;
		}

		linea = NULL;
	}

	if (cant_args > 1) {
		args[cant_args] = NULL;
		executar(args);
	}

	free(linea);
	return 0;
}