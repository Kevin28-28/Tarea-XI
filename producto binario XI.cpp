#include <iostream>
#include <fstream>

using namespace std;


struct Producto {
    int codigo;
    char nombre[30];
    char categoria[20];
    int stock;
    float precio;
    bool activo;
};

void menu();
void registrarProducto();
void listarProducto();
void mostrarEncabezado();
void pausarSistema();

int main() {
    menu();
    return 0;
}

void menu() {
    int opcion;
    do {
        cout << "\n==============================";
        cout << "\n  SISTEMA DE PRODUCTOS";
        cout << "\n Kevin Andres Rivas Velásquez";     
        cout << "\n==============================";

        cout << "\n1. Registrar producto";
        cout << "\n2. listar producto";
        cout << "\n3. Salir";
        cout << "\n\nSeleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1:
                registrarProducto();
                break;
            case 2:
                listarProducto();            
                break;
            case 3:
                cout << "\nPrograma finalizado.\n";
                break;
            default:
                cout << "\nOpcion invalida.\n";
        }
    } while(opcion != 3);
}

void registrarProducto() {
    Producto producto;
    ofstream archivo("producto.dat", ios::binary | ios::app);

    if(!archivo) {
        cout << "\nError al abrir el archivo.\n";
        return;
    }

    cout << "\n========== REGISTRO ==========";
    cout << "\nCodigo: ";
    cin >> producto.codigo;
    cin.ignore();

    cout << "Nombre: ";
    cin.getline(producto.nombre, 30);
    cout << "categoría: ";
    cin.getline(producto.categoria, 20);
    cout << "stock: ";
    cin >> producto.stock; 
    cout << "Precio: ";
    cin >> producto.precio;

    // Escritura binaria
    archivo.write((char*)&producto, sizeof(producto));
    archivo.close();
    cout << "\nProducto registrada correctamente.\n";
}

void listarProducto() {
    Producto m;
    ifstream archivo("producto.dat", ios::binary);
    if(!archivo) {
        cout << "\nNo existe informacion almacenada.\n";
        return;
    }

    cout << "\n========== LISTADO ==========\n";
    while(archivo.read((char*)&m, sizeof(m))) {

        cout << "\n-------------------------";
        cout << "\ncodigo: " << m.codigo;
        cout << "\nNombre: " << m.nombre;
        cout << "\nCategitia: " << m.categoria;
        cout << "\nStock: " << m.stock;
        cout << "\nPrecio: Q." << m.precio << " ";
        cout << "\n-------------------------\n";
    }
    archivo.close();
}