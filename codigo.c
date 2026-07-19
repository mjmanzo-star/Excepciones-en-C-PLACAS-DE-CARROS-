
#include <iostream>
#include <stdlib.h>
#include <string>

using namespace std;

struct Vehiculo {
    char placa[9];
    char color[30];
    char modelo[20];
    int anio;
};

const int MAX = 50;
Vehiculo lista[MAX];
int total = 0;

int esLetraProvinciaValida(char letra) {
    if (letra >= 'a' && letra <= 'z')
        letra = letra - 32;

    if (letra == 'A' || letra == 'B' || letra == 'C' || letra == 'E' ||
        letra == 'G' || letra == 'H' || letra == 'I' || letra == 'J' ||
        letra == 'K' || letra == 'L' || letra == 'M' || letra == 'N' ||
        letra == 'O' || letra == 'P' || letra == 'Q' || letra == 'R' ||
        letra == 'S' || letra == 'T' || letra == 'U' || letra == 'V' ||
        letra == 'W' || letra == 'X' || letra == 'Y' || letra == 'Z')
        return 1;
    return 0;
}


void validarPlaca(char p[]) {
    if (strlen(p) != 8) {
        throw string("PLACA INVALIDA: Debe tener 8 caracteres. Ej: ABC-1234");
    }
    if (!esLetraProvinciaValida(p[0])) {
        throw string("PLACA INVALIDA: La primera letra no corresponde a ninguna provincia de Ecuador");
    }
    for (int i = 0; i < 3; i++) {
        if (!((p[i] >= 65 && p[i] <= 90) || (p[i] >= 97 && p[i] <= 122))) {
            throw string("PLACA INVALIDA: Las 3 primeras posiciones deben ser letras");
        }
    }
    if (p[3] != 45) { 
        throw string("PLACA INVALIDA: Debe incluir un guion '-' en la posicion 4");
    }
    for (int i = 4; i < 8; i++) {
        if (!(p[i] >= 48 && p[i] <= 57)) {
            throw string("PLACA INVALIDA: Las ultimas 4 posiciones deben ser numeros");
        }
    }
    for (int i = 0; i < total; i++) {
        if (strcmp(lista[i].placa, p) == 0) {
            throw string("PLACA INVALIDA: Ya se encuentra registrada");
        }
    }
}

void validarSoloLetras(char texto[]) {
    for (size_t i = 0; i < strlen(texto); i++) {
        if (!((texto[i] >= 'A' && texto[i] <= 'Z') || (texto[i] >= 'a' && texto[i] <= 'z'))) {
            throw string("Dato invalido: Solo se permiten letras");
        }
    }
}

void validarModelo(char m[]) {
    for (size_t i = 0; i < strlen(m); i++) {
        if (m[i] >= 'a' && m[i] <= 'z')
            m[i] = m[i] - 32;
    }
    if (!(strcmp(m, "CARRO") == 0 || strcmp(m, "AUTOMOVIL") == 0 ||
          strcmp(m, "VOLQUETA") == 0 || strcmp(m, "CAMIONETA") == 0 ||
          strcmp(m, "BUS") == 0 || strcmp(m, "TRAILER") == 0)) {
        throw string("Modelo no valido: CARRO, AUTOMOVIL, VOLQUETA, CAMIONETA, BUS, TRAILER");
    }
}

void validarAnio(int a) {
    if (a < 1980 || a > 2026) {
        throw string("Anio no valido: Debe estar entre 1980 y 2026");
    }
}

void ingresar() {
    if (total >= MAX) {
        cout << "No hay espacio disponible" << endl;
        return;
    }

    Vehiculo v;
    bool correcto;

    
    do {
        correcto = true;
        try { 
            cout << "\nIngrese la placa: ";
            cin >> v.placa;
            for (size_t i = 0; i < strlen(v.placa); i++) {
                if (v.placa[i] >= 'a' && v.placa[i] <= 'z')
                    v.placa[i] = v.placa[i] - 32;
            }
            validarPlaca(v.placa); 
        } 
        catch (const string& error) { 
            cout << error << endl;
            correcto = false;
        }
    } while (!correcto);

    
    do {
        correcto = true;
        try {
            cout << "Ingrese el color: ";
            cin >> v.color;
            validarSoloLetras(v.color);
        } 
        catch (const string& error) {
            cout << error << endl;
            correcto = false;
        }
    } while (!correcto);

   
    do {
        correcto = true;
        try {
            cout << "Ingrese el modelo: ";
            cin >> v.modelo;
            validarModelo(v.modelo);
        } 
        catch (const string& error) {
            cout << error << endl;
            correcto = false;
        }
    } while (!correcto);

    
    do {
        correcto = true;
        try {
            cout << "Ingrese el anio: ";
            if (!(cin >> v.anio)) {
                cin.clear();
                while (cin.get() != '\n');
                throw string("Solo se permiten numeros");
            }
            validarAnio(v.anio);
        } 
        catch (const string& error) {
            cout << error << endl;
            correcto = false;
        }
    } while (!correcto);

    lista[total] = v;
    total++;
    cout << "\nVehiculo registrado correctamente" << endl;
}

void buscar() {
    if (total == 0) {
        cout << "\nNo hay de vehiculos registrados" << endl;
        return;
    }
    char placa[9];
    int encontrado = 0;
    cout << "\nIngrese la placa a buscar: ";
    cin >> placa;
    
    for (size_t i = 0; i < strlen(placa); i++) {
        if (placa[i] >= 'a' && placa[i] <= 'z')
            placa[i] = placa[i] - 32;
    }
    
    for (int i = 0; i < total; i++) {
        if (strcmp(lista[i].placa, placa) == 0) {
            encontrado = 1;
            cout << "\n--- Vehiculo encontrado ---" << endl;
            cout << "Placa: " << lista[i].placa << endl;
            cout << "Color: " << lista[i].color << endl;
            cout << "Modelo: " << lista[i].modelo << endl;
            cout << "Anio: " << lista[i].anio << endl;
            break;
        }
    }
    if (!encontrado)
        cout << "\nNo existe vehiculo con esa placa" << endl;
}

void ordenar() {
    if (total < 2) {
        cout << "\nNo hay suficientes registros para ordenar" << endl;
        return;
    }
    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            if (strcmp(lista[j].placa, lista[j + 1].placa) > 0) {
                Vehiculo aux = lista[j];
                lista[j] = lista[j + 1];
                lista[j + 1] = aux;
            }
        }
    }
    cout << "\n--- Lista ordenada alfabeticamente por placa ---" << endl;
}

void imprimir() {
    if (total == 0) {
        cout << "\nLista vacia" << endl;
        return;
    }
    cout << "\n--- LISTA DE VEHICULOS ---" << endl;
    for (int i = 0; i < total; i++) {
        cout << i + 1 << ". Placa: " << lista[i].placa 
             << " | Color: " << lista[i].color 
             << " | Modelo: " << lista[i].modelo 
             << " | Anio: " << lista[i].anio << endl;
    }
}

int main() {
    int opcion;
    do {
        cout << "\n===== MENU PRINCIPAL =====" << endl;
        cout << "1. Ingresar vehiculo" << endl;
        cout << "2. Buscar por placa" << endl;
        cout << "3. Ordenar por placa" << endl;
        cout << "4. Imprimir lista" << endl;
        cout << "5. Salir" << endl;
        cout << "Elija una opcion: ";
        
        if (!(cin >> opcion)) {
            cout << "Ingrese solo numeros" << endl;
            cin.clear();
            while (cin.get() != '\n');
            opcion = 0;
            continue;
        }

        switch (opcion) {
            case 1: ingresar(); break;
            case 2: buscar(); break;
            case 3: ordenar(); break;
            case 4: imprimir(); break;
            case 5: cout << "\nPrograma finalizado" << endl; break;
            default: cout << "Opcion no valida" << endl;
        }
    } while (opcion != 5);
    return 0;
}
