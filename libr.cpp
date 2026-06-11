#include <iostream>
#include "libr.h"
#include <math.h>

Copelco::Copelco(FILE *f)
{
    fseek(f,0,SEEK_END);
    tam=ftell(f)/sizeof(dato);
    rewind(f);
    d=new dato[tam];
    fread(d,sizeof(dato),tam,f);
}

Copelco::~Copelco()
{
    delete []d;
}

    void Copelco:: print()
    {
        for (int i = 0; i < tam; i++)
        {
            std::cout<<d[i].vv<<"m/s     "<<d[i].v<<"V    "<<d[i].I<<"Amp    "<<d[i].t<<"seg"<<std::endl;
        }   
    }
    void Copelco:: velocidad(FILE *g)
    {
        double min=d[0].vv;
        double max=d[0].vv;
        double s=0;
        for (int i = 0; i < tam; i++)
        {
            if (min>d[i].vv)
            {
                min=d[i].vv;
            }
            if (max<d[i].vv)
            {
                max=d[i].vv;
            }
            s=s+d[i].vv;   
        }
        double media=s/tam;
        /*std::cout<<"Max:"<<min <<std::endl;
        std::cout<<"Media:"<<max <<std::endl;
        std::cout<<"Min:"<<media <<std::endl;*/
        fprintf(g,"Velocida de viento: \n max:%.2lf \n media:%.2lf \n min:%.2lf \n",max,media,min);
    }
    void Copelco:: tension(FILE *g)
    {
         double min=d[0].v;
        double max=d[0].v;
        double s=0;
        for (int i = 0; i < tam-1; i++)
        {
            if (min>d[i].v)
            {
                min=d[i].v;
            }
            if (max<d[i].v)
            {
                max=d[i].v;
            }
            s=s+d[i].v;   
        }
        double media=s/tam;
        /*std::cout<<"Max:"<<min <<std::endl;
        std::cout<<"Media:"<<max <<std::endl;
        std::cout<<"Min:"<<media <<std::endl;*/
        fprintf(g,"Tension: \n max:%.2lf \n media:%.2lf \n min:%.2lf \n",max,media,min);
    }
    void Copelco:: corriente(FILE *g)
    {
        double min=d[0].I;
        double max=d[0].I;
        double s=0;
        for (int i = 0; i < tam; i++)
        {
            if (min>d[i].I)
            {
                min=d[i].I;
            }
            if (max<d[i].I)
            {
                max=d[i].I;
            }
            s=s+d[i].I;   
        }
        double media=s/tam;
        /*std::cout<<"Max:"<<min <<std::endl;
        std::cout<<"Media:"<<max <<std::endl;
        std::cout<<"Min:"<<media <<std::endl;*/
        fprintf(g,"Corriente: \n max:%.2lf \n media:%.2lf \n min:%.2lf \n",max,media,min);
    }
    void Copelco:: potencia(FILE *g)
    {
        double min=d[0].v*d[0].I;
        double max=d[0].v*d[0].I;
        double s=0;
        for (int i = 0; i < tam; i++)
        {
            if (min>(d[i].v*d[i].I))
            {
                min=d[i].v*d[i].I;
            }
            if (max<(d[i].v*d[i].I))
            {
                max=d[i].v*d[i].I;
            }
            s=s+d[i].v*d[i].I;   
        }
        double media=s/tam;
       /* std::cout<<"Max:"<<min <<std::endl;
        std::cout<<"Media:"<<max <<std::endl;
        std::cout<<"Min:"<<media <<std::endl;*/
        fprintf(g,"Potencia: \n max:%.2lf \n media:%.2lf \n min:%.2lf \n",max,media,min);
    }
    void Copelco:: energia(FILE *g)
    {
        double s=0;
        for (int i = 0; i < tam; i++)
        {
            s=s+(d[i].v*d[i].I);
        }
        double m= s*(d[tam-1].t-d[0].t);
        double E=((1/(1000.0*3600.0))*m);
        
        std::cout<<"Energia:"<<E <<std::endl;
        fprintf(g,"Energia:%.2lf \n",E);
    }

    void Copelco:: correlation()
    {
        double sv=0, sp=0;
    for(int i=0;i<tam;i++)
    {
        sv=sv+ d[i].vv;
        sp=sp +(d[i].v*d[i].I);
    }
    double mv=(sv/tam);
    double mp=(sp/tam);
    double snum=0, sd=0, sd1=0;
    for (int i = 0; i < tam; i++)
    {
      double num=(d[i].vv-mv)*(d[i].v*d[i].I-mp);
      snum=snum+num;
      sd=sd+pow((d[i].vv-mv),2);
      
      double d1=pow(((d[i].v*d[i].I)-mp),2);
      sd1=sd1+d1;
    }
    double den=sqrt(sd*sd1);
    double correlation=(-snum/den);
    std::cout<<"correlation:"<<correlation<<std::endl;
    int cortes = 0;

    for(int i=0;i<tam;i++)
    {
        if(d[i].v*d[i].I < 10)
            cortes++;
    }
    std::cout<<"los corte debajo de 10w son:"<<cortes<<std::endl;
    }