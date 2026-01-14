#ifndef PROJET_CLUEDO_CARTE_H
#define PROJET_CLUEDO_CARTE_H


#include "../include.h"
#

class Carte  {
public:
    Carte(std::string nom, int numeroCarte,int type);
    Carte();
    ~Carte() = default;

    int GetNumeroCarte() const;
    int getType() const;

    virtual void afficherCarte() const;
    void afficherNomCarte() const;

protected:
    std::string m_nom;
    int m_numeroCarte;
    int m_type;
};


#endif //PROJET_CLUEDO_CARTE_H
