#include "Pion.h"

Pion::Pion() {
    m_coords={0,0};
    m_apparence=' ';
}
Pion::Pion(const Coords& coords, int &image) {
    m_coords = coords;
    //m_image = image;
}
Pion::~Pion() = default;

Coords Pion::getCoords()const{return m_coords;}

void Pion::saisirCoords(){
    m_coords.saisir();
}

void Pion::attribCoords(int x,int y){m_coords.attribCoords(x, y);}

char Pion::getApparence()const {
    return m_apparence;
}

void Pion::setApparence(char appar){
    m_apparence=appar;
}

int Pion::calcCoords(){
    return m_coords.calcCoords();
}



