#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#include <stdio.h>
#include <stdlib.h>

#define _EOF 0


void
filtro_primos(int fds_izquierda[2]){

	close(fds_izquierda[1]); // Cerramos la escritura de los datos que se encuentra izq del pipe	
	int primo;
	int pipe_izquierda = read(fds_izquierda[0], &primo, sizeof(primo));

	if (pipe_izquierda < 0){
		perror("Error de lectura");
		exit(-1);
	}

	if (pipe_izquierda == _EOF){     //No hay más nros que ingresar
		close(fds_izquierda[0]);	//Se cierra la lectura al pipe
		exit(0);
	}

	printf("Primo %d\n", primo);

	int fds_derecho[2];
	int pipe_derecho = pipe(fds_derecho); // filtro anterior -> pipe -> filtror posterior


	pid_t pid = fork();
	if (pid < 0){
		printf("Error de fork %d\n", pid);
		exit(-1);
	}

	if (pid == 0){
		//Hijo
		close(fds_izquierda[0]);
		close(fds_derecho[1]);
		filtro_primos(fds_derecho);
		close(fds_derecho[0]);
	}else{
		//Padre, esto son los casos que pasa los nros filtrados, filtro actual -> filtro sgte
		close(fds_derecho[0]);

		//Definiremos los valores que no son multiplos 
		int num;

		while(read(fds_izquierda[0], &num, sizeof(num))){
			if (num % primo != 0){
				pipe_derecho = write(fds_derecho[1], &num, sizeof(num));

			if (pipe_derecho < 0) {
					perror("Error de escritura");
					exit(-1);
			}
			}
		}

		close(fds_izquierda[0]);
		close(fds_derecho[1]);
		wait(NULL);
	}

}




int 
main(int argc, char *argv[])
{

	if (argc != 2){
		perror("Error de argumento \n");
		exit(-1);
	}

	int nros = atoi(argv[1]);
	
	int fds_derecha[2];
	int pipe_derecha = pipe(fds_derecha);	//1° pipe: GeneradorNros -> pipe-derecha -> Filtro 


	pid_t pid = fork();

	if (pid < 0){
		printf("Error en fork %d\n", pid);
		exit(-1);
	}

	if (pid == 0) { 
        // hijo
		close(fds_derecha[1]);   //Cierro file descriptors 1 = escritura
		filtro_primos(fds_derecha);	//Ejecuta filtro
		close(fds_derecha[0]);	//Cierro file descritors 0 = lectura

	}else {
        // padre
		close(fds_derecha[0]); 					//Cierro lectura del padre

		for(int i = 2; i <= nros; i++){			//Escribo nros hacia derecha a través del pipe; padre -> envio nros -> hijo
			pipe_derecha = write(fds_derecha[1], &i, sizeof(i));
			if (pipe_derecha < 0){
				perror("Error en escritura");
				exit(-1);
			}
		}

		close(fds_derecha[1]);	//Cierro escritura del padre
		wait(NULL);
	}

	exit(0);
}