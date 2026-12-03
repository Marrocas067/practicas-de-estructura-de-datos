//La funcion de este codigo es poder realizar un cajero automatico
// simulando el funcionamiento de un banco, permitiendo consultar saldo,
// depositar, retirar y realizar retiros rapidos.


#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Prototipos de funciones
bool validarPIN();
void mostrarMenu();
void consultarSaldo(float saldo);
float depositar(float saldo);
float retirar(float saldo);
void retirosRapidos(float saldo);
float leerCantidad(string mensaje, float minimo, float maximo);

// Funcion principal
int main() {
    float saldo = 5000.00;
    int opcion;

    // Validar PIN
    if (!validarPIN()) {
        cout << "\nTARJETA BLOQUEADA. Consulte con su banco.\n";
        return 0;
    }

    cout << "\nAcceso autorizado. Bienvenido al cajero automatico.\n";

    // Menu principal
    do {
        mostrarMenu();
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                consultarSaldo(saldo);
                break;

            case 2:
                saldo = depositar(saldo);
                break;

            case 3:
                saldo = retirar(saldo);
                break;

            case 4:
                retirosRapidos(saldo);
                break;

            case 5:
                cout << "\nGracias por utilizar nuestro cajero.\n";
                break;

            default:
                cout << "\nError: opcion no valida. Intente nuevamente.\n";
        }

    } while (opcion != 5);

    return 0;
}

// Funcion para validar el PIN
bool validarPIN() {
    int pin;
    int intentos = 3;

    while (intentos > 0) {
        cout << "\nIngrese su PIN: ";
        cin >> pin;

        if (pin == 1234) {
            return true;
        }

        intentos--;

        cout << "PIN incorrecto.";

        if (intentos > 0) {
            cout << " Intentos restantes: " << intentos << endl;
        }
    }

    return false;
}

// Funcion para mostrar el menu
void mostrarMenu() {
    cout << "\n========== CAJERO AUTOMATICO ==========\n";
    cout << "1. Consultar saldo\n";
    cout << "2. Depositar dinero\n";
    cout << "3. Retirar dinero\n";
    cout << "4. Retiros rapidos\n";
    cout << "5. Salir\n";
    cout << "=======================================\n";
}

// Funcion para consultar saldo
void consultarSaldo(float saldo) {
    cout << fixed << setprecision(2);

    cout << "\nSu saldo actual es: $" << saldo << endl;
}

// Funcion para depositar dinero
float depositar(float saldo) {
    float cantidad;

    cantidad = leerCantidad(
        "\nIngrese la cantidad a depositar: $",
        0.01,
        10000.00
    );

    if (cantidad <= 0 || cantidad > 10000) {
        cout << "Error: el deposito debe ser mayor a cero "
             << "y no exceder $10,000.00.\n";
        return saldo;
    }

    saldo += cantidad;

    cout << fixed << setprecision(2);
    cout << "\nDeposito realizado exitosamente.\n";
    cout << "Cantidad depositada: $" << cantidad << endl;
    cout << "Nuevo saldo: $" << saldo << endl;

    return saldo;
}

// Funcion para retirar dinero
float retirar(float saldo) {
    float cantidad;
    float comision = 0;

    cout << "\nIngrese la cantidad que desea retirar: $";
    cin >> cantidad;

    if (cantidad <= 0) {
        cout << "Error: el retiro debe ser mayor a cero.\n";
        return saldo;
    }

    if (static_cast<int>(cantidad) % 100 != 0 ||
        cantidad != static_cast<int>(cantidad)) {
        cout << "Error: el retiro debe ser multiplo de $100.\n";
        return saldo;
    }

    if (cantidad < 1000) {
        comision = 15.00;
    }

    if (cantidad + comision > saldo) {
        cout << "Error: saldo insuficiente para cubrir "
             << "el retiro y la comision.\n";
        return saldo;
    }

    saldo -= (cantidad + comision);

    cout << fixed << setprecision(2);
    cout << "\nRetiro realizado exitosamente.\n";
    cout << "Cantidad retirada: $" << cantidad << endl;
    cout << "Comision: $" << comision << endl;
    cout << "Nuevo saldo: $" << saldo << endl;

    return saldo;
}

// Funcion para mostrar los retiros rapidos
void retirosRapidos(float saldo) {
    float cantidad;
    float comision;

    cout << fixed << setprecision(2);

    cout << "\n========== RETIROS RAPIDOS ==========\n";
    cout << "Monto\t\tComision\tDisponibilidad\n";
    cout << "-------------------------------------\n";

    for (cantidad = 500; cantidad <= 3000; cantidad += 500) {

        if (cantidad < 1000) {
            comision = 15.00;
        } else {
            comision = 0.00;
        }

        cout << "$" << cantidad << "\t\t$" << comision << "\t\t";

        if (cantidad + comision <= saldo) {
            cout << "Disponible\n";
        } else {
            cout << "No disponible\n";
        }
    }

    cout << "=====================================\n";
}

// Funcion para leer una cantidad
float leerCantidad(string mensaje, float minimo, float maximo) {
    float cantidad;

    cout << mensaje;
    cin >> cantidad;

    return cantidad;
}
