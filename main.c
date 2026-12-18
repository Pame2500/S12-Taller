#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "funciones.h"

/* ---------- Lectura de datos por teclado ---------- */

static void leerLinea(char *destino, int tamano) {
    if (fgets(destino, tamano, stdin) == NULL) {
        printf("\nSe cerro la entrada de datos. Saliendo del programa.\n");
        exit(0);
    }
    if (strchr(destino, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    destino[strcspn(destino, "\n")] = '\0';
}

static void leerCadena(const char *mensaje, char *destino, int tamano) {
    do {
        printf("%s", mensaje);
        leerLinea(destino, tamano);
        if (*destino == '\0') {
            printf("  El dato no puede estar vacio.\n");
        }
    } while (*destino == '\0');
}

static int leerEntero(const char *mensaje, int minimo, int maximo) {
    char buffer[64];
    char *fin;
    long valor;
    int correcto = 0;

    do {
        printf("%s", mensaje);
        leerLinea(buffer, sizeof(buffer));
        valor = strtol(buffer, &fin, 10);
        if (fin == buffer || *fin != '\0' || valor < minimo || valor > maximo) {
            printf("  Valor invalido. Ingrese un numero entero entre %d y %d.\n",
                   minimo, maximo);
        } else {
            correcto = 1;
        }
    } while (!correcto);
    return (int)valor;
}

static float leerFloat(const char *mensaje, float minimo, float maximo) {
    char buffer[64];
    char *fin;
    double valor;
    int correcto = 0;

    do {
        printf("%s", mensaje);
        leerLinea(buffer, sizeof(buffer));
        valor = strtod(buffer, &fin);
        if (fin == buffer || *fin != '\0' || valor < minimo || valor > maximo) {
            printf("  Valor invalido. Ingrese un numero entre %.2f y %.2f.\n",
                   minimo, maximo);
        } else {
            correcto = 1;
        }
    } while (!correcto);
    return (float)valor;
}

static void leerCedula(char *destino) {
    char temporal[64];

    do {
        printf("Cedula (10 digitos): ");
        leerLinea(temporal, sizeof(temporal));
        if (!cedulaValida(temporal)) {
            printf("  La cedula debe tener exactamente 10 digitos.\n");
        }
    } while (!cedulaValida(temporal));
    strcpy(destino, temporal);
}

static int confirmar(const char *mensaje) {
    char respuesta[8];

    leerCadena(mensaje, respuesta, sizeof(respuesta));
    return tolower((unsigned char)respuesta[0]) == 's';
}

/* ---------- Presentacion de datos ---------- */

static void imprimirEncabezadoVehiculos(void) {
    printf("\n%-4s %-12s %-16s %-12s %-5s %-6s %-10s %-12s %-10s\n",
           "ID", "Marca", "Modelo", "Tipo", "Anio", "Estado", "Km",
           "Precio ($)", "Disponible");
    printf("---------------------------------------------------------------------------------------------\n");
}

static void imprimirVehiculo(const Vehiculo *v) {
    printf("%-4d %-12.12s %-16.16s %-12.12s %-5d %-6s %-10.0f %-12.2f %-10s\n",
           v->ID, v->marca, v->modelo, v->tipo, v->anio,
           v->estado == NUEVO ? "Nuevo" : "Usado",
           v->kilometraje, v->precio,
           v->disponible == DISPONIBLE ? "Si" : "Vendido");
}

/* ---------- Vehiculos ---------- */

static void registrarVehiculo(void) {
    Vehiculo v = {0};

    printf("\n--- Registrar vehiculo ---\n");
    leerCadena("Marca: ", v.marca, sizeof(v.marca));
    leerCadena("Modelo: ", v.modelo, sizeof(v.modelo));
    leerCadena("Tipo (camioneta, auto, SUV, furgoneta...): ", v.tipo, sizeof(v.tipo));
    v.anio = leerEntero("Anio (1990 - 2027): ", 1990, 2027);
    v.estado = leerEntero("Estado (0 = Nuevo, 1 = Usado): ", NUEVO, USADO);
    if (v.estado == USADO) {
        v.kilometraje = leerFloat("Kilometraje: ", 0, 1000000);
    }
    v.precio = leerFloat("Precio de venta ($): ", 1, 10000000);
    v.disponible = DISPONIBLE;

    if (!guardarVehiculo(&v)) {
        printf("No se pudo guardar el vehiculo. Comprueba el limite de %d registros y los permisos de escritura.\n",
               MAX_REGISTROS);
        return;
    }
    printf("Vehiculo registrado con ID %d.\n", v.ID);
}

static void listarVehiculos(int soloDisponibles) {
    Vehiculo *vehiculos;
    int total = cargarVehiculos(&vehiculos);
    int mostrados = 0;

    imprimirEncabezadoVehiculos();
    for (int i = 0; i < total; i++) {
        if (!soloDisponibles || vehiculos[i].disponible == DISPONIBLE) {
            imprimirVehiculo(&vehiculos[i]);
            mostrados++;
        }
    }
    if (mostrados == 0) {
        printf("(No hay vehiculos para mostrar)\n");
    }
    free(vehiculos);
}

static void modificarPrecio(void) {
    Vehiculo *vehiculos;
    int total = cargarVehiculos(&vehiculos);
    int id, pos;

    if (total == 0) {
        printf("No hay vehiculos registrados.\n");
        return;
    }
    id = leerEntero("ID del vehiculo a modificar: ", 1, MAX_REGISTROS);
    pos = buscarVehiculoPorID(vehiculos, total, id);
    if (pos == -1) {
        printf("No existe un vehiculo con ID %d.\n", id);
    } else if (vehiculos[pos].disponible != DISPONIBLE) {
        printf("Ese vehiculo ya fue vendido, no se puede modificar.\n");
    } else {
        printf("Precio actual: $%.2f\n", vehiculos[pos].precio);
        vehiculos[pos].precio = leerFloat("Nuevo precio ($): ", 1, 10000000);
        if (actualizarVehiculo(&vehiculos[pos])) {
            printf("Precio actualizado.\n");
        } else {
            printf("No se pudo actualizar el vehiculo en el archivo.\n");
        }
    }
    free(vehiculos);
}

static void cargarDatosEjemplo(void) {
    Vehiculo *existentes;
    int total = cargarVehiculos(&existentes);
    int guardados = 0;
    struct {
        const char *marca;
        const char *modelo;
        const char *tipo;
        int anio;
        int estado;
        float km;
        float precio;
    } datos[] = {
        {"Chevrolet", "D-Max",     "camioneta", 2016, USADO, 98000, 13500.00f},
        {"Chevrolet", "Luv D-Max", "camioneta", 2014, USADO, 142000, 11800.00f},
        {"Chevrolet", "Luv D-Max", "camioneta", 2012, USADO, 185000, 9800.00f},
        {"Chevrolet", "Colorado",  "camioneta", 2018, USADO, 76000, 17900.00f},
        {"Chevrolet", "Silverado", "camioneta", 2012, USADO, 160000, 15500.00f},
        {"Chevrolet", "D-Max",     "camioneta", 2026, NUEVO, 0, 34990.00f},
        {"Chevrolet", "Spark",     "auto",      2017, USADO, 88000, 8500.00f},
        {"Chevrolet", "Tracker",   "SUV",       2019, USADO, 64000, 15200.00f},
        {"Toyota",    "Hilux",     "camioneta", 2015, USADO, 130000, 14000.00f},
        {"Ford",      "Ranger",    "camioneta", 2017, USADO, 91000, 16500.00f},
        {"Kia",       "Rio",       "auto",      2020, USADO, 45000, 12900.00f},
        {"Hyundai",   "Tucson",    "SUV",       2026, NUEVO, 0, 32900.00f}
    };
    int cantidad = (int)(sizeof(datos) / sizeof(datos[0]));

    free(existentes);
    if (total > 0) {
        printf("Ya hay vehiculos registrados; los datos de ejemplo solo se cargan con el inventario vacio.\n");
        return;
    }
    for (int i = 0; i < cantidad; i++) {
        Vehiculo v = {0};
        strcpy(v.marca, datos[i].marca);
        strcpy(v.modelo, datos[i].modelo);
        strcpy(v.tipo, datos[i].tipo);
        v.anio = datos[i].anio;
        v.estado = datos[i].estado;
        v.kilometraje = datos[i].km;
        v.precio = datos[i].precio;
        v.disponible = DISPONIBLE;
        if (guardarVehiculo(&v)) {
            guardados++;
        }
    }
    printf("Se cargaron %d vehiculos de ejemplo.\n", guardados);
}

static void menuVehiculos(void) {
    int opcion;

    do {
        printf("\n===== VEHICULOS =====\n");
        printf("1. Registrar vehiculo\n");
        printf("2. Listar todos los vehiculos\n");
        printf("3. Listar vehiculos disponibles\n");
        printf("4. Modificar precio\n");
        printf("0. Volver\n");
        opcion = leerEntero("Opcion: ", 0, 4);

        switch (opcion) {
            case 1: registrarVehiculo(); break;
            case 2: listarVehiculos(0); break;
            case 3: listarVehiculos(1); break;
            case 4: modificarPrecio(); break;
        }
    } while (opcion != 0);
}

/* ---------- Clientes ---------- */

/* Pide los datos y guarda el cliente. Si cedulaConocida no es NULL, esa
   cedula ya se ingreso antes y no se vuelve a pedir. */
static int registrarCliente(const char *cedulaConocida) {
    Cliente c = {0};
    Cliente *existentes;
    int total;
    int repetida;

    printf("\n--- Registrar cliente ---\n");
    if (cedulaConocida != NULL) {
        strcpy(c.cedula, cedulaConocida);
        printf("Cedula: %s\n", c.cedula);
    } else {
        leerCedula(c.cedula);
        total = cargarClientes(&existentes);
        repetida = buscarClientePorCedula(existentes, total, c.cedula) != -1;
        free(existentes);
        if (repetida) {
            printf("Ya existe un cliente con esa cedula.\n");
            return 0;
        }
    }
    leerCadena("Nombre completo: ", c.nombre, sizeof(c.nombre));
    c.edad = leerEntero("Edad (18 - 100): ", 18, 100);
    leerCadena("Telefono: ", c.telefono, sizeof(c.telefono));
    c.presupuesto = leerFloat("Presupuesto disponible ($): ", 0, 10000000);

    if (!guardarCliente(&c)) {
        printf("No se pudo guardar el cliente. Comprueba el limite de %d registros y los permisos de escritura.\n",
               MAX_REGISTROS);
        return 0;
    }
    printf("Cliente registrado con ID %d.\n", c.ID);
    return 1;
}

static void listarClientes(void) {
    Cliente *clientes;
    int total = cargarClientes(&clientes);

    printf("\n%-4s %-28s %-12s %-5s %-14s %-12s\n",
           "ID", "Nombre", "Cedula", "Edad", "Telefono", "Presupuesto");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < total; i++) {
        printf("%-4d %-28.28s %-12s %-5d %-14s %-12.2f\n",
               clientes[i].ID, clientes[i].nombre, clientes[i].cedula,
               clientes[i].edad, clientes[i].telefono, clientes[i].presupuesto);
    }
    if (total == 0) {
        printf("(No hay clientes registrados)\n");
    }
    free(clientes);
}

static void menuClientes(void) {
    int opcion;

    do {
        printf("\n===== CLIENTES =====\n");
        printf("1. Registrar cliente\n");
        printf("2. Listar clientes\n");
        printf("0. Volver\n");
        opcion = leerEntero("Opcion: ", 0, 2);

        switch (opcion) {
            case 1: registrarCliente(NULL); break;
            case 2: listarClientes(); break;
        }
    } while (opcion != 0);
}

/* ---------- Ventas ---------- */

/* Registra la venta de un vehiculo. Si idSugerido es 0 se pide el ID. */
static void registrarVenta(int idSugerido) {
    Vehiculo *vehiculos;
    Cliente *clientes;
    int totalVehiculos = cargarVehiculos(&vehiculos);
    int totalClientes;
    int id = idSugerido;
    int posV, posC;
    char cedula[TAM_CEDULA];
    Venta venta = {0};

    printf("\n--- Registrar venta ---\n");
    if (totalVehiculos == 0) {
        printf("No hay vehiculos en el inventario.\n");
        return;
    }
    if (id == 0) {
        id = leerEntero("ID del vehiculo a vender: ", 1, MAX_REGISTROS);
    }
    posV = buscarVehiculoPorID(vehiculos, totalVehiculos, id);
    if (posV == -1) {
        printf("No existe un vehiculo con ID %d.\n", id);
        free(vehiculos);
        return;
    }
    if (vehiculos[posV].disponible != DISPONIBLE) {
        printf("Ese vehiculo ya fue vendido.\n");
        free(vehiculos);
        return;
    }

    /* el cliente se busca por cedula y, si no existe, se registra */
    leerCedula(cedula);
    totalClientes = cargarClientes(&clientes);
    posC = buscarClientePorCedula(clientes, totalClientes, cedula);
    if (posC == -1) {
        free(clientes);
        printf("El cliente no esta registrado. Se procede a registrarlo.\n");
        if (!registrarCliente(cedula)) {
            free(vehiculos);
            return;
        }
        totalClientes = cargarClientes(&clientes);
        posC = buscarClientePorCedula(clientes, totalClientes, cedula);
        if (posC == -1) {
            printf("No se pudo recuperar el cliente registrado.\n");
            free(vehiculos);
            free(clientes);
            return;
        }
    } else {
        printf("Cliente: %s\n", clientes[posC].nombre);
    }

    printf("Vehiculo: %s %s %d - $%.2f\n", vehiculos[posV].marca,
           vehiculos[posV].modelo, vehiculos[posV].anio, vehiculos[posV].precio);
    if (vehiculos[posV].precio > clientes[posC].presupuesto) {
        printf("Advertencia: el precio supera el presupuesto del cliente ($%.2f).\n",
               clientes[posC].presupuesto);
    }

    if (!confirmar("Confirmar venta (s/n): ")) {
        printf("Venta cancelada.\n");
    } else {
        venta.idVehiculo = vehiculos[posV].ID;
        venta.idCliente = clientes[posC].ID;
        venta.precioFinal = vehiculos[posV].precio;
        obtenerFechaActual(venta.fecha, sizeof(venta.fecha));
        vehiculos[posV].disponible = VENDIDO;

        if (guardarVenta(&venta) && actualizarVehiculo(&vehiculos[posV])) {
            printf("Venta #%d registrada. El vehiculo ya no esta disponible.\n", venta.ID);
        } else {
            printf("No se pudo registrar la venta en los archivos de datos.\n");
        }
    }
    free(vehiculos);
    free(clientes);
}

static void listarVentas(void) {
    Venta *ventas;
    Vehiculo *vehiculos;
    Cliente *clientes;
    int totalVentas = cargarVentas(&ventas);
    int totalVehiculos = cargarVehiculos(&vehiculos);
    int totalClientes = cargarClientes(&clientes);
    float acumulado = 0;

    printf("\n%-4s %-17s %-28s %-26s %-12s\n",
           "ID", "Fecha", "Cliente", "Vehiculo", "Precio ($)");
    printf("----------------------------------------------------------------------------------------\n");
    for (int i = 0; i < totalVentas; i++) {
        int posV = buscarVehiculoPorID(vehiculos, totalVehiculos, ventas[i].idVehiculo);
        int posC = buscarClientePorID(clientes, totalClientes, ventas[i].idCliente);
        char descripcion[2 * TAM_NOMBRE + 8] = "(no encontrado)";

        if (posV != -1) {
            snprintf(descripcion, sizeof(descripcion), "%s %s %d",
                     vehiculos[posV].marca, vehiculos[posV].modelo, vehiculos[posV].anio);
        }
        printf("%-4d %-17s %-28.28s %-26.26s %-12.2f\n", ventas[i].ID, ventas[i].fecha,
               posC != -1 ? clientes[posC].nombre : "(no encontrado)",
               descripcion, ventas[i].precioFinal);
        acumulado += ventas[i].precioFinal;
    }
    if (totalVentas == 0) {
        printf("(No hay ventas registradas)\n");
    } else {
        printf("\nTotal de ventas: %d   Monto acumulado: $%.2f\n", totalVentas, acumulado);
    }
    free(ventas);
    free(vehiculos);
    free(clientes);
}

/* ---------- Busqueda segun preferencias ---------- */

static void buscarPorPreferencias(void) {
    Vehiculo *vehiculos;
    int total = cargarVehiculos(&vehiculos);
    char tipo[TAM_NOMBRE];
    char marca[TAM_NOMBRE];
    int estado, cantidad, elegido;
    float presupuesto;
    int *resultados;

    if (total == 0) {
        printf("No hay vehiculos en el inventario.\n");
        return;
    }

    printf("\n--- Buscar vehiculos segun preferencias ---\n");
    printf("(Deje vacio un dato si el cliente no tiene preferencia)\n");
    printf("Tipo de vehiculo (ej: camioneta): ");
    leerLinea(tipo, sizeof(tipo));
    printf("Marca (ej: Chevrolet): ");
    leerLinea(marca, sizeof(marca));
    estado = leerEntero("Estado (0 = Nuevo, 1 = Usado, 2 = Cualquiera): ", 0, 2);
    if (estado == 2) {
        estado = -1;
    }
    presupuesto = leerFloat("Presupuesto maximo ($): ", 0, 10000000);

    resultados = malloc((size_t)total * sizeof(int));
    if (resultados == NULL) {
        printf("No hay memoria suficiente.\n");
        free(vehiculos);
        return;
    }
    cantidad = buscarCoincidencias(vehiculos, total, tipo, marca, estado,
                                   presupuesto, resultados);
    if (cantidad == 0) {
        printf("\nNo hay vehiculos disponibles con esas preferencias.\n");
        free(resultados);
        free(vehiculos);
        return;
    }

    ordenarPorPrecio(vehiculos, resultados, cantidad);
    printf("\nSe encontraron %d vehiculo(s) (ordenados por precio):", cantidad);
    imprimirEncabezadoVehiculos();
    for (int i = 0; i < cantidad; i++) {
        imprimirVehiculo(&vehiculos[resultados[i]]);
    }
    free(resultados);
    free(vehiculos);

    elegido = leerEntero("\nID del vehiculo que elige el cliente (0 = ninguno): ",
                         0, MAX_REGISTROS);
    if (elegido != 0) {
        registrarVenta(elegido);
    }
}

/* ---------- Programa principal ---------- */

static void mostrarMenu(void) {
    printf("\n=============================================\n");
    printf("   CONCESIONARIA RUEDAS DE ORO - SGIC\n");
    printf("=============================================\n");
    printf("1. Gestion de vehiculos\n");
    printf("2. Gestion de clientes\n");
    printf("3. Buscar vehiculos segun preferencias\n");
    printf("4. Registrar venta\n");
    printf("5. Historial de ventas\n");
    printf("6. Cargar datos de ejemplo\n");
    printf("0. Salir\n");
}

int main(void) {
    int opcion;

    do {
        mostrarMenu();
        opcion = leerEntero("Opcion: ", 0, 6);

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuClientes(); break;
            case 3: buscarPorPreferencias(); break;
            case 4: registrarVenta(0); break;
            case 5: listarVentas(); break;
            case 6: cargarDatosEjemplo(); break;
            case 0: printf("Hasta luego.\n"); break;
        }
    } while (opcion != 0);

    return 0;
}
