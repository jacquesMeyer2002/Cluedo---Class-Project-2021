#include "Carte.h"

Carte::Carte(){
    m_nom="inconnu";
    m_numeroCarte =999;
}

Carte::Carte(std::string nom,int numeroCarte, int type )
        : m_nom {nom},m_numeroCarte{numeroCarte}, m_type{type}{}

void Carte::afficherNomCarte() const{
    std::cout<< m_nom;
}


int Carte::GetNumeroCarte() const{
    return m_numeroCarte;
}

void Carte::afficherCarte() const {
    std::cout<<m_numeroCarte<<" : "<<m_nom<<std::endl;
}

int Carte::getType() const {
    return m_type;
}