#ifndef PROJET_CLUEDO_JOUEUR_H
#define PROJET_CLUEDO_JOUEUR_H

#include "Pion.h"
#include "../Cartes/Carte.h"
#include "../Cartes/Pioche.h"

#include "../include.h"

class Joueur {
private:
    std::string m_nom;
    std::string m_niveau;

    int m_nbPartie;
    int m_nbWin;

    std::vector<Carte> m_mainJoueur;

    Pion m_pion;

    bool m_IA;
public:
    Joueur(char nom, char niveau, int nbPartie, int nbWin, std::vector<Carte> deck, const Pion &pion, bool IA);
    Joueur();
    ~Joueur();

    Pion getPion();
    std::string getNom() const;
    std::vector<Carte> getDeck() const;
    bool getIA() const;

    int nbAleaDes();

    void setnbPartie(int nbPartie);
    void setnbWin(int nbWin);
    int getNbPartie();
    int getNbWin();

    void donnerLvl();
    void afficherNom()const;

    void demanderApparence();
    void demanderNom(int i);

    void recevoirMain(Pioche &Pioche);
    void afficherCartes();

    void saisirCoords();
    int calcCoords();

    void attribCoords(int x, int y);
};

#endif //PROJET_CLUEDO_JOUEUR_H
