#include "Case.h"

Case::Case() : m_numSalle{0}, m_access{true} {};
Case::Case(bool access, int numSalle) {
    m_access=access;
    m_numSalle=numSalle;
}
Case::~Case() = default;

void Case::setAccess(bool access) {
    m_access=access;
}

void Case::setNumSalle(int numSalle) {
    m_numSalle=numSalle;
}

void Case::setApparence(char apparence){
    m_apparence=apparence;
}

char Case::getApparence() const {
    return m_apparence;
}

int Case::getNumSalle() {
    return m_numSalle;
}

bool Case::getAccess() const{
    return m_access;
}
