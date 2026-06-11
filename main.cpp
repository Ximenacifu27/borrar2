#include <iostream>
#include "libr.h"

int main()
{
    FILE *f=fopen("wind_turbine.dat","rb");
    FILE *guarda=fopen("report.txt","w");
    if (f== NULL || guarda== NULL )
    {
       std::cout<<"Error de archivo";
       return -1;
    }
    Copelco A(f);
    A.print();
    A.velocidad(guarda);
    A.tension(guarda);
    A.corriente(guarda);
    A.potencia(guarda);
    A.energia(guarda);
    A.correlation();
  

    fclose(guarda);
    fclose(f);
    return 0;

}