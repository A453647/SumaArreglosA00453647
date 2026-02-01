// SumaArreglosA00453647.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

/*
//#include "pch.h"
#include <iostream>
#include <omp.h>

#define N 1000
#define chunk 100
#define mostrar 10

void imprimeArreglo(float* d);

int main()
{
    std::cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N];
    int i;

    for (i = 0; i < N; i++)
    {
        a[i] = i * 10;
        b[i] = (i + 3) * 3.7;
    }

    int pedazos = chunk;

#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++)
        c[i] = a[i] + b[i];

    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << std::endl;
    imprimeArreglo(a);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << std::endl;
    imprimeArreglo(b);
    std::cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << std::endl;
    imprimeArreglo(c);
}

void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
        std::cout << d[x] << " - ";
    std::cout << std::endl;
}
*/

//#include "pch.h"
#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

#define N 1000
#define chunk 100
#define mostrar 10

using namespace std;

void imprimeArreglo(float* d);

int main()
{
    cout << "Sumando Arreglos en Paralelo!\n";
    float a[N], b[N], c[N];
    int i;
    int opcion;

    // Menú para elegir cómo llenar los arreglos
    cout << "\n¿Cómo deseas llenar los arreglos?" << endl;
    cout << "1. Valores aleatorios" << endl;
    cout << "2. Ingresar valores manualmente" << endl;
    cout << "3. Usar cálculo predeterminado" << endl;
    cout << "Elige una opción (1, 2 o 3): ";
    cin >> opcion;

    switch (opcion)
    {
    case 1:
        // Opción 1: Valores aleatorios
        srand(time(0)); // Inicializar semilla para números aleatorios
        cout << "\nGenerando valores aleatorios..." << endl;
        for (i = 0; i < N; i++)
        {
            a[i] = rand() % 100; // Números aleatorios entre 0 y 99
            b[i] = rand() % 100;
        }
        break;

    case 2:
        // Opción 2: Ingresar valores manualmente
        cout << "\nNOTA: Para " << N << " elementos sería muy tardado." << endl;
        cout << "Se pedirán solo los primeros " << mostrar << " valores." << endl;
        cout << "El resto se llenará con ceros.\n" << endl;

        cout << "Ingresa valores para el arreglo A:" << endl;
        for (i = 0; i < mostrar; i++)
        {
            cout << "a[" << i << "]: ";
            cin >> a[i];
        }
        // Llenar el resto con ceros
        for (i = mostrar; i < N; i++)
        {
            a[i] = 0;
        }

        cout << "\nIngresa valores para el arreglo B:" << endl;
        for (i = 0; i < mostrar; i++)
        {
            cout << "b[" << i << "]: ";
            cin >> b[i];
        }
        // Llenar el resto con ceros
        for (i = mostrar; i < N; i++)
        {
            b[i] = 0;
        }
        break;

    case 3:
    default:
        // Opción 3: Cálculo predeterminado
        cout << "\nUsando cálculo predeterminado..." << endl;
        for (i = 0; i < N; i++)
        {
            a[i] = i * 10;
            b[i] = (i + 3) * 3.7;
        }
        break;
    }

    int pedazos = chunk;

    cout << "\n--- REALIZANDO SUMA EN PARALELO ---" << endl;

    // For paralelo con OpenMP
#pragma omp parallel for \
    shared(a, b, c, pedazos) private(i) \
    schedule(static, pedazos)

    for (i = 0; i < N; i++)
        c[i] = a[i] + b[i];

    cout << "Suma completada!\n" << endl;

    // Imprimir resultados para verificar
    cout << "==================================================" << endl;
    cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo A: " << endl;
    imprimeArreglo(a);

    cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo B: " << endl;
    imprimeArreglo(b);

    cout << "\nImprimiendo los primeros " << mostrar << " valores del arreglo C (A+B): " << endl;
    imprimeArreglo(c);
    cout << "==================================================" << endl;

    // Verificación adicional: mostrar algunos ejemplos de la suma
    cout << "\nVerificación de algunas sumas:" << endl;
    for (int x = 0; x < 5 && x < N; x++)
    {
        cout << "a[" << x << "] + b[" << x << "] = " << a[x] << " + " << b[x] << " = " << c[x] << endl;
    }

    return 0;
}

void imprimeArreglo(float* d)
{
    for (int x = 0; x < mostrar; x++)
        cout << d[x] << " - ";
    cout << endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
