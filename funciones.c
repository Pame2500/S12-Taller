#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "funciones.h"

/* ---------- Manejo de archivos (genericos para cualquier registro) ---------- */

static int contarRegistros(const char *archivo, size_t tamRegistro) {
    FILE *f = fopen(archivo, "rb");
    long bytes;

    if (f == NULL) {
        return 0;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -1;
    }
    bytes = ftell(f);
    fclose(f);
    if (bytes < 0 || bytes % (long)tamRegistro != 0) {
        return -1;
    }
    return (int)(bytes / (long)tamRegistro);
}

/* Reserva memoria dinamica para todos los registros del archivo y los lee.
   Devuelve la cantidad leida; si no hay registros, *registros queda en NULL. */
static int cargarRegistros(const char *archivo, void **registros,
                           size_t tamRegistro) {
    FILE *f;
    int total = contarRegistros(archivo, tamRegistro);
    size_t leidos;

    *registros = NULL;
    if (total <= 0) {
        return 0;
    }

    f = fopen(archivo, "rb");
    if (f == NULL) {
        return 0;
    }

    *registros = malloc((size_t)total * tamRegistro);
    if (*registros == NULL) {
        fclose(f);
        return 0;
    }

    leidos = fread(*registros, tamRegistro, (size_t)total, f);
    fclose(f);
    return (int)leidos;
}

static int siguienteID(const char *archivo, size_t tamRegistro) {
    int total = contarRegistros(archivo, tamRegistro);

    if (total < 0 || total >= MAX_REGISTROS) {
        return -1;
    }
    return total + 1;
}

static int guardarNuevo(const char *archivo, void *registro,
                        size_t tamRegistro, int *id) {
    FILE *f;
    int nuevoID = siguienteID(archivo, tamRegistro);

    if (nuevoID < 0) {
        return 0;
    }

    f = fopen(archivo, "ab");
    if (f == NULL) {
        return 0;
    }

    *id = nuevoID;
    if (fwrite(registro, tamRegistro, 1, f) != 1) {
        fclose(f);
        return 0;
    }
    return fclose(f) == 0;
}

/* El primer campo de todos los registros es el ID (un int). */
static int actualizarRegistro(const char *archivo, const void *registro,
                              size_t tamRegistro, int id) {
    FILE *f = fopen(archivo, "rb+");
    unsigned char *buffer;
    long posicion = 0;
    int encontrado = 0;

    if (f == NULL) {
        return 0;
    }

    buffer = malloc(tamRegistro);
    if (buffer == NULL) {
        fclose(f);
        return 0;
    }

    while (fread(buffer, tamRegistro, 1, f) == 1) {
        int registroID;
        memcpy(&registroID, buffer, sizeof(registroID));
        if (registroID == id) {
            if (fseek(f, posicion, SEEK_SET) == 0 &&
                fwrite(registro, tamRegistro, 1, f) == 1) {
                encontrado = 1;
            }
            break;
        }
        posicion += (long)tamRegistro;
    }

    free(buffer);
    fclose(f);
    return encontrado;
}

/* ---------- Vehiculos ---------- */

int cargarVehiculos(Vehiculo **vehiculos) {
    return cargarRegistros("vehiculos.dat", (void **)vehiculos, sizeof(Vehiculo));
}

int guardarVehiculo(Vehiculo *vehiculo) {
    if (vehiculo == NULL) {
        return 0;
    }
    return guardarNuevo("vehiculos.dat", vehiculo, sizeof(*vehiculo), &vehiculo->ID);
}

int actualizarVehiculo(const Vehiculo *vehiculo) {
    return vehiculo != NULL && actualizarRegistro(
        "vehiculos.dat", vehiculo, sizeof(*vehiculo), vehiculo->ID);
}

/* ---------- Clientes ---------- */

int cargarClientes(Cliente **clientes) {
    return cargarRegistros("clientes.dat", (void **)clientes, sizeof(Cliente));
}

int guardarCliente(Cliente *cliente) {
    if (cliente == NULL) {
        return 0;
    }
    return guardarNuevo("clientes.dat", cliente, sizeof(*cliente), &cliente->ID);
}

/* ---------- Ventas ---------- */

int cargarVentas(Venta **ventas) {
    return cargarRegistros("ventas.dat", (void **)ventas, sizeof(Venta));
}

int guardarVenta(Venta *venta) {
    if (venta == NULL) {
        return 0;
    }
    return guardarNuevo("ventas.dat", venta, sizeof(*venta), &venta->ID);
}

/* ---------- Busquedas ---------- */

int buscarVehiculoPorID(const Vehiculo *vehiculos, int total, int id) {
    for (int i = 0; i < total; i++) {
        if (vehiculos[i].ID == id) {
            return i;
        }
    }
    return -1;
}

int buscarClientePorCedula(const Cliente *clientes, int total, const char *cedula) {
    for (int i = 0; i < total; i++) {
        if (strcmp(clientes[i].cedula, cedula) == 0) {
            return i;
        }
    }
    return -1;
}

int buscarClientePorID(const Cliente *clientes, int total, int id) {
    for (int i = 0; i < total; i++) {
        if (clientes[i].ID == id) {
            return i;
        }
    }
    return -1;
}

/* Devuelve 1 si texto contiene patron sin distinguir mayusculas.
   Un patron vacio significa "sin preferencia". */
static int contieneTexto(const char *texto, const char *patron) {
    char t[TAM_NOMBRE];
    char p[TAM_NOMBRE];
    int i;

    if (*patron == '\0') {
        return 1;
    }
    for (i = 0; texto[i] != '\0' && i < TAM_NOMBRE - 1; i++) {
        t[i] = (char)tolower((unsigned char)texto[i]);
    }
    t[i] = '\0';
    for (i = 0; patron[i] != '\0' && i < TAM_NOMBRE - 1; i++) {
        p[i] = (char)tolower((unsigned char)patron[i]);
    }
    p[i] = '\0';

    return strstr(t, p) != NULL;
}

/* Guarda en resultados las posiciones de los vehiculos disponibles que cumplen
   las preferencias del cliente. estado: NUEVO, USADO o -1 si no importa. */
int buscarCoincidencias(const Vehiculo *vehiculos, int total, const char *tipo,
                        const char *marca, int estado, float precioMaximo,
                        int *resultados) {
    int cantidad = 0;

    for (int i = 0; i < total; i++) {
        if (vehiculos[i].disponible != DISPONIBLE) {
            continue;
        }
        if (!contieneTexto(vehiculos[i].tipo, tipo) ||
            !contieneTexto(vehiculos[i].marca, marca)) {
            continue;
        }
        if (estado != -1 && vehiculos[i].estado != estado) {
            continue;
        }
        if (vehiculos[i].precio > precioMaximo) {
            continue;
        }
        resultados[cantidad++] = i;
    }
    return cantidad;
}

/* Ordena las posiciones de menor a mayor precio (burbuja). */
void ordenarPorPrecio(const Vehiculo *vehiculos, int *indices, int cantidad) {
    for (int i = 0; i < cantidad - 1; i++) {
        for (int j = 0; j < cantidad - 1 - i; j++) {
            if (vehiculos[indices[j]].precio > vehiculos[indices[j + 1]].precio) {
                int auxiliar = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = auxiliar;
            }
        }
    }
}

/* ---------- Validaciones y utilidades ---------- */

int cedulaValida(const char *cedula) {
    if (strlen(cedula) != 10) {
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)cedula[i])) {
            return 0;
        }
    }
    return 1;
}

void obtenerFechaActual(char *destino, int tamano) {
    time_t ahora = time(NULL);
    struct tm *info = localtime(&ahora);
    strftime(destino, (size_t)tamano, "%d/%m/%Y %H:%M", info);
}
