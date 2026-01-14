#ifndef PROJET_CLUEDO_CARTELIEUX_H
#define PROJET_CLUEDO_CARTELIEUX_H


#include "Carte.h"

class CarteLieux: public Carte{
public:
    CarteLieux(std::string nom, int numeroCarte, int type);
    ~CarteLieux() = default;

};

#endif //PROJET_CLUEDO_CARTELIEUX_H
