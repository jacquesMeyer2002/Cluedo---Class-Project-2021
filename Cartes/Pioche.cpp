#include "Pioche.h"

void Pioche::initpioche() { //initialise la pioche qui nous permettre de distribuer les cartes
    CarteSuspect CarteSuspect1{"Ginny Weasley", 1,2 };
    Cartes.push_back(CarteSuspect1);
    CarteSuspect CarteSuspect2{"Ron Weasley", 2,2};
    Cartes.push_back(CarteSuspect2);
    CarteSuspect CarteSuspect3{"Hermione Granger", 3,2};
    Cartes.push_back(CarteSuspect3);
    CarteSuspect CarteSuspect4{"Harry Potter", 4,2};
    Cartes.push_back(CarteSuspect4);
    CarteSuspect CarteSuspect5{"Luna Lovegood", 5,2};
    Cartes.push_back(CarteSuspect5);
    CarteSuspect CarteSuspect6{"Neville Longbottom", 6,2};
    Cartes.push_back(CarteSuspect6);

    CarteArme CarteArme1{"Love Potion", 1,3};
    Cartes.push_back(CarteArme1);
    CarteArme CarteArme2{"Hypnosis", 2,3};
    Cartes.push_back(CarteArme2);
    CarteArme CarteArme3{"Snake Poison", 3,3};
    Cartes.push_back(CarteArme3);
    CarteArme CarteArme4{"Black Magic", 4,3};
    Cartes.push_back(CarteArme4);
    CarteArme CarteArme5{"Fire", 5,3};
    Cartes.push_back(CarteArme5);
    CarteArme CarteArme6{"Sleeping potion", 6,3};
    Cartes.push_back(CarteArme6);

    CarteLieux CarteLieux1{"Great Hall", 1,1};
    Cartes.push_back(CarteLieux1);
    CarteLieux CarteLieux2{"Malfoy Manor", 2,1};
    Cartes.push_back(CarteLieux2);
    CarteLieux CarteLieux3{"Hogwarts Library", 3,1};
    Cartes.push_back(CarteLieux3);
    CarteLieux CarteLieux4{"Gryffindor Common Room", 4,1};
    Cartes.push_back(CarteLieux4);
    CarteLieux CarteLieux5{"Diagon Alley", 5,1};
    Cartes.push_back(CarteLieux5);
    CarteLieux CarteLieux6{"Forbidden Forest", 6,1};
    Cartes.push_back(CarteLieux6);
    CarteLieux CarteLieux7{"Hagrids Hut", 7,1};
    Cartes.push_back(CarteLieux7);
}


void Pioche ::afficherToutesCartes(){
    for(size_t i=0;i<Cartes.size();i++){
        Cartes[i].afficherCarte();
    }
}
void Pioche ::afficherTailleCartes(){ //fonction test qui nous permet de voir le nombre de cartes dans la pioche
    std::cout<<Cartes.size();
}

std::vector<Carte>  Pioche :: getPioche(){
    return Cartes;
}

void Pioche::creerEnveloppe() { //tire aleatoirement une carte de chaque type, et la met dans l enveloppe
    //int randNum = rand()%(max-min + 1) + min;
    int nbAleatoir , nbAleatoir1, nbAleatoir2;
    nbAleatoir = rand() % (19-13+1)+13; //pour tirer une carte arme
    Enveloppe.push_back(Cartes[nbAleatoir]);

    nbAleatoir1 = rand() % 5+1; //pour tirer une carte suspect
    Enveloppe.push_back(Cartes[nbAleatoir1]);

    nbAleatoir2 = rand() % (12-6+1)+6; //pour tirer une carte lieu
    Enveloppe.push_back(Cartes[nbAleatoir2]);

    std::swap(Cartes[nbAleatoir], Cartes.back()); //supprime pour plus qu elles soient tiree
    Cartes.pop_back();
    std::swap(Cartes[nbAleatoir1], Cartes.back());
    Cartes.pop_back();
    std::swap(Cartes[nbAleatoir2], Cartes.back());
    Cartes.pop_back();

}

void Pioche ::afficherEnveloppe(){ //fonction test pour voir les reponses
    std::cout<<"L enveloppe contient les cartes : "<<std::endl;
    for(int i=0;i< 3;i++){
        Enveloppe[i].afficherCarte();
    }
}

std::vector<Carte> Pioche ::getEnveloppe(){
    return Enveloppe;
}
void  Pioche::swapMaison(Carte carte1,Carte carte2){
    std::swap(carte1,carte2);
}

Carte  Pioche::returnUneCarteDeCartes(int nb){
    return Cartes[nb];
}
Carte  Pioche::getDerniereCarte(){
    return Cartes.back();
}

void Pioche::supprimerDernier(){
    Cartes.pop_back();
}