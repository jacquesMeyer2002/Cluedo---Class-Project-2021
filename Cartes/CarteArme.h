#ifndef PROJET_CLUEDO_CARTEARME_H
#define PROJET_CLUEDO_CARTEARME_H

#include "../include.h"
#include "Carte.h"

class CarteArme : public Carte {
public:
    CarteArme(std::string nom, int numeroCarte, int type);
    ~CarteArme() = default;

};

#endif //PROJET_CLUEDO_CARTEARME_H
