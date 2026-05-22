#include <stdio.h>

#define MAX_SENSORES 10


typedef enum { NORMAL, ALERTA, FALLO } EstadoSensor;

typedef struct {
    int id;
    float valor;
    EstadoSensor estado;
} Lectura;


EstadoSensor clasificar(float valor);
int contar_estado(Lectura s[], int n, EstadoSensor e);
int lectura_extrema(Lectura s[], int n);

int main() {
    Lectura datos[MAX_SENSORES];
    int i;

    printf(" Laboratorio 4: Registro de Sensores \n");

    // Pedir los datos al usuario
    for (i = 0; i < MAX_SENSORES; i++) {
        printf("Ingrese el ID del sensor %d: ", i + 1);
        scanf("%d", &datos[i].id);
        printf("Ingrese el valor de la lectura: ");
        scanf("%f", &datos[i].valor);
        
        // Clasificamos inmediatamente al recibir el dato
        datos[i].estado = clasificar(datos[i].valor);
        printf("\n");
    }

    // Imprimir la tabla de resultados
    printf("ID\tValor\tEstado\n");
    printf("------------------------------\n");
    for (i = 0; i < MAX_SENSORES; i++) {
        printf("%d\t%.2f\t", datos[i].id, datos[i].valor);
        
        // Usamos un switch para imprimir el nombre del estado
        switch(datos[i].estado) {
            case NORMAL: printf("NORMAL\n"); break;
            case ALERTA: printf("ALERTA\n"); break;
            case FALLO:  printf("FALLO\n");  break;
        }
    }

    // Mostrar el conteo de cada estado
    printf("\n Conteo de estados \n");
    printf("Normales: %d\n", contar_estado(datos, MAX_SENSORES, NORMAL));
    printf("Alertas:  %d\n", contar_estado(datos, MAX_SENSORES, ALERTA));
    printf("Fallos:   %d\n", contar_estado(datos, MAX_SENSORES, FALLO));

    // Buscar y mostrar el sensor mas extremo
    int indice = lectura_extrema(datos, MAX_SENSORES);
    printf("\nLa lectura mas alejada de 50.0 es:\n");
    printf("ID: %d con un valor de %.2f\n", datos[indice].id, datos[indice].valor);

    return 0;
}

// esta funcion es la que se usa para clasificar segun los rangos del PDF
EstadoSensor clasificar(float valor) {
    if (valor >= 40.0 && valor <= 60.0) {
        return NORMAL;
    } 
    else if ((valor >= 20.0 && valor < 40.0) || (valor > 60.0 && valor <= 80.0)) {
        return ALERTA;
    } 
    else {
        return FALLO;
    }
}

// Funcion para contar cuantas veces aparece un estado
int contar_estado(Lectura s[], int n, EstadoSensor e) {
    int i, cuenta = 0;
    for (i = 0; i < n; i++) {
        if (s[i].estado == e) {
            cuenta++;
        }
    }
    return cuenta;
}

// Funcion para encontrar la lectura mas alejada en donde usando valor absoluto manual
int lectura_extrema(Lectura s[], int n) {
    int i, pos_extrema = 0;
    float max_distancia = 0;
    float dist_actual;

    for (i = 0; i < n; i++) {
        // Aqui se calculo la distancia al centro (50.0)
        dist_actual = s[i].valor - 50.0;
        
        // Aqui saque el valor abusoluto profe
        if (dist_actual < 0) {
            dist_actual = -dist_actual;
        }

        if (dist_actual > max_distancia) {
            max_distancia = dist_actual;
            pos_extrema = i;
        }
    }
    return pos_extrema;
}
