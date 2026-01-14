#ifndef PROJET_CLUEDO_CARTESUSPECT_H
#define PROJET_CLUEDO_CARTESUSPECT_H


#include "Carte.h"


class CarteSuspect : public Carte {
public:
    CarteSuspect(std::string nom, int numeroCarte,int type);
    ~CarteSuspect() = default;

};

#endif //PROJET_CLUEDO_CARTESUSPECT_H
