//
// Created by stani on 11/11/2021.
//

#ifndef PROJET_CLUEDO_PIOCHE_H
#define PROJET_CLUEDO_PIOCHE_H


#include <iostream>
#include <vector>
#include "Carte.h"
#include "CarteLieux.h"
#include "CarteArme.h"
#include "CarteSuspect.h"

class Pioche {
public:
    void initpioche( );
    void afficherTailleCartes();
    void afficherToutesCartes();
    std::vector<Carte> getPioche();
    void creerEnveloppe();
    void afficherEnveloppe();
    std::vector<Carte> getEnveloppe();
    void supprimerDernier();
    Carte  returnUneCarteDeCartes(int nb);
    void swapMaison(Carte carte1,Carte carte2);
    Carte getDerniereCarte();

    std::vector<Carte> Cartes;

private:
    std::vector<Carte> Enveloppe;
};

#endif //PROJET_CLUEDO_PIOCHE_H
