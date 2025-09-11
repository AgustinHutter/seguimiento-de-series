// #include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *nombreSerie = "nombres.bin";
char *capSerie = "caps.bin";
int numArranque = 3;

int leerTitulos()
{

    FILE *archivoSerie;
    int indice = 0;
    char nombre[100];
    // int categoria;
    // char nombreCategoria [20];

    printf("0 - Salir\n1 - Agregar\n2 - Modificar\n3 - Borrar\n");

    if (archivoSerie = fopen(nombreSerie, "rb"))
    {
        while (fread(&indice, sizeof(int), 1, archivoSerie))
        {
            // fread(&indice, sizeof(int), 1, archivoSerie);
            fread(nombre, (sizeof(char) * 100), 1, archivoSerie);
            printf("%d - %s\n", (indice + numArranque), nombre);
        }
        fclose(archivoSerie);
    }
    else
    {
        abort();
    }

    return (indice + numArranque);
}

void agregar(int nuevo)
{
    FILE *archivoSerie;
    char nombre[100];
    if (archivoSerie = fopen(nombreSerie, "ab"))
    {

        fwrite(&nuevo, sizeof(int), 1, archivoSerie);
        printf("Nombre de %d:\n-> ", nuevo + numArranque);
        scanf("%s", nombre);
        fwrite(nombre, (sizeof(char) * 100), 1, archivoSerie);

        fclose(archivoSerie);
    }
    else
    {
        abort();
    }

    return;
}

void borrar(int indiceBuscado)
{
    FILE *archivoSerie;
    FILE *sustituto;
    // int nuevo = ultimoIndice;
    char nombre[100];
    int indiceTurno = 0;
    int encontrado = 0;

    // Archivo de nombres

    if (archivoSerie = fopen(nombreSerie, "rb"))
    {

        if (sustituto = fopen("sustituto.bin", "wb"))
        {
            while (fread(&indiceTurno, sizeof(int), 1, archivoSerie))
            {
                fread(nombre, (sizeof(char) * 100), 1, archivoSerie);
                if (indiceTurno == indiceBuscado)
                {
                    encontrado = 1;
                    continue;
                }
                indiceTurno = indiceTurno - encontrado;
                fwrite(&indiceTurno, sizeof(int), 1, sustituto);
                fwrite(nombre, (sizeof(char) * 100), 1, sustituto);
            }
            /*while (fread(&indiceTurno, sizeof(int), 1, archivoSerie))
            {
                fread(nombre, (sizeof(char) * 100), 1, archivoSerie);
                indiceTurno=indiceTurno-1;
                fwrite(&indiceTurno,sizeof(int),1,sustituto);
                fwrite(nombre, (sizeof(char) * 100), 1, sustituto);
            }*/
            fclose(sustituto);
        }
        fclose(archivoSerie);
    }
    else
    {
        abort();
    }

    remove(nombreSerie);
    rename("sustituto.bin", "nombres.bin");

    return;
}

void agregarNumCat(int indice, int numArranque)
{
    FILE *arcCate;
    int categoria;
    int cap;

    if (arcCate = fopen(capSerie, "ab"))
    {
        printf("Categoria -> ");
        scanf("%d", &categoria);
        categoria -= numArranque;
        printf("Capitulo -> ");
        scanf("%d", &cap);
        if (categoria >= 2 || cap >= 0)
        {
            fwrite(&indice, sizeof(int), 1, arcCate);
            fwrite(&categoria, sizeof(int), 1, arcCate);
            fwrite(&cap, sizeof(int), 1, arcCate);
        }
        fclose(arcCate);
    }
    else
    {
        abort();
    }

    return;
}

void cambiarNumCat(int indice, int eleccion, int numArranque)
{
    FILE *arcCate;
    int identificador;
    int categoria;
    int cap;

    if (arcCate = fopen(capSerie, "rb+"))
    {
        while (fread(&identificador, sizeof(int), 1, arcCate))
        {
            if (identificador == indice)
            {
                fread(&categoria, sizeof(int), 1, arcCate);
                fread(&cap, sizeof(int), 1, arcCate);
                if ((categoria + numArranque) == eleccion)
                {

                    printf("Reemplazar %d por -> ", cap);
                    scanf("%d", &cap);
                    fseek(arcCate, sizeof(int) * (-1), SEEK_CUR);
                    fwrite(&cap, sizeof(int), 1, arcCate);
                }
            }
            else
            {
                fseek(arcCate, sizeof(int) * 2, SEEK_CUR);
            }
        }

        fclose;
    }
    else
    {
        abort();
    }
}

void categoria(int indice)
{
    FILE *serie;
    FILE *arcCate;
    int numArranque = 2;
    int opciones=numArranque;
    int eleccion = 0;
    int identificador;
    int categoria;
    int cap;

    // Imprime el nombre

    if (serie = fopen(nombreSerie, "rb"))
    {
        char nombre[100];
        fseek(serie, (sizeof(int) * indice), SEEK_SET);
        fseek(serie, (sizeof(char) * 100 * indice), SEEK_CUR);
        fseek(serie, (sizeof(int)), SEEK_CUR);
        fread(nombre, (sizeof(char) * 100), 1, serie);
        fclose(serie);
        printf("%s\n", nombre);
        printf("0 - Salir\n1 - Agregar\n2 - Eliminar\n3 - Anime\n4 - Manga\n");

        // Imprime todas las categorias con ese indice

        if (arcCate = fopen(capSerie, "rb"))
        {

            while (fread(&identificador, sizeof(int), 1, arcCate))
            {

                if (identificador == indice)
                {
                    opciones++;
                    fread(&categoria, sizeof(int), 1, arcCate);
                    fread(&cap, sizeof(int), 1, arcCate);
                    printf("%d - %d\n", (categoria + numArranque), cap);
                }
                else
                {
                    fseek(arcCate, sizeof(int) * 2, SEEK_CUR);
                }
            }

            fclose(arcCate);
        }
        else
        {
            abort();
        }
    }
    else
    {
        abort();
    }

    // elige la categoria a cambiar

    // cambiar num categoria

    do
    {
        printf("-> ");
        scanf("%d", &eleccion);
        if (eleccion < 0 || eleccion > opciones)
        {
            printf("Ingrese una opcion valida");
            continue;
        }
        if (eleccion > 0)
        {
            switch (eleccion)
            {
            case 0:
                return;
            case 1:
                agregarNumCat(indice, numArranque);
                break;

            default:
                cambiarNumCat(indice, eleccion, numArranque);
                break;
            }
        }

    } while (eleccion != 0);

    return;
}

int main(int argc, char const *argv[])
{
    FILE *prueba;
    if (prueba = fopen(nombreSerie, "rb"))
    {
        fclose(prueba);
    }
    else if (prueba = fopen(nombreSerie, "wb"))
    {
        fclose(prueba);
    }

    // VERSION CON MALLOC

    /*
    int j =0;

    printf("tam cadena ");
    scanf("%d\n",&j);

    char * cadena = malloc(sizeof(char) * j);

    scanf("%s",cadena);
    printf("guardasrtwe %s\n",cadena);

    if(archivoSerie=fopen("nombres.bin","wb")){
        fwrite(&j,sizeof(int),1,archivoSerie);
        fwrite(cadena,(sizeof(char) * j),1,archivoSerie);
        printf("Se guardo \n");
        fclose(archivoSerie);
    }
    else{
        return 1;
    }

    free(cadena);
    j=0;

    if(archivoSerie=fopen("nombres.bin","rb")){
        fread(&j,sizeof(int),1,archivoSerie);

        cadena=malloc(sizeof(char)*j);
        fread(cadena,(sizeof(char)*j),1,archivoSerie);
        printf("%d y la cadena %s\n",j,cadena);
        fclose(archivoSerie);
    }
    else{
        return 2;
    }

    free(cadena);
    */

    while (1)
    {

        int eleccion = 0;
        int max = leerTitulos(); // RETORNA LA CANT MAX DE OPCIONES
        printf("el max permitido es de %d", max);
        do
        {
            if (eleccion < 0 || eleccion > max)
            {
                printf("Ingrese una opcion valida\n");
            }

            printf("-> ");
            scanf("%d", &eleccion);
            // clrscr();

        } while (eleccion < 0 || eleccion > max);

        switch (eleccion)
        {
        case 0:
            return 0;
            break;
        case 1:
            agregar(max - numArranque + 1);
            break;
        case 3:
            int eli = -1;
            int aceptar;
            printf("Cual eliminar ?\n-> ");
            scanf("%d", &eli);
            printf("Seguro ?\n-> ");
            scanf("%d", &aceptar);
            if (aceptar == 1)
            {
                borrar(eli - numArranque);
            }

            break;
        default:
            categoria(eleccion - numArranque);
            break;
        }
        /*case 2:
            modificar(eleccion-4);
            break;
        case 3:
            borrar(eleccion-4);
            break;
        default:
            buscar(eleccion-4);
            break;
        }*/
    }
    return 0;
}
