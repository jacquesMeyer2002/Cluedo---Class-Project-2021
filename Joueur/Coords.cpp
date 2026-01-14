#include "Coords.h"

Coords::Coords(int x, int y) {
    m_x = x;
    m_y = y;
}
Coords::Coords() : Coords(0,0) {};
Coords::~Coords() = default;

void Coords::saisir(){
    std::cout << " x = ";
    std::cin >> m_x;
    std::cout << "y = ";
    std::cin >> m_y;
}

void Coords::attribCoords(int x, int y) {
    m_x = x;
    m_y = y;
}

int Coords::getX() const {return m_x;}

int Coords::getY() const {return m_y;}

int Coords::calcCoords() const{
    if(m_x==0 && m_y==0) return 0;
    else if (m_x==0 && m_y!=0) return (m_y-1)*14;
    else if (m_y==0 && m_x!=0) return m_x-1;
    else return (m_y-1)*14+m_x-1;
}




