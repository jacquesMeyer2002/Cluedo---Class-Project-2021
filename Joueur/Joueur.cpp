#include "Joueur.h"

Joueur::Joueur() {
    m_nom = "Unknown";
    m_niveau = "Unknown";
    m_nbPartie = 0;
    m_nbWin = 0;
    m_pion = Pion();
    m_IA=false;
}
Joueur::Joueur(char nom, char niveau, int nbPartie, int nbWin, std::vector<Carte> deck, const Pion & pion, bool IA) {
    m_nom = nom;
    m_niveau = niveau;
    m_nbPartie = nbPartie;
    m_nbWin = nbWin;
    m_pion = pion;
    m_IA=IA;
}
Joueur::~Joueur() = default;

void Joueur::setnbPartie(int nbPartie) {
    m_nbPartie = nbPartie;
}
void Joueur::setnbWin(int nbWin) {
    m_nbWin = nbWin;
}

std::string Joueur::getNom() const {
    return m_nom;
}
Pion Joueur::getPion() {
    return m_pion;
}
std::vector<Carte> Joueur::getDeck() const {
    return m_mainJoueur;
}
bool Joueur::getIA() const {
    return m_IA;
}

int Joueur::getNbPartie() {
    return m_nbPartie;
}
int Joueur:: getNbWin() {
    return m_nbWin;
}

int Joueur::nbAleaDes() {
    int n;

    n = rand() % (12 - 2 + 1) + 2;

    //si pas IA
    if (!m_IA){
        std::cout << "Vous avez tirer un " << n << std::endl << "Vous pouvez vous deplacer de " << n << " cases !"
                  << std::endl;
    }
/*
    //si IA
    if (m_IA){
        std::cout << "L'IA a tirer un " << n << std::endl << "Elle peut se deplacer de " << n << " cases !"
                  << std::endl;
    }
*/
    return n;
}

void Joueur::donnerLvl() {
    //on détermine le niveau en fonction des parties jouées
    if (m_nbPartie < 2) {
        m_niveau = "Novice";
    }
    if (m_nbPartie > 2 && m_nbPartie < 5) {
        m_niveau = "Amateur";
    }
    if (m_nbPartie > 5 && m_nbPartie < 10) {
        m_niveau = "Intermediaire";
    }
    if (m_nbPartie > 10) {
        m_niveau = "Expert";
    }
    //on donne les stats
    std::cout << "Le joueur " << m_nom << " a joue " << m_nbPartie << " partie(s) et a gagne " << m_nbWin
              << " partie(s). Il a le niveau : "
              << m_niveau << std::endl;
}
void Joueur::demanderNom(int i) {
    std::cout << "Joueur " << i << " : Veuillez saisir votre nom svp : " << std::endl;
    std::cin >> m_nom;
}
void Joueur::demanderApparence() {
    char appar;
    std::cout << "Veuillez saisir votre apparence de pion svp : " << std::endl;
    std::cin >> appar;
    m_pion.setApparence(appar);
}

void Joueur::recevoirMain(Pioche &Pioche) { //tire une carte aleatoirement, la supprime de la pioche et lajoute a la main du joueur

    int nbAleatoir;
    if (Pioche.getPioche().size()) {
        nbAleatoir = rand() % Pioche.getPioche().size();
        m_mainJoueur.push_back(Pioche.returnUneCarteDeCartes(nbAleatoir));
        std::swap(Pioche.Cartes[nbAleatoir], Pioche.Cartes.back());
        // Pioche.swapMaison(Pioche.returnUneCarteDeCartes(nbAleatoir), Pioche.getDerniereCarte());

        //provisoir=Pioche.Cartes.back();
        //Pioche.Cartes.back()=Pioche.Cartes[nbAleatoir];
        //Pioche.Cartes[nbAleatoir]=provisoir;
        Pioche.supprimerDernier();
    }
    //else {std::cout<<"plus de cartes"<<std::endl;}
}
void Joueur::afficherCartes() {
    std::cout << "Les cartes de " << m_nom << " sont : " << std::endl;
    for (size_t i = 0; i < m_mainJoueur.size(); i++) {
        m_mainJoueur[i].afficherCarte();
    }
    std::cout << std::endl;
}
void Joueur::afficherNom() const {
    std::cout << m_nom;
}

void Joueur::saisirCoords() {
    m_pion.saisirCoords();
}
int Joueur::calcCoords() {
    return m_pion.calcCoords();
}
void Joueur::attribCoords(int x, int y) {
    m_pion.attribCoords(x, y);
}
