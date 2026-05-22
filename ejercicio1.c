#include <stdio.h>

int potencia(int base, int exp) {
    int resultado = 1;
    while (exp > 0) {
        resultado = resultado * base;
        exp = exp - 1;   // ya no se declara una nueva variable
    }
    return resultado;
}

//función es_par
int es_par(int n) {
    return n % 2 == 0;   // retorna 1 si es par, 0 si es impar
}

int main(void) {
    int base, exp;

    //solicitar datos al usuario y validar con do-while
    do {
        printf("Ingrese la base (distinta de cero): ");
        scanf("%d", &base);
        printf("Ingrese el exponente (no negativo): ");
        scanf("%d", &exp);

        if (base == 0)
            printf("Error: la base no puede ser cero. Intente de nuevo.\n");
        if (exp < 0)
            printf("Error: el exponente no puede ser negativo. Intente de nuevo.\n");
    } while (base == 0 || exp < 0);

    int resultado = potencia(base, exp);

    //indicar si el resultado es par o impar usando es_par
    printf("%d^%d = %d\n", base, exp, resultado);
    if (es_par(resultado))
        printf("El resultado es par.\n");
    else
        printf("El resultado es impar.\n");

    return 0;
}
