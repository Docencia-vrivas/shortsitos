#include <iostream>
using namespace std;
const int MAX_SHORTSITOS = 100;

// Datos de un Shortsito. 
struct Shortsito {
    string titulo;
    int duracion;
};

// Ejercicio 2: añade un Shortsito al final del vector si queda capacidad.
/**
 * Añade un Shortsito al final del vector dinámico.
 *
 * @param vector Vector donde se almacenarán los Shortsitos.
 * @param cantidad Cantidad actual de elementos. Se incrementa al añadir uno.
 * @param nuevo Shortsito que se copiará al final del vector.
 */
void aniadirShortsito(Shortsito vector[], int& cantidad, const Shortsito& nuevo) {
    vector[cantidad] = nuevo;
    cantidad++;
}

// Ejercicio 3: muestra un vector contiguo de Shortsito.
/**
 * Muestra por consola todos los Shortsitos de un vector contiguo.
 *
 * @param vector Vector de Shortsitos que se va a mostrar.
 * @param cantidad Número de elementos válidos contenidos en el vector.
 */
void mostrarShortsitos(const Shortsito vector[], int cantidad) {
    for (int i = 0; i < cantidad; i++) {
        cout << "[" << i << "] Titulo: " << vector[i].titulo
             << " | Duracion: " << vector[i].duracion << " segundos"
             << endl;
    }
}

/**
 * Muestra por consola una etiqueta y la información de un puntero.
 *
 * @param etiqueta Texto que se imprimirá antes de la información del puntero.
 * @param puntero Puntero al Shortsito que se va a mostrar; puede ser nullptr.
 */
void mostrarPuntero(const string& etiqueta, const Shortsito* puntero) {
    cout << etiqueta;
    if (puntero == nullptr) {
        cout << "puntero nulo" << endl;
    } else {
        cout << "direccion " << static_cast<const void*>(puntero)
             << " | Titulo: " << puntero->titulo
             << " | Duracion: " << puntero->duracion << " segundos" << endl;
    }
}

// Los vectores de punteros no son vectores contiguos de Shortsito;
// por eso necesitan su propia funcion de impresion.
/**
 * Muestra por consola los Shortsitos referenciados por un vector de punteros.
 *
 * @param punteros Vector de punteros a los Shortsitos que se van a mostrar.
 * @param cantidad Número de punteros válidos contenidos en el vector.
 */
void mostrarVectorPunteros(Shortsito* const punteros[], int cantidad) {
    if (cantidad == 0) {
        cout << "(no hay elementos)" << endl;
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        cout << "[" << i << "] Titulo: " << punteros[i]->titulo
             << " | Duracion: " << punteros[i]->duracion << " segundos" << endl;
    }
}

int main() {
    int cantidadSolicitada;
    cout << "Cuantos Shortsitos vas a reservar? ";
    cin >> cantidadSolicitada;
    // Ejercicio 1: vector dinamico con capacidad doble de la cantidad solicitada.
    Shortsito* shortsitos = new Shortsito[cantidadSolicitada * 2];
    int numShortsitos = 0;
    cout << "Se ha reservado memoria para " << cantidadSolicitada * 2 << " Shortsitos." << endl;
    aniadirShortsito(shortsitos, numShortsitos, {"Mi mamá me mima", 15});
    aniadirShortsito(shortsitos, numShortsitos, {"Dura 28 segs", 28});
    aniadirShortsito(shortsitos, numShortsitos, {"Dura 4 segs", 4});
    aniadirShortsito(shortsitos, numShortsitos, {"Dura 14 segs", 14});


    cout << endl << "--- Ejercicio 3: Shortsitos introducidos ---" << endl;
    mostrarShortsitos(shortsitos, numShortsitos);

    cout << endl << "--- Ejercicio 4: Shortsito mas corto y mas largo ---" << endl;
    Shortsito* masCorto=&shortsitos[0];
    Shortsito* masLargo=&shortsitos[0];
    for (int i = 1; i < numShortsitos; i++) {
        if (shortsitos[i].duracion < masCorto->duracion) {
            masCorto = &shortsitos[i];
        }
        if (shortsitos[i].duracion > masLargo->duracion) { 
            masLargo = &shortsitos[i]; 
        }
    }
    cout << "Mas corto: Titulo: " << masCorto->titulo
         << " | Duracion: " << masCorto->duracion << " segundos" << endl;
    cout << "Mas largo: Titulo: " << masLargo->titulo
         << " | Duracion: " << masLargo->duracion << " segundos" << endl;

    cout << endl << "--- Ejercicio 5: filtrar por inicial del titulo ---" << endl;
    char inicial;
    cout << "Caracter inicial: ";
    cin >> inicial;
    int cantidadPorInicial;
    // Contar cuantos Shortsitos cumplen la condicion
    cantidadPorInicial = 0;
    for (int i = 0; i < numShortsitos; i++) {
        if (shortsitos[i].titulo[0] == inicial) {
            cantidadPorInicial++;
        }
    }
    // Crear un vector dinamico para los Shortsitos filtrados
    Shortsito* porInicial = new Shortsito[cantidadPorInicial];
    int indice = 0;
    for (int i = 0; i < numShortsitos; i++) {
        if (shortsitos[i].titulo[0] == inicial) {
            porInicial[indice++] = shortsitos[i];
        }
    }
    mostrarShortsitos(porInicial, cantidadPorInicial);
    delete[] porInicial;

    cout << endl << "--- Ejercicio 6: busqueda de titulo existente e inexistente ---" << endl;
        
    Shortsito* encontrado ;
    string tituloExistente = "Dura 28 segs";
    for (int i = numShortsitos - 1; i >= 0; i--) {
        if (shortsitos[i].titulo == tituloExistente ) {
            encontrado = &shortsitos[i]; 
        }
    }
    if( encontrado ) {
        mostrarPuntero("Titulo existente: ", encontrado);
    }
    string tituloAusente = "__titulo_inexistente__";
    Shortsito* noEncontrado=nullptr;
    for (int i = numShortsitos - 1; i >= 0; i--) {
        if (shortsitos[i].titulo == tituloAusente) { 
            noEncontrado = &shortsitos[i]; 
        }
    }
    if( !encontrado ) {
        mostrarPuntero("Titulo inexistente: ", noEncontrado);
    } else {
        cout << "Titulo inexistente: puntero nulo" << endl;
    }

    cout << endl << "--- Ejercicio 7: busqueda por posicion ---" << endl;
    int posicionValida = 1;
    Shortsito* punteroValido = nullptr;
    if (posicionValida >= 0 && posicionValida < numShortsitos) {
        punteroValido = &shortsitos[posicionValida];
    }
    mostrarPuntero("Posicion valida: ", punteroValido);
    int posicionInvalida = numShortsitos; // fuera de rango
    Shortsito* punteroInvalido = nullptr;
    if (posicionInvalida >= 0 && posicionInvalida < numShortsitos) {
        punteroInvalido = &shortsitos[posicionInvalida];
    }
    mostrarPuntero("Posicion invalida: ", punteroInvalido);
   

    cout << endl << "--- Ejercicio 8: posicion de un puntero ---" << endl;

    Shortsito* punteroExiste=&shortsitos[1];
    int posicionExiste=-1;
     for (int i = 0; i < numShortsitos; i++) {
        if (punteroExiste == &shortsitos[i]) {
            posicionExiste = i;
        };
    }
    cout << "Posicion del elemento existente: "
             << posicionExiste << endl;

    Shortsito* punteroNoExiste=new Shortsito{"No existe", 0};
    int posicionNoExiste=-1;
    for (int i = 0; i < numShortsitos; i++) {
        if (punteroNoExiste == &shortsitos[i]) {
            posicionNoExiste = i;
        };
    }
    cout << "Posicion del elemento inexistente: "
             << posicionNoExiste << endl;
    delete punteroNoExiste;


    cout << endl << "--- Ejercicio 9: punteros ordenados alfabeticamente ---" << endl;
    Shortsito *porTitulo[MAX_SHORTSITOS];
    for (int i = 0; i < numShortsitos; i++) {
        porTitulo[i] = &shortsitos[i];
    }

    // Ordenacion por seleccion
    for (int i = 0; i < numShortsitos-1; i++) {
        int pos=i;
        for( int j=i+1; j<numShortsitos; j++ ) {
            if( porTitulo[j]->titulo < porTitulo[pos]->titulo ) {
                pos = j;
            }
        }
        cout << "Más pequeño es " << porTitulo[pos]->titulo << endl;
        Shortsito* temp = porTitulo[i];
        porTitulo[i] = porTitulo[pos];
        porTitulo[pos] = temp;
    }
    
    mostrarVectorPunteros(porTitulo, numShortsitos);
  
    cout << endl << "--- Ejercicio 10: punteros ordenados por duracion ---" << endl;
        Shortsito *porDuracion[MAX_SHORTSITOS];
    for (int i = 0; i < numShortsitos; i++) {
        porDuracion[i] = &shortsitos[i];
    }

    // Ordenacion por seleccion
    for (int i = 0; i < numShortsitos-1; i++) {
        int pos = i;
        for( int j=i+1; j<numShortsitos; j++ ) {
            if( porDuracion[j]->duracion < porDuracion[pos]->duracion ) {
                pos = j;
            }
        }
        Shortsito* temp = porDuracion[i];
        porDuracion[i] = porDuracion[pos];
        porDuracion[pos] = temp;
    }

    mostrarVectorPunteros(porDuracion, numShortsitos);

    cout << endl << "--- Ejercicio 11: filtro lineal por duracion ---" << endl;
    int limite;
    cout << "Duracion maxima en segundos: ";
    cin >> limite;
    int cantidadFiltrada=0;
    
    for (int i = 0; i < numShortsitos; i++) {
        if (shortsitos[i].duracion <= limite) cantidadFiltrada++;
    }

    Shortsito *filtrados[MAX_SHORTSITOS];
    int destino = 0;
    for (int i = 0; i < numShortsitos; i++) {
        if (shortsitos[i].duracion <= limite) filtrados[destino++] = &shortsitos[i];
    }
    
    mostrarVectorPunteros(filtrados, cantidadFiltrada);

    cout << endl << "--- Ejercicio 12: filtro con busqueda dicotomica ---" << endl;
    int inicio = 0;
    int fin = numShortsitos;
    while (inicio < fin) {
        int medio = inicio + (fin - inicio) / 2;
        if (porDuracion[medio]->duracion <= limite)
            inicio = medio + 1;
        else
            fin = medio;
    }

    int cantidadResultado = inicio ;
    Shortsito *resultado[MAX_SHORTSITOS];
    for (int i = 0; i < cantidadResultado; i++) {
        resultado[i] = porDuracion[i];
    }

    mostrarVectorPunteros(resultado, cantidadResultado);
    delete[] shortsitos;
    return 0;
}
