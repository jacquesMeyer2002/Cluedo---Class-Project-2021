#ifndef PROJET_CLUEDO_PLATEAU_H
#define PROJET_CLUEDO_PLATEAU_H

#include "../include.h"
#include "Case.h"
#include "../Joueur/Joueur.h"
#include "fstream"



class Plateau {
private:
    Case m_board[196];
    std::vector<Joueur> m_allPlayer;

public:
    Plateau();
    Plateau(std::vector<Joueur>& allPlayer, Case board[600]);
    ~Plateau();

    size_t getNbJoueur();
    std::vector<Joueur> getTousLesJoueurs ();

    void setPlayer(Joueur actuelJ, int tour);

    void DistribuerCartesAllPlayer(Pioche& Pioche);
    void initJoueur(Pioche& Pioche );
    void supprimerJoueur(int tour);

    void afficherPlateau();
    void initPlateau();
    void sauvegardeFinPartie(int tour);

    int accuser(std::vector<Carte> enveloppe, int win, Plateau &plateau, int tour);
    void soupconner(int tour);
    void deplacer(Joueur& actuelJ, int tour);

    void afficherAccess(Joueur actuelJ);
    bool verifAccess(Pion pion);
    };


#endif //PROJET_CLUEDO_PLATEAU_H
