#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Estructura de productos
struct Producto {
    int codigo;
    string nombre;
    string categoria;
    double precio;
    bool disponible;
};

// Arreglo dinamico
Producto* productos = nullptr;
int cantidadProductos = 0;

// Funcion para agregar productos
void agregarProducto() {

    Producto nuevo;

    cout << "\n--- REGISTRAR PRODUCTO ---\n";

    cout << "Codigo: ";
    cin >> nuevo.codigo;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Nombre: ";
    getline(cin, nuevo.nombre);

    cout << "Categoria: ";
    getline(cin, nuevo.categoria);

    cout << "Precio: ";
    cin >> nuevo.precio;

    int opcion;
    cout << "Disponible? (1 = Si, 0 = No): ";
    cin >> opcion;

    nuevo.disponible = (opcion == 1);

    // Crear un nuevo arreglo con mayor capacidad
    Producto* nuevoArreglo = new Producto[cantidadProductos + 1];

    // Copiar los productos anteriores
    for (int i = 0; i < cantidadProductos; i++) {
        nuevoArreglo[i] = productos[i];
    }

    // Agregar el nuevo producto
    nuevoArreglo[cantidadProductos] = nuevo;

    // Liberar la memoria anterior
    delete[] productos;

    // Actualizar el arreglo
    productos = nuevoArreglo;
    cantidadProductos++;

    cout << "\nProducto registrado correctamente.\n";
}

// Funcion para mostrar productos
void mostrarProductos() {

    cout << "\n--- LISTA DE PRODUCTOS ---\n";

    if (cantidadProductos == 0) {
        cout << "No hay productos registrados.\n";
        return;
    }

    for (int i = 0; i < cantidadProductos; i++) {

        cout << "\nCodigo: " << productos[i].codigo;
        cout << "\nNombre: " << productos[i].nombre;
        cout << "\nCategoria: " << productos[i].categoria;
        cout << "\nPrecio: " << fixed << setprecision(2)
            << productos[i].precio;

        cout << "\nDisponibilidad: ";

        if (productos[i].disponible) {
            cout << "Disponible";
        }
        else {
            cout << "No disponible";
        }

        cout << "\n-------------------------\n";
    }
}

// Menu principal
int main() {

    int opcion;

    do {

        cout << "\n================================\n";
        cout << " SISTEMA DE GESTION DE CAFETERIA\n";
        cout << "================================\n";
        cout << "1. Registrar producto\n";
        cout << "2. Mostrar productos\n";
        cout << "3. Salir\n";
        cout << "Seleccione una opcion: ";

        cin >> opcion;

        switch (opcion) {

        case 1:
            agregarProducto();
            break;

        case 2:
            mostrarProductos();
            break;

        case 3:
            cout << "\nSaliendo del sistema...\n";
            break;

        default:
            cout << "\nOpcion incorrecta.\n";
        }

    } while (opcion != 3);

    // Liberar memoria
    delete[] productos;

    return 0;
}