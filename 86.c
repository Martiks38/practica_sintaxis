/* 
Un profesor de matemática de un establecimiento educativo
registra de cada alumno Nº de legajo, nombre y promedio.
Según el promedio desea saber cuántos alumnos aprobaron
(promedio mayor o igual a 7), cuantos rinden en diciembre
(promedio menor a 7 y mayor o igual a 4) y cuantos rinden
examen en marzo (promedio menor a 4). Además, desea conocer
el Nº de legajo y nombre del alumno con mejor promedio.
El profesor tiene 300 alumnos en sus clases.
*/

// (*c).legajo o c->legajo

#include <stdio.h>
#include <string.h>

#define CANT_ALUMNOS 4
#define MIN_NOTA_APROBADO 7.0
#define MIN_NOTA_DICIEMBRE 4.0

struct alumno
{
    char legajo[15];
    char nombre[30];
    float promedio;
};

struct curso
{
    int cant_aprobados;
    int cant_diciembre;
    int cant_marzo;
    int ind_mejor_alumno;
    struct alumno alumnos[CANT_ALUMNOS];
};

void cargar_alumnos(struct curso* c);
void evaluar_promedio(float promedio, struct curso* c);
void limpiar_salto_linea(char* string);
void mostrar_curso(struct curso c);

int main()
{
    // Inicializa todo en cero o NULL
    struct curso curso1 = {0};

    cargar_alumnos(&curso1);
    mostrar_curso(curso1);
    
    return 0;
}

void cargar_alumnos(struct curso* c)
{
    float promedio, mejor_promedio;

    printf("Ingrese los resultados de los estudiantes\n");

    for(int i = 0; i < CANT_ALUMNOS; i++)
    {
        struct alumno* a = &c->alumnos[i];
        char* legajo = a->legajo;
        char* nombre = a->nombre;

        fflush(stdin);
        printf("Ingrese el legajo: ");
        fgets(legajo, sizeof(c->alumnos->legajo), stdin);
        limpiar_salto_linea(legajo);
        
        printf("Ingrese el nombre: ");
        fgets(nombre, sizeof(c->alumnos->nombre), stdin);
        limpiar_salto_linea(nombre);

        do
        {
            printf("Ingrese el promedio: ");
            scanf("%f", &promedio);
        }while(promedio < 0 || 10 < promedio);

        a->promedio = promedio;

        if(i == 0 || mejor_promedio < promedio)
        {
            mejor_promedio = promedio;
            c->ind_mejor_alumno = i;
        }

        evaluar_promedio(promedio, c);
    }
}

void evaluar_promedio(float promedio, struct curso* c)
{
    if(promedio >= MIN_NOTA_APROBADO)
    {
        c->cant_aprobados++;
        return;
    }

    if(promedio >= MIN_NOTA_DICIEMBRE)
    {
        c->cant_diciembre++;
        return;
    }

    c->cant_marzo++;
    return;
}

void limpiar_salto_linea(char* string)
{
    string[strcspn(string, "\n")] = '\0';
}

void mostrar_curso(struct curso c)
{
    struct alumno a = c.alumnos[c.ind_mejor_alumno];

    printf("\nCantidad aprobados: %d\n", c.cant_aprobados);
    printf("Cantidad de alumnos que rinden en:\n");
    printf("- Diciembre: %d\n", c.cant_diciembre);
    printf("- Marzo: %d\n", c.cant_marzo);
    printf("\nEl alumno con mejor promedio es:\n");
    printf("Legajo: %s\tNombre: %s\tPromedio: %.2f", a.legajo, a.nombre, a.promedio);
}
