// Jorge Anibal Bravo Rodríguez - 202131782
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// saldo inicial de la cuenta compartida
double saldo = 100.0;

// mutex para control de acceso al saldo
pthread_mutex_t mutex;

// 202131782
// 5to: 3 | 6to: 1 | 7mo: 7 | 8vo: 8
int deposito1 = 3;
int deposito2 = 1;
int retiro1 = 7;
int retiro2 = 8;


// = = = = = = = = = = = = = = = = = = FUNCIONES DE CAJEROS = = = = = = = = = = = = = = = = = =

// CAJERO 1 - solo depositos
void *cajero1(void *arg){

    for(int i=0;i<20;i++){

        // se bloquea el acceso antes de modificar el saldo
        pthread_mutex_lock(&mutex);

        // uso de variable temporal para la operacion
        double temporal = saldo;
        temporal += deposito1;
        saldo = temporal;

        printf("     + Cajero 1 deposito %d | Saldo: %.2f\n",deposito1,saldo);

        // se libera el recurso para otros cajeros
        pthread_mutex_unlock(&mutex);

        // tiempo de espera entre transacciones
        usleep(100000);
    }

    pthread_exit(NULL);
}


// CAJERO 2 - solo depositos
void *cajero2(void *arg){

    for(int i=0;i<20;i++){

        pthread_mutex_lock(&mutex);

        double temporal = saldo;
        temporal += deposito2;
        saldo = temporal;

        printf("     + Cajero 2 deposito %d | Saldo: %.2f\n",deposito2,saldo);

        pthread_mutex_unlock(&mutex);

        usleep(100000);
    }

    pthread_exit(NULL);
}


// CAJERO 3 - solo retiros
void *cajero3(void *arg){

    for(int i=0;i<20;i++){

        pthread_mutex_lock(&mutex);

        // verificar que el saldo no quede por debajo de 0
        if(saldo >= retiro1){
            double temporal = saldo;
            temporal -= retiro1;
            saldo = temporal;
            printf("     - Cajero 3 retiro %d | Saldo: %.2f\n",retiro1,saldo);
        }else{
            // reporte de saldo insuficiente en consola
            printf("     > ERROR CAJERO 3: Saldo insuficiente para retirar %d\n", retiro1);
        }

        pthread_mutex_unlock(&mutex);

        usleep(100000);
    }

    pthread_exit(NULL);
}


// CAJERO 4 - solo retiros
void *cajero4(void *arg){

    for(int i=0;i<20;i++){

        pthread_mutex_lock(&mutex);

        if(saldo >= retiro2){
            double temporal = saldo;
            temporal -= retiro2;
            saldo = temporal;
            printf("     - Cajero 4 retiro %d | Saldo: %.2f\n",retiro2,saldo);
        }else{
            printf("     > ERROR CAJERO 4: Saldo insuficiente para retirar %d\n", retiro2);
        }

        pthread_mutex_unlock(&mutex);

        usleep(100000);
    }

    pthread_exit(NULL);
}



// = = = = = = = = = = = = = = = = = = FUNCION PRINCIPAL = = = = = = = = = = = = = = = = = =

int main(){

    // identificadores de los hilos cajeros
    pthread_t t1,t2,t3,t4;

    // inicializar el mecanismo de sincronizacion
    pthread_mutex_init(&mutex,NULL);

    printf("--- INICIO DE TRANSACCIONES BANCARIAS ---\n");
    printf("Saldo inicial: Q%.2f\n\n", saldo);

    // creacion de los 4 hilos (cajeros)
    pthread_create(&t1,NULL,cajero1,NULL);
    pthread_create(&t2,NULL,cajero2,NULL);
    pthread_create(&t3,NULL,cajero3,NULL);
    pthread_create(&t4,NULL,cajero4,NULL);

    // esperar a que todos los cajeros terminen sus 20 transacciones
    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    pthread_join(t3,NULL);
    pthread_join(t4,NULL);

    // reporte final de la cuenta
    printf("\n--- SIMULACION FINALIZADA ---\n");
    printf("Saldo final en la cuenta: Q%.2f\n",saldo);

    // destruccion del mutex para liberar recursos
    pthread_mutex_destroy(&mutex);

    return 0;
}