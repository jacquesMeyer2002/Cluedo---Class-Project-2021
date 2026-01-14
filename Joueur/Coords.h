//
// Created by stani on 11/11/2021.
//

#ifndef PROJET_CLUEDO_COORDS_H
#define PROJET_CLUEDO_COORDS_H

#include "../include.h"

class Coords {
private:
    int m_x;
    int m_y;

public:
    Coords(int x, int y);
    Coords();
    ~Coords();

    void saisir();
    void attribCoords(int x ,int y);
    int getX() const;
    int getY() const;
    int calcCoords() const;
};

#endif //PROJET_CLUEDO_COORDS_H
