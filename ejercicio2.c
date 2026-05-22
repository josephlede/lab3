#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Definimos el tamaño de la matriz. Puede cambiarse y el programa seguirá funcionando.
#define SIZE 4

// Aqui estoy probando las funciones
int contar_unos_fila(int m[][SIZE], int fila);
int contar_unos_columna(int m[][SIZE], int col);
int es_identidad(int m[][SIZE]);
int tiene_fila_completa(int m[][SIZE]);
int tiene_columna_completa(int m[][SIZE]);
void imprimir_matriz(int m[][SIZE]);
void analizar_matriz(int m[][SIZE], char* titulo);

int main(void) {
    // 1. Matriz ingresada profe, la hice segun el ejemplo
    int m[SIZE][SIZE] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1}
    };

    // 2. Generar matriz aleatoria
    int m_aleatoria[SIZE][SIZE];
    srand(time(NULL)); 

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            m_aleatoria[i][j] = rand() % 2;
        }
    }

    // 3. Aqui se van a mostrar y analizar ambas matrices
    analizar_matriz(m, "Matriz ingresada:");
    printf("\n");
    analizar_matriz(m_aleatoria, "Matriz aleatoria:");

    return 0;
}

// --- Implementación de Funciones ---

/**
 * Cuenta cuántos unos hay en una fila específica.
 */
int contar_unos_fila(int m[][SIZE], int fila) {
    int contador = 0;
    for (int j = 0; j < SIZE; j++) {
        if (m[fila][j] == 1) contador++;
    }
    return contador;
}

/**
 * Cuenta cuántos unos hay en una columna específica.
 */
int contar_unos_columna(int m[][SIZE], int col) {
    int contador = 0;
    for (int i = 0; i < SIZE; i++) {
        if (m[i][col] == 1) contador++;
    }
    return contador;
}

/**
 * Retorna 1 si es matriz identidad (1s en diagonal, 0s resto), 0 si no.
 */
int es_identidad(int m[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == j) {
                if (m[i][j] != 1) return 0;
            } else {
                if (m[i][j] != 0) return 0;
            }
        }
    }
    return 1;
}

/**
 * Retorna 1 si al menos una fila está compuesta solo por unos.
 */
int tiene_fila_completa(int m[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (contar_unos_fila(m, i) == SIZE) return 1;
    }
    return 0;
}

/**
 * Retorna 1 si al menos una columna está compuesta solo por unos.
 */
int tiene_columna_completa(int m[][SIZE]) {
    for (int j = 0; j < SIZE; j++) {
        if (contar_unos_columna(m, j) == SIZE) return 1;
    }
    return 0;
}

/**
 * Función que nos va a ayudar para imprimir la matriz en consola.
 */
void imprimir_matriz(int m[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", m[i][j]);
        }
        printf("\n");
    }
}

/**
 * Función que nos va a ayudar para imprimir el reporte de análisis de la matriz.
 */
void analizar_matriz(int m[][SIZE], char* titulo) {
    printf("%s\n", titulo);
    imprimir_matriz(m);
    printf("Es matriz identidad: %s\n", es_identidad(m) ? "si" : "no");
    printf("Tiene fila completa de unos: %s\n", tiene_fila_completa(m) ? "si" : "no");
    printf("Tiene columna completa de unos: %s\n", tiene_columna_completa(m) ? "si" : "no");
}
