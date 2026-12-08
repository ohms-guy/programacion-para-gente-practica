/*
 * Menú de lista ligada (puntos 1 a 5)
 * Estructuras de Datos
 *
 *  1. Insertar al final
 *  2. Eliminar el último
 *  3. Imprimir
 *  4. Insertar en orden
 *  5. Eliminar elemento dado por el usuario
 *  6. Salir
 *
 * Apuntadores (igual que en la presentación):
 *   lista : apunta al primer nodo de la lista
 *   p     : va adelante
 *   q     : va un nodo atrás de p
 */

#include <stdio.h>
#include <stdlib.h>

struct nodo {
    int dato;
    struct nodo *next;
};

/* Crea un nodo con el valor y next en NULL */
struct nodo *crearNodo(int valor)
{
    struct nodo *nuevo = (struct nodo *) malloc(sizeof(struct nodo));
    if (nuevo == NULL) {
        printf("No hay memoria\n");
        return NULL;
    }
    nuevo->dato = valor;
    nuevo->next = NULL;
    return nuevo;
}

/* Lee un entero; si el usuario escribe letras, limpia y vuelve a pedir */
int leerEntero(const char *mensaje)
{
    int valor;
    printf("%s", mensaje);
    while (scanf("%d", &valor) != 1) {
        while (getchar() != '\n');
        printf("Valor no valido. %s", mensaje);
    }
    return valor;
}

/* ---------------------------------------------------------------
   1. Insertar al final
   --------------------------------------------------------------- */
struct nodo *insertarFinal(struct nodo *lista, int valor)
{
    struct nodo *nuevo, *p;

    nuevo = crearNodo(valor);
    if (nuevo == NULL)
        return lista;

    /* Caso 1: lista vacía -> el nuevo es el primero */
    if (lista == NULL)
        return nuevo;

    /* Caso 2: recorrer con p hasta el último nodo */
    p = lista;
    while (p->next != NULL)
        p = p->next;

    p->next = nuevo;
    return lista;
}

/* ---------------------------------------------------------------
   2. Eliminar el último
   --------------------------------------------------------------- */
struct nodo *eliminarUltimo(struct nodo *lista)
{
    struct nodo *p, *q;

    /* Caso 1: lista vacía */
    if (lista == NULL) {
        printf("La lista esta vacia\n");
        return lista;
    }

    /* Caso 2: solo hay un nodo */
    if (lista->next == NULL) {
        printf("Se elimino el %d\n", lista->dato);
        free(lista);
        return NULL;
    }

    /* Caso 3: más de un nodo -> p llega al último, q queda antes */
    p = lista;
    q = lista;
    while (p->next != NULL) {
        q = p;
        p = p->next;
    }
    q->next = NULL;
    printf("Se elimino el %d\n", p->dato);
    free(p);
    return lista;
}

/* ---------------------------------------------------------------
   3. Imprimir
   --------------------------------------------------------------- */
void imprimir(struct nodo *lista)
{
    struct nodo *p = lista;
    printf("lista -> ");
    while (p != NULL) {
        printf("%d -> ", p->dato);
        p = p->next;
    }
    printf("NULL\n");
}

/* ---------------------------------------------------------------
   4. Insertar en orden (los 4 casos)
   --------------------------------------------------------------- */
struct nodo *insertarEnOrden(struct nodo *lista, int valor)
{
    struct nodo *nuevo, *p, *q;

    nuevo = crearNodo(valor);
    if (nuevo == NULL)
        return lista;

    /* CASO 1: lista vacía */
    if (lista == NULL)
        return nuevo;

    /* Buscar la posición. Primero se revisa p != NULL
       para no leer p->dato cuando p es NULL. */
    p = lista;
    q = lista;
    while (p != NULL && p->dato < valor) {
        q = p;
        p = p->next;
    }

    if (p == lista) {           /* CASO 2: al inicio */
        nuevo->next = lista;
        lista = nuevo;
    } else if (p == NULL) {     /* CASO 3: al final */
        q->next = nuevo;
    } else {                    /* CASO 4: en medio, entre q y p */
        nuevo->next = p;
        q->next = nuevo;
    }
    return lista;
}

/* ---------------------------------------------------------------
   5. Eliminar elemento dado por el usuario
   --------------------------------------------------------------- */
struct nodo *eliminarElemento(struct nodo *lista, int valor)
{
    struct nodo *p, *q;

    /* Caso 1: lista vacía */
    if (lista == NULL) {
        printf("La lista esta vacia\n");
        return lista;
    }

    /* Buscar el valor: p se detiene en él, q queda un nodo atrás */
    p = lista;
    q = lista;
    while (p != NULL && p->dato != valor) {
        q = p;
        p = p->next;
    }

    if (p == NULL) {
        /* Caso 2: no se encontró */
        printf("El %d no esta en la lista\n", valor);
    } else if (p == lista) {
        /* Caso 3: es el primero -> lista avanza */
        lista = lista->next;
        free(p);
        printf("Se elimino el %d\n", valor);
    } else {
        /* Caso 4: en medio o al final -> q se salta a p */
        q->next = p->next;
        free(p);
        printf("Se elimino el %d\n", valor);
    }
    return lista;
}

/* Libera todos los nodos al salir */
void liberar(struct nodo *lista)
{
    struct nodo *p;
    while (lista != NULL) {
        p = lista;
        lista = lista->next;
        free(p);
    }
}

/* ---------------------------------------------------------------
   Programa principal
   --------------------------------------------------------------- */
int main(void)
{
    struct nodo *lista = NULL;
    int op, valor;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Insertar al final\n");
        printf("2. Eliminar el ultimo\n");
        printf("3. Imprimir\n");
        printf("4. Insertar en orden\n");
        printf("5. Eliminar elemento dado por el usuario\n");
        printf("6. Salir\n");
        op = leerEntero("Opcion: ");

        switch (op) {
        case 1:
            valor = leerEntero("Valor a insertar: ");
            lista = insertarFinal(lista, valor);
            imprimir(lista);
            break;
        case 2:
            lista = eliminarUltimo(lista);
            imprimir(lista);
            break;
        case 3:
            imprimir(lista);
            break;
        case 4:
            valor = leerEntero("Valor a insertar: ");
            lista = insertarEnOrden(lista, valor);
            imprimir(lista);
            break;
        case 5:
            valor = leerEntero("Valor a eliminar: ");
            lista = eliminarElemento(lista, valor);
            imprimir(lista);
            break;
        case 6:
            printf("Adios\n");
            break;
        default:
            printf("Opcion no valida\n");
        }
    } while (op != 6);

    liberar(lista);
    return 0;
}
