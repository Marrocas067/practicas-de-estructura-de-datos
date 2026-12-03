
// La funcion de este codigo es poder realizar una lista de calificaciones registrando
// alumnos, calificaciones y promedios.

// create by Marrocas_067

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// PROTOTIPOS DE LAS FUNCIONES

void mostrarMenu();
int leerEntero(string mensaje, int min, int max);
float leerCalificacion(int numero);
float calcularPromedio(float suma, int n);
string obtenerEstado(float promedio);
void registrarEstudiante();


int main() {

    int option;

    do {

        mostrarMenu();

        option = leerEntero("Ingrese una opcion: ", 1, 3);

        switch (option) {

            case 1:
                registrarEstudiante();
                break;

            case 2:

                cout << "\n=== INFORMACION DEL PROGRAMA ===" << endl;
                cout << "Este programa permite registrar los datos de un estudiante." << endl;
                cout << "Permite ingresar una cantidad variable de calificaciones," << endl;
                cout << "calcular el promedio, contar aprobadas y reprobadas," << endl;
                cout << "y encontrar la calificacion mas alta y mas baja." << endl;
                cout << "Las calificaciones de 6 a 10 se consideran aprobatorias." << endl;

                break;

            case 3:

                cout << "Saliendo del programa..." << endl;

                break;
        }

    } while (option != 3);

    return 0;
}


// DEFINICION DE LAS FUNCIONES


// 1. Funcion para mostrar el menu
void mostrarMenu() {

    cout << "\nSistema de calificaciones escolares" << endl;
    cout << "1. Ingresar calificaciones" << endl;
    cout << "2. Ver informacion del programa" << endl;
    cout << "3. Salir" << endl;

}


// 2. Funcion para solicitar y validar numeros enteros
int leerEntero(string mensaje, int min, int max) {

    int valor;

    cout << mensaje;

    while (!(cin >> valor) || valor < min || valor > max) {

        cout << "Entrada invalida. Ingrese un numero entero entre "
             << min << " y " << max << ": ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    }

    return valor;

}


// 3. Funcion para solicitar y validar calificaciones
float leerCalificacion(int numero) {

    float calificacion;

    cout << "Ingrese la calificacion #" << numero << ": ";

    while (!(cin >> calificacion) || calificacion < 0 || calificacion > 10) {

        cout << "Calificacion invalida. Debe ser un numero entre 0 y 10: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    }

    return calificacion;

}


// 4. Funcion para calcular el promedio
float calcularPromedio(float suma, int n) {

    return suma / n;

}


// 5. Funcion para determinar el estado del estudiante
string obtenerEstado(float promedio) {

    if (promedio >= 9) {

        return "EXCELENTE";

    }
    else if (promedio >= 6) {

        return "APROBADO";

    }
    else {

        return "REPROBADO";

    }

}


// 6. Funcion para registrar un estudiante
void registrarEstudiante() {

    string nombres;
    string apellidos;

    int edad;
    int cantidad_de_calificaciones;

    float calificacion;
    float suma = 0;
    float promedio;

    float calificacion_mayor = 0;
    float calificacion_menor = 10;

    int aprobadas = 0;
    int reprobadas = 0;


    // CAPTURAR LOS DATOS DEL ALUMNO

    cout << "\nNombre del alumno: ";
    cin >> nombres;

    cout << "Apellido del alumno: ";
    cin >> apellidos;

    edad = leerEntero("Edad: ", 10, 100);


    // CAPTURAR LAS CALIFICACIONES

    cantidad_de_calificaciones = leerEntero(
        "Ingrese la cantidad de calificaciones: ",
        1,
        numeric_limits<int>::max()
    );


    for (int i = 0; i < cantidad_de_calificaciones; i++) {

        calificacion = leerCalificacion(i + 1);

        suma += calificacion;


        // CONTAR APROBADAS Y REPROBADAS

        if (calificacion < 6) {

            reprobadas++;

        }
        else {

            aprobadas++;

        }


        // ENCONTRAR CALIFICACION MAYOR

        if (calificacion > calificacion_mayor) {

            calificacion_mayor = calificacion;

        }


        // ENCONTRAR CALIFICACION MENOR

        if (calificacion < calificacion_menor) {

            calificacion_menor = calificacion;

        }

    }


    // CALCULAR EL PROMEDIO

    promedio = calcularPromedio(suma, cantidad_de_calificaciones);


 // MOSTRAR RESUMEN

cout << "\n\033[1;33m===== RESUMEN =====\033[0m" << endl;

cout << "\033[36mEstudiante: \033[0m"
     << nombres << " " << apellidos << endl;

cout << "\033[36mEdad: \033[0m"
     << edad << " años" << endl;

cout << "\033[36mPromedio: \033[0m"
     << "\033[32m" << promedio << "\033[0m" << endl;

cout << "\033[36mEstado: \033[0m"
     << "\033[32m" << obtenerEstado(promedio) << "\033[0m" << endl;

cout << "\033[36mCalificacion mas alta: \033[0m"
     << calificacion_mayor << endl;

cout << "\033[36mCalificacion mas baja: \033[0m"
     << calificacion_menor << endl;

cout << "\033[36mCalificaciones aprobatorias: \033[0m"
     << aprobadas << endl;

cout << "\033[36mCalificaciones reprobatorias: \033[0m"
     << "\033[31m" << reprobadas << "\033[0m" << endl;
}
