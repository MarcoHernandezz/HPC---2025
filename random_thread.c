#include<stdio.h>
#include<pthread.h>
#include<stdlib.h>


void *convertir_imprimir(void *arg){

    int num = *(int*)arg;
    int numcuad = num * num; 

    printf("Número : %i\n",num); // imprime el número recibido
    printf("Número al cuadrado : %i\n",numcuad);
    printf("------------------\n"); 


    return NULL;

}


int main(){

    pthread_t hilos[10];

    int array[10]; //arreglo para guardar los hilos


    // blucle for para llenar el arreglo

    for(int i = 0; i < 10; i++){
        array[i] = rand() % 100;

        pthread_create(&hilos[i], NULL, convertir_imprimir, &array[i]);

    } 


    // espera a que terminen los hilos
    for (int j = 0; j < 10; j++){
        pthread_join(hilos[j],NULL);
    }


    printf("Numeros impresos\n ");

    return 0;
}