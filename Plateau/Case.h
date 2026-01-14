#ifndef PROJET_CLUEDO_CASE_H
#define PROJET_CLUEDO_CASE_H


class Case {
private:
    bool m_access;
    int m_numSalle;
    char m_apparence=' ';

public:
    Case();
    Case(bool access, int numSalle);
    ~Case();


    int getNumSalle();
    void setAccess(bool access);
    void setNumSalle(int numSalle);
    void setApparence(char apparence);
    char getApparence() const;
    bool getAccess() const;
};


#endif //PROJET_CLUEDO_CASE_H
