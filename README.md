# S12 - Taller: Concesionaria Ruedas de Oro

Programacion 1 (ISWZ1102) - Sistema de Gestion de Inventario y Clientes (SGIC) en C.

Gestiona vehiculos y clientes, busca vehiculos segun las preferencias y el presupuesto
del cliente y registra las ventas. Todos los datos se guardan en archivos binarios
(`vehiculos.dat`, `clientes.dat` y `ventas.dat`).

## Archivos

- `main.c`: menus y entrada de datos por consola.
- `funciones.c`: manejo de archivos, busquedas y validaciones.
- `funciones.h`: estructuras y prototipos.

## Compilar y ejecutar

```
gcc main.c funciones.c -o sgic
./sgic
```

En Windows el ejecutable es `sgic.exe`.
