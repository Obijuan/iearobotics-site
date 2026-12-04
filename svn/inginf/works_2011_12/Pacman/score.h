#ifndef SCORE_H
#define SCORE_H

#include "objectgl.h"
#include <iostream>
#include <fstream>

using namespace std;

class Score: public ObjectGL
{
public:
    // Constructor y Destructor
    Score(int x, int y, double Points, int NumMonedas, vector<ObjectGL*>* world);
        virtual ~Score(){}

    // Funciones
    void drawGL() const;
    void simulate();

    void GhostPoints();
    void AddPoints();

    void SetScore();
    double GetScore();

    void AddCoin();
    void ResetCoin();

    int GetNumMonedas();
    void SetNumMonedas(int num);

    void SetName(string nombre);
    string GetName();

    void FicherosSalida();
    void FicherosEntrada();

private:

    //Atributos
    double Points;
    int NumMonedas;
    string Name;
    double Highscore;



};

#endif // SCORE_H
