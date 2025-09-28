// Angel Daniel Alvarez Diaz
//Paquete de Programas 1 (Metodo Secante)
//Metodos Numericos

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Definicion de las funciones
double f1(double x) {
    return pow(x, 2) * cos(x) - 2 * x;
}

double f2(double x) {
    return (6 - 2.0 / pow(x, 2)) * (exp(2 + x) / 4) + 1;
}

double f3(double x) {
    return pow(x, 3) - 3 * sin(pow(x, 2)) + 1;
}

double f4(double x) {
    return pow(x, 3) + 6 * pow(x, 2) + 9.4 * x + 2.5;
}

//Implementacion del Metodo de la Secante

void metodo_secante(double (*funcion)(double), double x0, double x1, int max_iter, double tol) {	
	/*Nota 1: Esta funcion es como el corazon de mi programa donde se implementara el Metodo de la secante para encontrar las raices de mis funciones.
	1° Como primer parametro esta un puntero que apunta mis funciones f1, f2, f3 y f4
	2° El segundo y tercer parametro son mis valores iniciales X0 Y X1 para comenzar el proceso
	3° Mi cuarto parametro es para establecer un maximo de iteraciones, esto es para evitar bucles infinitos y que la maquina se detenga donde el usuario concidere
	4° Mi ultimo parametro es la tolerancia ingresada por el usuario */
    int i;
    double x2, error;	//declaro var i para ciclos, x2 sera como mi Xk+1 donde le implementare la formula para calcularlo y error para calcular mi error relativo 
// Los siguientes printf son para darle formato a mi impresion
    printf("\n--- Metodo de la Secante ---\n");
    printf("%-5s | %-15s | %-15s | %-15s | %-15s\n", "Iter", "x_k-1", "x_k", "x_k+1", "Er");
    printf("------------------------------------------------------------------\n");
//Aqui es donde inicia mi ciclo para las iteraciones
    for (i = 0; i < max_iter; i++) {
        // Formula de la Secante
        x2 = x1 - funcion(x1) * (x1 - x0) / (funcion(x1) - funcion(x0));
        
        // Calcular error relativo
        /*Nota 2: Esta condicional sirve para evitar una division en 0, fabs es funcion absoluta para evitar negativos.
		1e-10 es un umbral estandar comunmente usado en Programacion Numerica, 1e-10 es un numero muy pequeño, este numero sirve para evitar las comparaciones directas
		con 0 y asi evitar errores matematicos. Informacion del sitio web MathWorld, proporcionado por gemini AI*/
        if (fabs(x2) > 1e-10) {
            error = fabs((x2 - x1) / x2);
        } else {
            error = fabs(x2 - x1);
        }

        // Imprimir resultados de la iteracion
        printf("%-5d | %-15.10f | %-15.10f | %-15.10f | %-15.10f\n", i + 1, x0, x1, x2, error);

        // Actualizar valores para la proxima iteracion
        x0 = x1;
        x1 = x2;

        // Criterio para imprimir el resultado final, usando una condicional con la tolerancia
        if (error < tol) {
            printf("\nRaiz encontrada: %.10f en la iteracion %d.\n", x2, i + 1);
            printf("La tolerancia fue alcanzada.\n");
            return;
        }
    }

    printf("\nEl numero maximo de iteraciones (%d) fue alcanzado.\n", max_iter);
    printf("Ultima aproximacion de la raiz: %.10f\n", x1);
}

int main() {
    int opcion, max_iteraciones;
    double x_cero, x_uno, tolerancia;
    double (*funcion_seleccionada)(double);	 //Var especial que en realidad es un puntero que apuntara a la funcion que seleccione el usuario
    char repetir; // Variable para preguntar si desea repetir

//inicio ciclo para ejecutar las veces que sean necesarias el menu si el usuario asi lo desea 
    do {
        // Menú de funciones
        printf("Integrantes: \n\n Angel Daniel Alvarez Diaz \n Dante Rodriguez");
        printf("\n\n--- Seleccione una funcion para resolver ---\n");
        printf("1. f(x) = x^2 * cos(x) - 2x\n");
        printf("2. f(x) = (6 - 2/x^2) * (e^(2+x)/4) + 1\n");
        printf("3. f(x) = x^3 - 3sen(x^2) + 1\n");
        printf("4. f(x) = x^3 + 6x^2 + 9.4x + 2.5\n");
        printf("Ingrese su eleccion: ");
        scanf("%d", &opcion);
        
        //Switch para ejecutar la opcion que ingreso el usuario

        switch (opcion) {
            case 1:
                funcion_seleccionada = f1;
                break;
            case 2:
                funcion_seleccionada = f2;
                break;
            case 3:
                funcion_seleccionada = f3;
                break;
            case 4:
                funcion_seleccionada = f4;
                break;
            default:
                printf("Opcion invalida. Por favor, intente de nuevo.\n");
                continue; // Vuelve al inicio del bucle
        }

        // Solicitar datos al usuario
        printf("\nIngrese el primer valor inicial (x0): ");
        scanf("%lf", &x_cero);
        printf("Ingrese el segundo valor inicial (x1): ");
        scanf("%lf", &x_uno);
        printf("Ingrese el numero maximo de iteraciones: ");
        scanf("%d", &max_iteraciones);
        printf("Ingrese la tolerancia: ");
        scanf("%lf", &tolerancia);

        // Llamar al metodo de la secante con sus  paremetros
        metodo_secante(funcion_seleccionada, x_cero, x_uno, max_iteraciones, tolerancia);

        // Preguntar al usuario si desea continuar
        printf("\n\nDesea encontrar otra raiz? (s/n): ");
        scanf(" %c", &repetir); 
    } while (repetir == 's' || repetir == 'S');

    printf("\nPD: El programa lo hice solamente yo ya que busque entre clases a mi unico companero de equipo el cual \n no le intereso buscarme para organizarnos para este trabajo. ");
    printf("\n\nPD2: Si le interesa como funciona el programa, dentro del codigo esta lleno de comentarios explicando como sirve.");
    printf("\n\nGracias por usar el programa Mtra.Teresita :).\n");
    return 0;
}
