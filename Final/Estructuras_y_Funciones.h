#ifndef ESTRUCTURAS_Y_FUNCIONES_H_INCLUDED
#define ESTRUCTURAS_Y_FUNCIONES_H_INCLUDED

struct Equipo{
      char Nombre[50];
      int PJ;
      int PG;
      int PE;
      int PP;
      int Pts;
      int GF;
      int GC;
      int DG;
};
struct Partido{
      char Equipo1[50];
      char Equipo2[50];
      int Gol1;
      int Gol2;
};
struct Grupo{
      struct Equipo Equipo[4];
      int IndiceP;
      struct Partido Partido[6];
};

FILE *ArchivoF;
FILE *ArchivoH;
char Nombre_de_la_competencia[50];
int Cantidad_de_grupos;

void Menu_Inicial(){
    int opcion;
    do{
      system("cls");
      printf("-------- INICIO --------\n");
      printf("|   1.CARGAR FIXTURE   |\n");
      printf("|   2.CREAR FIXTURE    |\n");
      printf("|   0.SALIR            |\n");
      printf("------------------------\n");
      printf("\nSELECCIONE UNA OPCION: ");
      scanf("%d",&opcion);
      getchar();
      if(opcion<0||opcion>2){
        printf("\nERROR: OPCION INCORRECTA...\n\n");
        system("pause");
      }
    }while(opcion<0||opcion>2);

    system("cls");
    switch(opcion){
          case 1:Cargar_Archivo_Existente();break;
          case 2:Comprobacion_Archivo_Existente();break;
          case 0:exit(0);break;
    }
}
void Cargar_Archivo_Existente(){
    ArchivoF=fopen("Fixture.txt","r");
    if(ArchivoF!=NULL){
      Menu_Fixture();
      return;
    }else{
         printf("ERROR: AL ABRIR ARCHIVO O ARCHIVO INEXISTENTE");
         system("pause");
         Menu_Inicial();
     }
    fclose(ArchivoF);
}
void Menu_Fixture(){
    int opcion;
    do{
      system("cls");
      printf("--------- MENU FIXTURE ----------\n");
      printf("|    1.VER FIXTURE COMPLETO     |\n");
      printf("|    2.SELECIONAR UN GRUPO      |\n");
      printf("|    3.CREAR HISTORIAL          |\n");
      printf("|    0.ATRAS                    |\n");
      printf("---------------------------------\n");
      printf("\nSELECCIONE UNA OPCION: ");
      scanf("%d",&opcion);
      getchar();
      if(opcion<0||opcion>4){
        printf("\nERROR: OPCION INCORRECTA...\\n\n");
        system("pause");
      }
    }while(opcion<0||opcion>4);

    system("cls");
    switch(opcion){
          case 1:Ver_Fixture_Completo();break;
          case 2:Seleccionar_un_Grupo();break;
          case 3:Grupo_para_historial();break;
          case 0:Menu_Inicial();break;
    }
}
void Ver_Fixture_Completo(){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fscanf(ArchivoF,"%d %d %d %d %d %d %d %d",
                &Grupo[i].Equipo[j].PJ,
                &Grupo[i].Equipo[j].PG,
                &Grupo[i].Equipo[j].PE,
                &Grupo[i].Equipo[j].PP,
                &Grupo[i].Equipo[j].Pts,
                &Grupo[i].Equipo[j].GF,
                &Grupo[i].Equipo[j].GC,
                &Grupo[i].Equipo[j].DG);
          fgetc(ArchivoF);
          fgets(Grupo[i].Equipo[j].Nombre,50,ArchivoF);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
        }
    }
    fclose(ArchivoF);

    printf("\n--------------------------\n");
    printf("TORNEO: %s",Nombre_de_la_competencia);
    printf("--------------------------\n\n");

    for(int i=0;i<Cantidad_de_grupos;i++){
        printf("---------- GRUPO %c -----------------------------------------------------\n",'A'+i);
        printf("| %-20s | %3s | %3s | %3s | %3s | %3s | %3s | %3s | %3s |\n",
               "NOMBRE","PJ","PG","PE","PP","Pts","GF","GC","DG");
        printf("|----------------------|-----|-----|-----|-----|-----|-----|-----|-----|\n");
        for(int j=0;j<4;j++){
           printf("| %-20s | %3d | %3d | %3d | %3d | %3d | %3d | %3d | %3d |\n",
                 Grupo[i].Equipo[j].Nombre,
                 Grupo[i].Equipo[j].PJ,
                 Grupo[i].Equipo[j].PG,
                 Grupo[i].Equipo[j].PE,
                 Grupo[i].Equipo[j].PP,
                 Grupo[i].Equipo[j].Pts,
                 Grupo[i].Equipo[j].GF,
                 Grupo[i].Equipo[j].GC,
                 Grupo[i].Equipo[j].DG);
            if(j<3)
              printf("|----------------------|-----|-----|-----|-----|-----|-----|-----|-----|\n");
        }
        printf("------------------------------------------------------------------------\n\n\n");
    }

    system("pause");
}
void Seleccionar_un_Grupo(){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    fclose(ArchivoF);

    int Grupo_a_mostrar;
    do{
       system("cls");
       printf("GRUPOS EXISTENTES: ");
       for(int i=0;i<Cantidad_de_grupos;i++){
          printf("%c(%d)",'A'+i,i+1);
          if(i<Cantidad_de_grupos-1)
            printf(";");
          if(i>Cantidad_de_grupos-2)
            printf("...");
       }
       printf("\n\nGRUPO A MOSTRAR (NUMERO): ",Cantidad_de_grupos);
       scanf("%d",&Grupo_a_mostrar);fflush(stdin);
       Grupo_a_mostrar--;
       if(Grupo_a_mostrar<0||Grupo_a_mostrar>Cantidad_de_grupos){
         printf("\nGRUPO INEXISTENTE...\n\n");
         system("pause");
       }
    }while(Grupo_a_mostrar<0||Grupo_a_mostrar>=Cantidad_de_grupos);

    system("cls");
    Ver_Grupo(Grupo_a_mostrar);
}
void Ver_Grupo(int Grupo_a_mostrar){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fscanf(ArchivoF,"%d %d %d %d %d %d %d %d",
                &Grupo[i].Equipo[j].PJ,
                &Grupo[i].Equipo[j].PG,
                &Grupo[i].Equipo[j].PE,
                &Grupo[i].Equipo[j].PP,
                &Grupo[i].Equipo[j].Pts,
                &Grupo[i].Equipo[j].GF,
                &Grupo[i].Equipo[j].GC,
                &Grupo[i].Equipo[j].DG);
          fgetc(ArchivoF);
          fgets(Grupo[i].Equipo[j].Nombre,50,ArchivoF);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
        }
    }
    fclose(ArchivoF);

    printf("------------------\n");
    printf("| %s ",Nombre_de_la_competencia);
    printf("------------------\n");

    printf("\n---------- GRUPO %c -----------------------------------------------------\n",'A'+Grupo_a_mostrar);
    printf("| %-20s | %3s | %3s | %3s | %3s | %3s | %3s | %3s | %3s |\n",
               "NOMBRE","PJ","PG","PE","PP","Pts","GF","GC","DG");
    printf("|----------------------|-----|-----|-----|-----|-----|-----|-----|-----|\n");
          for(int j=0;j<4;j++){
             printf("| %-20s | %3d | %3d | %3d | %3d | %3d | %3d | %3d | %3d |\n",
                   Grupo[Grupo_a_mostrar].Equipo[j].Nombre,
                   Grupo[Grupo_a_mostrar].Equipo[j].PJ,
                   Grupo[Grupo_a_mostrar].Equipo[j].PG,
                   Grupo[Grupo_a_mostrar].Equipo[j].PE,
                   Grupo[Grupo_a_mostrar].Equipo[j].PP,
                   Grupo[Grupo_a_mostrar].Equipo[j].Pts,
                   Grupo[Grupo_a_mostrar].Equipo[j].GF,
                   Grupo[Grupo_a_mostrar].Equipo[j].GC,
                   Grupo[Grupo_a_mostrar].Equipo[j].DG);
             if(j<3){
               printf("|----------------------|-----|-----|-----|-----|-----|-----|-----|-----|\n");
             }
          }
    printf("------------------------------------------------------------------------\n\n");

    Ver_historial(Grupo_a_mostrar);
    system("pause");
}
void Ver_historial(int Grupo_a_mostrar){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    ArchivoH=fopen("Historial.txt","r");
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       fscanf(ArchivoH,"%d",&Grupo[i].IndiceP);
    }
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<Grupo[i].IndiceP;j++){
          fscanf(ArchivoH,"%d",&Grupo[i].Partido[j].Gol1);
          fgets(Grupo[i].Partido[j].Equipo1,50,ArchivoH);
          Grupo[i].Partido[j].Equipo1[strcspn(Grupo[i].Partido[j].Equipo1,"\n")]='\0';
          fscanf(ArchivoH,"%d",&Grupo[i].Partido[j].Gol2);
          fgets(Grupo[i].Partido[j].Equipo2, 50, ArchivoH);
          Grupo[i].Partido[j].Equipo2[strcspn(Grupo[i].Partido[j].Equipo2,"\n")]='\0';
       }
    }
    fclose(ArchivoH);
    fclose(ArchivoF);

     printf("------------ PARTIDOS DEL GRUPO %c -----------\n", 'A' + Grupo_a_mostrar);
    for (int j =-1; j < Grupo[Grupo_a_mostrar].IndiceP; j++) {
        printf("%-20s %d VS %-20s %d\n",
               Grupo[Grupo_a_mostrar].Partido[j].Equipo1,
               Grupo[Grupo_a_mostrar].Partido[j].Gol1,
               Grupo[Grupo_a_mostrar].Partido[j].Equipo2,
               Grupo[Grupo_a_mostrar].Partido[j].Gol2);
    }
}
void Grupo_para_historial(){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    fclose(ArchivoF);

    int Indice_Grupo;
    do{
       system("cls");
       printf("-------------------------------------\n");
       printf("| SELECIONE EL GRUPO DE LOS EQUIPOS |\n");
       printf("| QUE SE VAN A ENFRENTAR...         |\n");
       printf("-------------------------------------\n\n");
       printf("---------------------\n");
       printf("| GRUPOS EXISTENTES: ");
       for(int i=0;i<Cantidad_de_grupos;i++){
          printf("%c(%d)",'A'+i,i+1);
          if(i<Cantidad_de_grupos-1)
            printf(";");
          if(i>Cantidad_de_grupos-2)
            printf("...");
       }
       printf("\n---------------------\n");
       printf("\n----------------");
       printf("\nGRUPO  (NUMERO): ",Cantidad_de_grupos);
       scanf("%d",&Indice_Grupo);fflush(stdin);
       if(Indice_Grupo<1||Indice_Grupo>Cantidad_de_grupos){
         printf("\nERROR: GRUPO INEXISTENTE.");
         printf("\n----------------\n");
         system("pause");
       }
    }while(Indice_Grupo<1||Indice_Grupo>Cantidad_de_grupos);
    Indice_Grupo--;

    system("cls");
    Numero_de_partido(Indice_Grupo);
}
void Numero_de_partido(int Indice_Grupo){
    int IndiceP=0;
    ArchivoH=fopen("Historial.txt","r");
    if(ArchivoH!=NULL){
       fscanf(ArchivoH,"%d",&IndiceP);
    }
    fclose(ArchivoH);

    int indice_partido=0;
    do{
      system("cls");
      printf("---------------------\n");
      printf("NUMERO DEL PARTIDO DEL GRUPO %c (1-6): ",'A'+Indice_Grupo);
      scanf("%d",&indice_partido);
      indice_partido--;
      getchar();
      if(indice_partido<IndiceP||indice_partido>6){
        printf("\nERROR: EL NUMERO DEL PARTIDO DEBE SER DESDE 1 HASTA 6...\n\n");
        system("pause");
      }
    }while(indice_partido<IndiceP||indice_partido>6);

    equipos_enfrentados(Indice_Grupo,indice_partido,IndiceP);
}
void equipos_enfrentados(int Indice_Grupo,int Indice_partidos,int IndiceP){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fscanf(ArchivoF,"%d %d %d %d %d %d %d %d",
                &Grupo[i].Equipo[j].PJ,
                &Grupo[i].Equipo[j].PG,
                &Grupo[i].Equipo[j].PE,
                &Grupo[i].Equipo[j].PP,
                &Grupo[i].Equipo[j].Pts,
                &Grupo[i].Equipo[j].GF,
                &Grupo[i].Equipo[j].GC,
                &Grupo[i].Equipo[j].DG);
          fgetc(ArchivoF);
          fgets(Grupo[i].Equipo[j].Nombre,50,ArchivoF);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
        }
    }
    fclose(ArchivoF);

    char Buscar_nombre1[50];
    char Equipo1[50];
    int Encontrado1;
    do{
      system("cls");
      printf("EQUIPO UNO: ");
      fgets(Buscar_nombre1,50,stdin);
      Buscar_nombre1[strcspn(Buscar_nombre1,"\n")]='\0';
      for(int i=0;Buscar_nombre1[i];i++)
         Buscar_nombre1[i]=toupper(Buscar_nombre1[i]);
      Encontrado1=0;
      for(int i=0;i<Cantidad_de_grupos;i++){
         for(int j=0;j<4;j++){
            if(strcmp(Buscar_nombre1,Grupo[i].Equipo[j].Nombre)==0){
                    strcpy(Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1,
                           Grupo[i].Equipo[j].Nombre);
                    strcpy(Equipo1,Grupo[i].Equipo[j].Nombre);
                    Encontrado1=1;
                    break;
            }
         }
         if(Encontrado1)
           break;
      }
      if(!Encontrado1){
        printf("EQUIPO 1 NO ENCONTRADO. INTENTE DE NUEVO.\n");
        system("pause");
      }
    }while(!Encontrado1);

    char Buscar_nombre2[50];
    char Equipo2[50];
    int Encontrado2;
    do{
      system("cls");
      printf("EQUIPO DOS: ");
      fgets(Buscar_nombre2,50,stdin);
      Buscar_nombre2[strcspn(Buscar_nombre2,"\n")]='\0';
      for(int i=0;Buscar_nombre2[i];i++)
         Buscar_nombre2[i]=toupper(Buscar_nombre2[i]);
      Encontrado2=0;
      for(int i=0;i<Cantidad_de_grupos;i++){
         for(int j=0;j<4;j++){
            if(strcmp(Buscar_nombre2,Grupo[i].Equipo[j].Nombre)==0){
              if(strcmp(Buscar_nombre2,Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1)!=0){
                strcpy(Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo2,
                       Grupo[i].Equipo[j].Nombre);
                strcpy(Equipo2,Grupo[i].Equipo[j].Nombre);
                Encontrado2 = 1;
                break;
              }else{
                   printf("EL EQUIPO 2 NO PUEDE SER EL MISMO QUE EL EQUIPO 1. INTENTE DE NUEVO.\n");
                   Encontrado2=0;
                   break;
               }
            }
         }
         if(Encontrado2)
           break;
      }
      if(!Encontrado2){
        printf("EQUIPO NO ENCONTRADO\n");
        system("pause");
      }
    }while(!Encontrado2);

    Historial_goles(IndiceP,Indice_Grupo,Indice_partidos,Equipo1,Equipo2);
}
void Historial_goles(int IndiceP,int Indice_Grupo,int Indice_partidos,char Equipo1[50],char Equipo2[50]){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fscanf(ArchivoF,"%d %d %d %d %d %d %d %d",
                &Grupo[i].Equipo[j].PJ,
                &Grupo[i].Equipo[j].PG,
                &Grupo[i].Equipo[j].PE,
                &Grupo[i].Equipo[j].PP,
                &Grupo[i].Equipo[j].Pts,
                &Grupo[i].Equipo[j].GF,
                &Grupo[i].Equipo[j].GC,
                &Grupo[i].Equipo[j].DG);
          fgetc(ArchivoF);
          fgets(Grupo[i].Equipo[j].Nombre,50,ArchivoF);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
       }
    }
    fclose(ArchivoF);

    strcpy(Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1,Equipo1);
    strcpy(Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo2,Equipo2);

    int Goles1, Goles2;
    do{
      system("cls");
      printf("INGRESAR LOS GOLES DE %s: ",Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1);
      scanf("%d",&Goles1);
      getchar();
      printf("INGRESAR LOS GOLES DE %s: ",Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo2);
      scanf("%d",&Goles2);
      getchar();
      if(Goles1<0||Goles2<0){
        printf("LOS GOLES NO PUEDEN SER NEGATIVOS.\n");
        system("pause");
      }
    }while(Goles1<0||Goles2<0);

    Grupo[Indice_Grupo].Partido[Indice_partidos].Gol1=Goles1;
    Grupo[Indice_Grupo].Partido[Indice_partidos].Gol2=Goles2;

    Grupo[Indice_Grupo].IndiceP=Indice_partidos;

    ArchivoH=fopen("Historial.txt","a");
    fprintf(ArchivoH,"%d\n\n",Grupo[Indice_Grupo].IndiceP);

    fprintf(ArchivoH,"%d\n\%s\n",
            Grupo[Indice_Grupo].Partido[Indice_partidos].Gol1,
            Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1);
    fprintf(ArchivoH,"%d\n\%s\n",Grupo[Indice_Grupo].Partido[Indice_partidos].Gol2,
            Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo2);
    fclose(ArchivoH);

    for(int i=0;i<4;i++){
       if(strcmp(Grupo[Indice_Grupo].Equipo[i].Nombre,Equipo1)==0){
        Grupo[Indice_Grupo].Equipo[i].PJ+=1;
        Grupo[Indice_Grupo].Equipo[i].GF+=Goles1;
        Grupo[Indice_Grupo].Equipo[i].GC+=Goles2;
        Grupo[Indice_Grupo].Equipo[i].DG+=Goles1-Goles2;
        if(Goles1>Goles2){
          Grupo[Indice_Grupo].Equipo[i].Pts+=3;
          Grupo[Indice_Grupo].Equipo[i].PG+=1;
        }else if(Goles1==Goles2){
             Grupo[Indice_Grupo].Equipo[i].Pts+=1;
             Grupo[Indice_Grupo].Equipo[i].PE+=1;
         }else if(Goles1<Goles2){
              Grupo[Indice_Grupo].Equipo[i].PP+=1;
          }
       }
       if(strcmp(Grupo[Indice_Grupo].Equipo[i].Nombre,Equipo2)==0){
         Grupo[Indice_Grupo].Equipo[i].PJ+=1;
         Grupo[Indice_Grupo].Equipo[i].GF += Goles2;
         Grupo[Indice_Grupo].Equipo[i].GC += Goles1;
         Grupo[Indice_Grupo].Equipo[i].DG+=Goles2-Goles1;
         if(Goles2>Goles1){
           Grupo[Indice_Grupo].Equipo[i].PG+=1;
           Grupo[Indice_Grupo].Equipo[i].Pts+=3;
         }else if(Goles2==Goles1){
              Grupo[Indice_Grupo].Equipo[i].PE+=1;
              Grupo[Indice_Grupo].Equipo[i].Pts+=1;
          }else if(Goles2<Goles1){
              Grupo[Indice_Grupo].Equipo[i].PP+=1;
           }
       }
    }


    ArchivoF=fopen("Fixture.txt","w");
    fprintf(ArchivoF,"%s\n",Nombre_de_la_competencia);
    fprintf(ArchivoF,"%d\n\n",Cantidad_de_grupos);
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fprintf(ArchivoF,"%d %d %d %d %d %d %d %d %s\n",
                 Grupo[i].Equipo[j].PJ,
                 Grupo[i].Equipo[j].PG,
                 Grupo[i].Equipo[j].PE,
                 Grupo[i].Equipo[j].PP,
                 Grupo[i].Equipo[j].Pts,
                 Grupo[i].Equipo[j].GF,
                 Grupo[i].Equipo[j].GC,
                 Grupo[i].Equipo[j].DG,
                 Grupo[i].Equipo[j].Nombre);
       }
       fprintf(ArchivoF,"\n");
    }
    fclose(ArchivoF);

    Ordenar_grupos();
    ordenar_partidos();
}
void Ordenar_grupos(){
    ArchivoF=fopen("Fixture.txt","r");
    fgets(Nombre_de_la_competencia,50,ArchivoF);
    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fscanf(ArchivoF,"%d %d %d %d %d %d %d %d",
                &Grupo[i].Equipo[j].PJ,
                &Grupo[i].Equipo[j].PG,
                &Grupo[i].Equipo[j].PE,
                &Grupo[i].Equipo[j].PP,
                &Grupo[i].Equipo[j].Pts,
                &Grupo[i].Equipo[j].GF,
                &Grupo[i].Equipo[j].GC,
                &Grupo[i].Equipo[j].DG);
          fgetc(ArchivoF);
          fgets(Grupo[i].Equipo[j].Nombre,50,ArchivoF);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
       }
    }
    fclose(ArchivoF);

    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4-1;j++){
          for(int k=0;k<4-j-1;k++){
             if(Grupo[i].Equipo[k].Pts<Grupo[i].Equipo[k+1].Pts){
               struct Equipo temp =Grupo[i].Equipo[k];
               Grupo[i].Equipo[k]=Grupo[i].Equipo[k+1];
               Grupo[i].Equipo[k+1]=temp;
             }else if(Grupo[i].Equipo[k].Pts==Grupo[i].Equipo[k+1].Pts){
                   if(Grupo[i].Equipo[k].GC>Grupo[i].Equipo[k+1].GC){
                     struct Equipo temp = Grupo[i].Equipo[k];
                     Grupo[i].Equipo[k] = Grupo[i].Equipo[k+1];
                     Grupo[i].Equipo[k+1]=temp;
                   }
              }
          }
       }
    }

    ArchivoF=fopen("Fixture.txt","w");
    fprintf(ArchivoF,"%s",Nombre_de_la_competencia);
    fprintf(ArchivoF,"%d\n\n",Cantidad_de_grupos);
    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fprintf(ArchivoF,"%d %d %d %d %d %d %d %d %s\n",
                 Grupo[i].Equipo[j].PJ,
                 Grupo[i].Equipo[j].PG,
                 Grupo[i].Equipo[j].PE,
                 Grupo[i].Equipo[j].PP,
                 Grupo[i].Equipo[j].Pts,
                 Grupo[i].Equipo[j].GF,
                 Grupo[i].Equipo[j].GC,
                 Grupo[i].Equipo[j].DG,
                 Grupo[i].Equipo[j].Nombre);
       }
       fprintf(ArchivoF,"\n");
    }
    fclose(ArchivoF);

}
void ordenar_partidos(){
//    ArchivoF=fopen("Fixture.txt","r");
//    fgets(Nombre_de_la_competencia,50,ArchivoF);
//    fscanf(ArchivoF,"%d",&Cantidad_de_grupos);
//    ArchivoH=fopen("Historial.txt","r");
//    struct Grupo Grupo[Cantidad_de_grupos];
//    for(int i=0;i<Cantidad_de_grupos;i++){
//       fscanf(ArchivoH,"%d",&Grupo[i].IndiceP);
//    }
//    for(int i=0;i<Cantidad_de_grupos;i++){
//       for(int j=0;j<Grupo[i].IndiceP;j++){
//          fscanf(ArchivoH,"%d",&Grupo[i].Partido[j].Gol1);
//          fgets(Grupo[i].Partido[j].Equipo1,50,ArchivoH);
//          Grupo[i].Partido[j].Equipo1[strcspn(Grupo[i].Partido[j].Equipo1,"\n")]='\0';
//          fscanf(ArchivoH,"%d",&Grupo[i].Partido[j].Gol2);
//          fgets(Grupo[i].Partido[j].Equipo2, 50, ArchivoH);
//          Grupo[i].Partido[j].Equipo2[strcspn(Grupo[i].Partido[j].Equipo2,"\n")]='\0';
//       }
//    }
//    fclose(ArchivoH);
//    fclose(ArchivoF);
//
//    ArchivoH=fopen("Historial.txt","a");
//
//    fprintf(ArchivoH,"%d\n\n",Grupo[].IndiceP);
//
//    fprintf(ArchivoH,"%d\n\%s\n",
//            Grupo[Indice_Grupo].Partido[Indice_partidos].Gol1,
//            Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo1);
//    fprintf(ArchivoH,"%d\n\%s\n",Grupo[Indice_Grupo].Partido[Indice_partidos].Gol2,
//            Grupo[Indice_Grupo].Partido[Indice_partidos].Equipo2);
//    fclose(ArchivoH);

}
void Comprobacion_Archivo_Existente(){
    ArchivoF=fopen("Fixture.txt","r");

    if(ArchivoF==NULL){
      Nombre_de_Competencia();
      return;
    }else{
         int opcion;
         do{
           system("cls");
           printf("------ ARCHIVO EXISTENTE, REESCRIBIRLO? -----\n");
           printf("|                1.SI                       |\n");
           printf("|                2.NO                       |\n");
           printf("---------------------------------------------\n");
           printf("\n\nSELECCIONE UNA OPCION: ");
           scanf("%d",&opcion);
           getchar();
           if(opcion<1||opcion>2){
             printf("\nERROR: OPCION INCORRECTA...\n\n");
             system("pause");
           }
         }while(opcion<1||opcion>2);

         system("cls");
         switch(opcion){
               case 1:Nombre_de_Competencia();break;
               case 2:Menu_Inicial();break;
         }
     }
    fclose(ArchivoF);
}
void Nombre_de_Competencia(){
    ArchivoF=fopen("Fixture.txt","w");

    if(ArchivoF==NULL){
      printf("ERROR: ");
      return;
    }

    int Fin_nombre;
    do{
      system("cls");
      printf("INGRESE NOMBRE DE LA COMPETENCIA: ");
      fgets(Nombre_de_la_competencia,50,stdin);
      Fin_nombre=strcspn(Nombre_de_la_competencia,"\n");
      if(Fin_nombre==0){
        printf("\nERROR: EL NOMBRE NO PUEDE ESTAR VACIO..\n");
        system("pause");
      }
    }while(Fin_nombre==0);

    Nombre_de_la_competencia[Fin_nombre]='\0';
    for(int i=0;Nombre_de_la_competencia[i]!='\0';i++){
       Nombre_de_la_competencia[i]=toupper(Nombre_de_la_competencia[i]);
    }
    fprintf(ArchivoF,"%s\n",Nombre_de_la_competencia);
    fclose(ArchivoF);

    Cantidad_de_Grupos();
}
void Cantidad_de_Grupos(){
    ArchivoF=fopen("Fixture.txt","a");

    do{
      system("cls");
      printf("CANTIDAD DE GRUPOS: ");
      scanf("%d",&Cantidad_de_grupos);
      getchar();
      if(Cantidad_de_grupos<=0){
        printf("\nERROR: LA CANTIDAD DE GRUPOS NO PUEDE SER 0 O NEGATIVOS\n");
        system("pause");
      }
    }while(Cantidad_de_grupos<=0);
    fprintf(ArchivoF,"%d\n\n",Cantidad_de_grupos);
    fclose(ArchivoF);

    system("cls");
    Nombre_equipos();
}
void Nombre_equipos(){

    struct Grupo Grupo[Cantidad_de_grupos];
    for(int i=0;i<Cantidad_de_grupos;i++){
       printf("--------| GRUPO %c |---------\n",'A'+i);
       for(int j=0;j<4;j++){
          printf("|EQUIPO %d: ",j+1);
          fgets(Grupo[i].Equipo[j].Nombre,50,stdin);
          Grupo[i].Equipo[j].Nombre[strcspn(Grupo[i].Equipo[j].Nombre,"\n")]='\0';
          for(int k=0;Grupo[i].Equipo[j].Nombre[k]!='\0';k++)
             Grupo[i].Equipo[j].Nombre[k]=toupper(Grupo[i].Equipo[j].Nombre[k]);
          Grupo[i].Equipo[j].PJ=0;
          Grupo[i].Equipo[j].PG=0;
          Grupo[i].Equipo[j].PE=0;
          Grupo[i].Equipo[j].PP=0;
          Grupo[i].Equipo[j].Pts=0;
          Grupo[i].Equipo[j].GF=0;
          Grupo[i].Equipo[j].GC=0;
          Grupo[i].Equipo[j].DG=0;
       }
       printf("----------------------------\n\n");
    }

    FILE *ArchivoF=fopen("Fixture.txt","a");

     if(ArchivoF==NULL){
      printf("ERROR: AL ABRIR EL ARCHIVO O ARCHIVO INEXISTENTE");
      return;
    }

    for(int i=0;i<Cantidad_de_grupos;i++){
       for(int j=0;j<4;j++){
          fprintf(ArchivoF,"%d %d %d %d %d %d %d %d %s\n",
                 Grupo[i].Equipo[j].PJ,
                 Grupo[i].Equipo[j].PG,
                 Grupo[i].Equipo[j].PE,
                 Grupo[i].Equipo[j].PP,
                 Grupo[i].Equipo[j].Pts,
                 Grupo[i].Equipo[j].GF,
                 Grupo[i].Equipo[j].GC,
                 Grupo[i].Equipo[j].DG,
                 Grupo[i].Equipo[j].Nombre);
       }
       fprintf(ArchivoF,"\n");
    }
    fclose(ArchivoF);

    system("cls");
    printf("SE GUARDARON CON EXITO LOS EQUIPOS");
    system("pausa");
    Menu_Inicial();
}
#endif // ESTRUCTURAS_Y_FUNCIONES_H_INCLUDED
