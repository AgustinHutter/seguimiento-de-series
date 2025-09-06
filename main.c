// #include <conio.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char *nombreSerie = "nombres.bin";
int numArranque = 3;

int leerTitulos()
{

    FILE *archivoSerie;
    int indice=0;
    char nombre[100];
    // int categoria;
    // char nombreCategoria [20];

    printf("0 - Salir\n1 - Agregar\n2 - Modificar\n3 - Borrar\n");

    if (archivoSerie = fopen(nombreSerie, "rb"))
    {
        while (fread(&indice, sizeof(int), 1, archivoSerie))
        {
            //fread(&indice, sizeof(int), 1, archivoSerie);
            fread(nombre, (sizeof(char) * 100), 1, archivoSerie);
            printf("%d - %s\n", (indice+numArranque), nombre);
        }
        fclose(archivoSerie);
    }
    else
    {
        if (archivoSerie = fopen(nombreSerie, "wb"))
        {
            fclose(archivoSerie);
        }
        abort();
        return 0;
    }

    return (indice+numArranque);
}

void agregar(int nuevo)
{
    FILE *archivoSerie;
    //int nuevo = ultimoIndice;
    char nombre[100];
    printf("Entro");
    if (archivoSerie = fopen(nombreSerie, "ab"))
    {

        fwrite(&nuevo, sizeof(int), 1, archivoSerie);
        printf("Nombre de %d:\n-> ",nuevo+numArranque);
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

int main(int argc, char const *argv[])
{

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
        printf("el max permitido es de %d",max);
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
            agregar(max-numArranque+1);
            break;
        default:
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
