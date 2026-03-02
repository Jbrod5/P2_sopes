// Jorge Anibal Bravo Rodríguez - 202131782
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

//cantidad de hilos para productores y consumidores
#define PRODUCTORES 3
#define CONSUMIDORES 6

// stock actual de cada tipo
int trigo = 0;
int carne = 0;
int frutas = 0;

// capacidad maxima
int max_trigo;
int max_carne;
int max_frutas;

// reportes - - - - - - - - - - - - - -
// total producido de cada tipo
int total_producido_trigo = 0;
int total_producido_carne = 0;
int total_producido_frutas = 0;

//total consumido de cada tipo
int total_consumido_trigo = 0;
int total_consumido_carne = 0;
int total_consumido_frutas = 0;

// contador de veces que se quiso consumir pero no había stock
int sin_stock_trigo = 0;
int sin_stock_carne = 0;
int sin_stock_frutas = 0;

//contador de veces que se intento producir pero la bodega estaba llena
int bodega_llena_trigo = 0;
int bodega_llena_carne = 0;
int bodega_llena_frutas = 0;


pthread_mutex_t mutex;





// = = = = = = = = = = = = = = = = = = PRODUCTORES = = = = = = = = = = = = = = = = = =
//tipo 1 - trigo | tipo 2 - carne | tipo 3 - frutas
void *productor(void *arg){

    int tipo = *(int*)arg;

    printf("     Productor tipo %d: Iniciando\n", tipo);

    // cada productor intentara producir 10 veces
    for(int i=0;i<10;i++){
        printf("     Productor tipo %d: Trabajando\n", tipo);

        // se bloquea antes de acceder a las variables compartidas
        pthread_mutex_lock(&mutex);


        // + + + + + + + + + + + + + + + TRIGO + + + + + + + + + + + + + + +
        if(tipo == 1){  

            //cantidad aleatoria entre 1 y 5
            int cantidad = rand()%5 + 1;

            // si no excede la capacidad masxima se guarda
            if(trigo + cantidad <= max_trigo){
                trigo += cantidad;
                total_producido_trigo += cantidad;

                printf("          + Productor TRIGO agrego %d | Stock: %d\n",cantidad,trigo);
            }else{

                //si la bodega esta llena entonces se registra el evento
                printf("          > BODEGA LLENA (TRIGO)\n");
                bodega_llena_trigo++;
            }

        }


        // + + + + + + + + + + + + + + + CARNE + + + + + + + + + + + + + + +
        else if(tipo == 2){ 

            //cantidad aleatoria entre 1 y 5
            int cantidad = rand()%5 + 1;

            // si no excede la capacidad masxima se guarda
            if(carne + cantidad <= max_carne){
                carne += cantidad;
                total_producido_carne += cantidad;

                printf("          + Productor CARNE agrego %d | Stock: %d\n",cantidad,carne);
            }else{

                //si la bodega esta llena entonces se registra el evento
                printf("          > BODEGA LLENA (CARNE)\n");
                bodega_llena_carne++;
            }

        }


        // + + + + + + + + + + + + + + + FRUTAS + + + + + + + + + + + + + + +
        else if(tipo == 3){ 

            //cantidad aleatoria entre 1 y 5
            int cantidad = rand()%5 + 1;

            // si no excede la capacidad masxima se guarda            
            if(frutas + cantidad <= max_frutas){
                frutas += cantidad;
                total_producido_frutas += cantidad;

                printf("          + Productor FRUTAS agrego %d | Stock: %d\n",cantidad,frutas);
            }else{

                //si la bodega esta llena entonces se registra el evento
                printf("          > BODEGA LLENA (FRUTAS)\n");
                bodega_llena_frutas++;
            }

        }

        //se libera para permitir que otro hilo acceda
        pthread_mutex_unlock(&mutex);

        //tiempo de trabajo del productor
        sleep(1);


    }

    printf("     Productor tipo %d: Finalizado\n", tipo);
    pthread_exit(NULL);
}














// = = = = = = = = = = = = = = = = = = CONSUMIDORES = = = = = = = = = = = = = = = = = =
void *consumidor(void *arg){

    //cada consumidor usa un tipo aleatorio
    int tipo = rand()%3 +1;

    printf("     Consumidor tipo %d: Iniciando\n", tipo);

    for(int i=0;i<10;i++){
        printf("     Consumidor tipo %d: Trabajando\n", tipo);

        //se bloquea antes de acceder a las variables globales
        pthread_mutex_lock(&mutex);

        //cantidad aleartoia a retirar
        int cantidad = rand()%3 +1;

        if(tipo == 1){ // TRIGO + + + + + + + + + + + + + + + + + + + + 

            // verificar si hay suficiente cantidad            
            if(trigo >= cantidad){
                trigo -= cantidad;
                total_consumido_trigo += cantidad;

                printf("          - Consumidor retiro %d TRIGO | Stock: %d\n",cantidad,trigo);
            }else{
                // si no hay se registra
                printf("          < SIN STOCK TRIGO\n");
                sin_stock_trigo++;
            }

        }

        else if(tipo == 2){ // CARNE + + + + + + + + + + + + + + + + + + + + 

            // verificar si hay suficiente cantidad
            if(carne >= cantidad){
                carne -= cantidad;
                total_consumido_carne += cantidad;

                printf("          - Consumidor retiro %d CARNE | Stock: %d\n",cantidad,carne);
            }else{
                // si no hay se registra
                printf("          < SIN STOCK CARNE\n");
                sin_stock_carne++;
            }

        }

        else if(tipo == 3){ // FRUTAS + + + + + + + + + + + + + + + + + + +

            // verificar si hay suficiente cantidad            
            if(frutas >= cantidad){
                frutas -= cantidad;
                total_consumido_frutas += cantidad;

                printf("          - Consumidor retiro %d FRUTAS | Stock: %d\n",cantidad,frutas);
            }else{
                // si no hay se registra
                printf("          < SIN STOCK FRUTAS\n");
                sin_stock_frutas++;
            }

        }

        // se libera el mutex 
        pthread_mutex_unlock(&mutex);

        // tiempo de consumo :D
        sleep(1);


    }
    printf("     Consumidor tipo %d: Finalizado\n", tipo);
    pthread_exit(NULL);
}















int main(){
    srand(time(NULL));

    // hilos productores y consumidores
    pthread_t productores[PRODUCTORES];
    pthread_t consumidores[CONSUMIDORES];

    // inicializacion del mutex
    pthread_mutex_init(&mutex,NULL);

    // el usuario ingresa las capacidades maximas :3
    printf("Ingrese la capacidad maxima de TRIGO: ");
    scanf("%d",&max_trigo);

    printf("Ingrese la capacidad maxima de CARNE: ");
    scanf("%d",&max_carne);

    printf("Ingrese la capacidad maxima de FRUTAS: ");
    scanf("%d",&max_frutas);
    printf("\n\n");





    // tipos de productores
    int tipos[3] = {1,2,3};

    //creacion de hilos productoes
    for(int i=0; i<PRODUCTORES; i++){
        pthread_create(&productores[i],NULL,productor,&tipos[i]);
    }

    //creacion de hilos consumidores
    for(int i=0; i<CONSUMIDORES; i++){
        pthread_create(&consumidores[i],NULL,consumidor,NULL);
    }

    // esperar a que terminen los productores
    for(int i=0; i<PRODUCTORES; i++){
        pthread_join(productores[i],NULL);
    }

    // esperar a que terminen lso consumidores
    for(int i=0; i<CONSUMIDORES; i++){
        pthread_join(consumidores[i],NULL);
    }




    // mostrar el reporte final 
    printf("\n\n\n\n===== REPORTE FINAL =====\n");

    printf("TRIGO producido: %d\n",total_producido_trigo);
    printf("TRIGO consumido: %d\n",total_consumido_trigo);
    printf("TRIGO sin stock: %d\n",sin_stock_trigo);
    printf("TRIGO bodega llena: %d\n\n",bodega_llena_trigo);

    printf("CARNE producida: %d\n",total_producido_carne);
    printf("CARNE consumida: %d\n",total_consumido_carne);
    printf("CARNE sin stock: %d\n",sin_stock_carne);
    printf("CARNE bodega llena: %d\n\n",bodega_llena_carne);

    printf("FRUTAS producidas: %d\n",total_producido_frutas);
    printf("FRUTAS consumidas: %d\n",total_consumido_frutas);
    printf("FRUTAS sin stock: %d\n",sin_stock_frutas);
    printf("FRUTAS bodega llena: %d\n\n",bodega_llena_frutas);


    // se destruye el mutex al terminar :3
    pthread_mutex_destroy(&mutex);

    return 0;
}