#include <stdio.h>

#define MAX_PRODUCTOS 10
#define MAX_NOMBRE 50

void ingresarProductos(char nombres[][MAX_NOMBRE], float precios[], int *cantidad);
float calcularTotal(float precios[], int cantidad);
void encontrarExtremos(char nombres[][MAX_NOMBRE], float precios[], int cantidad, 
                       char masCaro[], char masBarato[], float *precioCaro, float *precioBarato);
float calcularPromedio(float precios[], int cantidad);
int buscarProducto(char nombres[][MAX_NOMBRE], float precios[], int cantidad, 
                   char nombreBuscado[], float *precioEncontrado);
void mostrarMenu();
void mostrarProductos(char nombres[][MAX_NOMBRE], float precios[], int cantidad);
void copiarCadena(char destino[], char origen[]);
int compararCadenas(char cadena1[], char cadena2[]);

void copiarCadena(char destino[], char origen[]) {
    int i = 0;
    while (origen[i] != '\0') {
        destino[i] = origen[i];
        i++;
    }
    destino[i] = '\0';
}

int compararCadenas(char cadena1[], char cadena2[]) {
    int i = 0;
    while (cadena1[i] != '\0' && cadena2[i] != '\0') {
        if (cadena1[i] != cadena2[i]) {
            return cadena1[i] - cadena2[i];
        }
        i++;
    }
    return cadena1[i] - cadena2[i];
}

void mostrarMenu() {
    printf("\n================ MENU ==================\n");
    printf("1. Ingresar productos\n");
    printf("2. Calcular precio total del inventario\n");
    printf("3. Encontrar producto mas caro\n");
    printf("4. Encontrar producto mas barato\n");
    printf("5. Calcular precio promedio\n");
    printf("6. Buscar un producto\n");
    printf("7. Mostrar todos los productos\n");
    printf("0. Salir\n");
    printf("=======================================\n");
    printf("Seleccione una opcion: ");
}

void ingresarProductos(char nombres[][MAX_NOMBRE], float precios[], int *cantidad) {
    printf("\nIngrese la cantidad de productos (maximo %d): ", MAX_PRODUCTOS);
    scanf("%d", cantidad);

    if (*cantidad < 1 || *cantidad > MAX_PRODUCTOS) {
        printf("Cantidad invalida. Se usaran %d productos.\n", MAX_PRODUCTOS);
        *cantidad = MAX_PRODUCTOS;
    }

    for (int i = 0; i < *cantidad; i++) {
        printf("Producto %d - Nombre: ", i + 1);
        scanf(" %[^\n]", nombres[i]);
        printf("Precio: ");
        scanf("%f", &precios[i]);
        
        while (precios[i] < 0) {
            printf("El precio no puede ser negativo. Ingrese nuevamente: ");
            scanf("%f", &precios[i]);
        }
    }
    printf("\nProductos ingresados exitosamente!\n");
}

float calcularTotal(float precios[], int cantidad) {
    float total = 0.0f;
    for (int i = 0; i < cantidad; i++) {
        total += precios[i];
    }
    return total;
}

void encontrarExtremos(char nombres[][MAX_NOMBRE], float precios[], int cantidad, 
                       char masCaro[], char masBarato[], float *precioCaro, float *precioBarato) {
    copiarCadena(masCaro, nombres[0]);
    copiarCadena(masBarato, nombres[0]);
    *precioCaro = precios[0];
    *precioBarato = precios[0];

    for (int i = 1; i < cantidad; i++) {
        if (precios[i] > *precioCaro) {
            *precioCaro = precios[i];
            copiarCadena(masCaro, nombres[i]);
        }
        if (precios[i] < *precioBarato) {
            *precioBarato = precios[i];
            copiarCadena(masBarato, nombres[i]);
        }
    }
}

float calcularPromedio(float precios[], int cantidad) {
    if (cantidad == 0) return 0.0f;
    return calcularTotal(precios, cantidad) / (float)cantidad;
}

int buscarProducto(char nombres[][MAX_NOMBRE], float precios[], int cantidad, 
                   char nombreBuscado[], float *precioEncontrado) {
    for (int i = 0; i < cantidad; i++) {
        if (compararCadenas(nombres[i], nombreBuscado) == 0) {
            *precioEncontrado = precios[i];
            return 1;
        }
    }
    return 0;
}

void mostrarProductos(char nombres[][MAX_NOMBRE], float precios[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay productos ingresados.\n");
        return;
    }
    
    printf("\n--- LISTA DE PRODUCTOS ---\n");
    for (int i = 0; i < cantidad; i++) {
        printf("%d. %s - $%.2f\n", i + 1, nombres[i], precios[i]);
    }
}

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    float precios[MAX_PRODUCTOS];
    int cantidad = 0;
    int opcion;

    printf("=== SISTEMA DE GESTION DE INVENTARIO ===\n");

    do {
        mostrarMenu();
        scanf("%d", &opcion);

        switch (opcion) {
            case 1:
                ingresarProductos(nombres, precios, &cantidad);
                break;

            case 2:
                if (cantidad > 0) {
                    float total = calcularTotal(precios, cantidad);
                    printf("\nPrecio total del inventario: $%.2f\n", total);
                } else {
                    printf("\nDebe ingresar productos primero.\n");
                }
                break;

            case 3:
                if (cantidad > 0) {
                    char masCaro[MAX_NOMBRE], masBarato[MAX_NOMBRE];
                    float precioCaro, precioBarato;
                    encontrarExtremos(nombres, precios, cantidad, masCaro, masBarato, 
                                    &precioCaro, &precioBarato);
                    printf("\nProducto mas caro: %s ($%.2f)\n", masCaro, precioCaro);
                } else {
                    printf("\nDebe ingresar productos primero.\n");
                }
                break;

            case 4:
                if (cantidad > 0) {
                    char masCaro[MAX_NOMBRE], masBarato[MAX_NOMBRE];
                    float precioCaro, precioBarato;
                    encontrarExtremos(nombres, precios, cantidad, masCaro, masBarato, 
                                    &precioCaro, &precioBarato);
                    printf("\nProducto mas barato: %s ($%.2f)\n", masBarato, precioBarato);
                } else {
                    printf("\nDebe ingresar productos primero.\n");
                }
                break;

            case 5:
                if (cantidad > 0) {
                    float promedio = calcularPromedio(precios, cantidad);
                    printf("\nPrecio promedio: $%.2f\n", promedio);
                } else {
                    printf("\nDebe ingresar productos primero.\n");
                }
                break;

            case 6:
                if (cantidad > 0) {
                    char buscar[MAX_NOMBRE];
                    float precioEncontrado;
                    printf("\nIngrese el nombre del producto a buscar: ");
                    scanf(" %[^\n]", buscar);

                    if (buscarProducto(nombres, precios, cantidad, buscar, &precioEncontrado)) {
                        printf("\nProducto encontrado: %s - Precio: $%.2f\n", 
                               buscar, precioEncontrado);
                    } else {
                        printf("\nProducto '%s' no encontrado.\n", buscar);
                    }
                } else {
                    printf("\nDebe ingresar productos primero.\n");
                }
                break;

            case 7:
                mostrarProductos(nombres, precios, cantidad);
                break;

            case 0:
                printf("\nGracias por usar el sistema. Hasta luego!\n");
                break;

            default:
                printf("\nOpcion invalida. Intente nuevamente.\n");
                break;
        }
        
        if (opcion != 0) {
            printf("\nPresione Enter para continuar...");
            getchar();
            getchar();
        }

    } while (opcion != 0);

    return 0;
}