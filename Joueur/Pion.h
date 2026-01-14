#ifndef PROJET_CLUEDO_PION_H
#define PROJET_CLUEDO_PION_H

#include "Coords.h"

class Pion {
private:
    Coords m_coords;
    char m_apparence;

public:
    Pion();
    Pion(const Coords& coords, int& image);
    ~Pion();

    void saisirCoords();
    void attribCoords(int x ,int y);
    Coords getCoords()const;
    char getApparence()const;
    void setApparence(char appar);

    int calcCoords();
};

#endif //PROJET_CLUEDO_PION_H
