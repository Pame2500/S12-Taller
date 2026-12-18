#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX_REGISTROS 500
#define TAM_NOMBRE 100
#define TAM_CEDULA 11
#define TAM_TELEFONO 15
#define TAM_FECHA 20

#define NUEVO 0
#define USADO 1

#define VENDIDO 0
#define DISPONIBLE 1

typedef struct {
    int ID;
    char marca[TAM_NOMBRE];
    char modelo[TAM_NOMBRE];
    char tipo[TAM_NOMBRE];
    int anio;
    int estado;
    float kilometraje;
    float precio;
    int disponible;
} Vehiculo;

typedef struct {
    int ID;
    char nombre[TAM_NOMBRE];
    char cedula[TAM_CEDULA];
    int edad;
    char telefono[TAM_TELEFONO];
    float presupuesto;
} Cliente;

typedef struct {
    int ID;
    int idVehiculo;
    int idCliente;
    float precioFinal;
    char fecha[TAM_FECHA];
} Venta;

int cargarVehiculos(Vehiculo **vehiculos);
int guardarVehiculo(Vehiculo *vehiculo);
int actualizarVehiculo(const Vehiculo *vehiculo);

int cargarClientes(Cliente **clientes);
int guardarCliente(Cliente *cliente);

int cargarVentas(Venta **ventas);
int guardarVenta(Venta *venta);

int buscarVehiculoPorID(const Vehiculo *vehiculos, int total, int id);
int buscarClientePorCedula(const Cliente *clientes, int total, const char *cedula);
int buscarClientePorID(const Cliente *clientes, int total, int id);

int buscarCoincidencias(const Vehiculo *vehiculos, int total, const char *tipo,
                        const char *marca, int estado, float precioMaximo,
                        int *resultados);
void ordenarPorPrecio(const Vehiculo *vehiculos, int *indices, int cantidad);

int cedulaValida(const char *cedula);
void obtenerFechaActual(char *destino, int tamano);

#endif
