#include <iostream>
#include <string>
#include <conio.h>
#include <limits>

using namespace std;

// ================= ESTRUCTURA =================
struct Cancion {
    string nombre;
    string artista;
    string duracion;

    Cancion* siguiente = NULL;
    Cancion* anterior = NULL;
};

// ================= CLASE PLAYLIST =================
class Playlist {

private:
    Cancion* inicio;

public:

    // Constructor
    Playlist() {
        inicio = NULL;
    }

    // Destructor -> libera memoria
    ~Playlist() {
        liberarMemoria();
    }

    // ================= VALIDAR TEXTO =================
    bool textoVacio(string texto) {

        for (int i = 0; i < texto.length(); i++) {

            if (texto[i] != ' ') {
                return false;
            }
        }

        return true;
    }

    // ================= AGREGAR CANCION =================
    void agregarCancion() {

        Cancion* nueva = new Cancion();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // VALIDAR NOMBRE
        do {

            cout << "\nNombre de la cancion: ";
            getline(cin, nueva->nombre);

            if (nueva->nombre.empty() || textoVacio(nueva->nombre)) {
                cout << "ERROR: El nombre no puede estar vacio.\n";
            }

        } while (nueva->nombre.empty() || textoVacio(nueva->nombre));

        // VALIDAR ARTISTA
        do {

            cout << "Artista: ";
            getline(cin, nueva->artista);

            if (nueva->artista.empty() || textoVacio(nueva->artista)) {
                cout << "ERROR: El artista no puede estar vacio.\n";
            }

        } while (nueva->artista.empty() || textoVacio(nueva->artista));

        // VALIDAR DURACION
        do {

            cout << "Duracion (Ejemplo 3:45): ";
            getline(cin, nueva->duracion);

            if (nueva->duracion.empty() || textoVacio(nueva->duracion)) {
                cout << "ERROR: La duracion no puede estar vacia.\n";
            }

        } while (nueva->duracion.empty() || textoVacio(nueva->duracion));

        // LISTA VACIA
        if (inicio == NULL) {

            inicio = nueva;

            nueva->siguiente = nueva;
            nueva->anterior = nueva;
        }
        else {

            Cancion* ultima = inicio->anterior;

            ultima->siguiente = nueva;
            nueva->anterior = ultima;

            nueva->siguiente = inicio;
            inicio->anterior = nueva;
        }

        cout << "\nCancion agregada correctamente.\n";
    }

    // ================= MOSTRAR LISTA =================
    void mostrarLista() {

        if (inicio == NULL) {

            cout << "\nLa playlist esta vacia.\n";
            return;
        }

        Cancion* actual = inicio;

        cout << "\n========== PLAYLIST ==========\n";

        do {

            cout << "\n-----------------------------\n";
            cout << "Cancion : " << actual->nombre << endl;
            cout << "Artista : " << actual->artista << endl;
            cout << "Duracion: " << actual->duracion << endl;

            actual = actual->siguiente;

        } while (actual != inicio);
    }

    // ================= REPRODUCIR =================
    void reproducir() {

        if (inicio == NULL) {

            cout << "\nLa playlist esta vacia.\n";
            return;
        }

        Cancion* actual = inicio;

        int tecla;

        do {

            system("cls");

            cout << "======= REPRODUCTOR =======\n\n";

            cout << "Reproduciendo:\n\n";

            cout << "Cancion : " << actual->nombre << endl;
            cout << "Artista : " << actual->artista << endl;
            cout << "Duracion: " << actual->duracion << endl;

            cout << "\nCONTROLES\n";
            cout << "Flecha Derecha  -> Siguiente cancion\n";
            cout << "Flecha Izquierda -> Cancion anterior\n";
            cout << "ESC -> Regresar al menu\n";

            tecla = _getch();

            // Flechas
            if (tecla == 0 || tecla == 224) {

                tecla = _getch();

                // DERECHA
                if (tecla == 77) {
                    actual = actual->siguiente;
                }

                // IZQUIERDA
                else if (tecla == 75) {
                    actual = actual->anterior;
                }
            }

        } while (tecla != 27);
    }

    // ================= LIBERAR MEMORIA =================
    void liberarMemoria() {

        if (inicio == NULL) {
            return;
        }

        Cancion* actual = inicio->siguiente;

        // Eliminar todos menos inicio
        while (actual != inicio) {

            Cancion* temp = actual;

            actual = actual->siguiente;

            delete temp;
        }

        // Eliminar inicio
        delete inicio;

        inicio = NULL;

        cout << "\nMemoria liberada correctamente.\n";
    }
};

// ================= VALIDAR MENU =================
int validarMenu() {

    int opcion;

    while (true) {

        cout << "\n========== MENU ==========\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";

        cin >> opcion;

        // Validar números
        if (cin.fail()) {

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "ERROR: Debe ingresar un numero.\n";
        }

        else if (opcion < 1 || opcion > 4) {

            cout << "ERROR: Opcion invalida.\n";
        }

        else {

            return opcion;
        }
    }
}

// ================= MAIN =================
int main() {

    Playlist playlist;

    int opcion;

    do {

        opcion = validarMenu();

        switch (opcion) {

        case 1:
            playlist.agregarCancion();
            break;

        case 2:
            playlist.mostrarLista();
            break;

        case 3:
            playlist.reproducir();
            break;

        case 4:
            cout << "\nSaliendo del programa...\n";
            break;
        }

    } while (opcion != 4);

    return 0;
}