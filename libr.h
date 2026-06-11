#pragma once
#include <iostream>

struct dato
{
    double vv;
    double v;
    double I;
    double t;
};


class Copelco
{
private:
    dato *d;
    int tam;

public:
    Copelco(FILE *f);
    ~Copelco();
    void print();
    void velocidad(FILE *g);
    void tension(FILE *g);
    void corriente(FILE *g);
    void potencia(FILE *g);
    void energia(FILE *g);
    void correlation();
  
};