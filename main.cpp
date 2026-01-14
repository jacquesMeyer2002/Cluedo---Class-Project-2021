#include "include.h"
#include "fonctions.h"


int main() {

    srand(static_cast <unsigned int> (time(nullptr)));
    int choix3 = 0;
    do {
        int choix1, choix2, win, tour = 0;
        Pioche pioche;
        Plateau plateau;
        pioche.initpioche();
        pioche.creerEnveloppe(); //initialise enveloppe
        Joueur joueurActuel;
        //pioche.afficherEnveloppe(); //fonction test Permet de voir la solution
        std::cout << std::endl << "-------------- Debut de la Partie ------------- " << std::endl;
        do {
            std::cout << "Que souahitez vous faire ?" << std::endl
                      << "  1) Lancer une partie" << std::endl
                      << "  2) Quitter" << std::endl;
            std::cin >> choix1;
        } while (choix1 != 1 && choix1 != 2);
        switch (choix1) {
            case 1: {

                plateau.initJoueur(pioche); //creer les joueur + sauvegarde
                plateau.initPlateau();//creer le tableau
                do {
                    do {
                        joueurActuel = plateau.getTousLesJoueurs()[tour]; //définition du joueur dont s'est le tour

                        std::cout << "-------------------Tour du Joueur " << plateau.getTousLesJoueurs()[tour].getNom()
                                  << " -------------------\n"
                                  << std::endl;
                        joueurActuel.afficherCartes();
                        do {
                            std::cout << "Que souhaitez vous faire ?" << std::endl
                                      << "  1) Deplacement" << std::endl
                                      << "  2) Soupconner" << std::endl
                                      << "  3) Accuser" << std::endl
                                      << "  4) Sauter son tour" << std::endl;

                            std::cin >> choix2;
                        } while (choix2 > 5);

                        switch (choix2) {
                            case 1 : {
                                plateau.afficherPlateau();
                                plateau.deplacer(joueurActuel, tour);

                                break;
                            }
                            case 2 : {
                                plateau.soupconner(tour);
                                break;
                            }
                            case 3: {
                                win = plateau.accuser(pioche.getEnveloppe(), win, plateau, tour);
                                break;
                            }
                            case 4: {
                                std::cout << "prochain joueur " << std::endl;

                                break;
                            }
                            default: {
                                std::cout << "easter egg lol" << std::endl;
                            }
                        }
                        plateau.setPlayer(joueurActuel, tour); //prise en compte des modifs sur le joueur dans le tablea de joueur
                        if (choix2 != 3) {
                            tour++; //passage tour suivant sauf si un jouer est éliminé
                        }
                        //std::cout<<plateau.getNbJoueur()<<std::endl; //pour voir si le joueur est bien elimine apres avoir accuse
                    } while (tour < plateau.getTousLesJoueurs().size() && win != 3 &&
                             plateau.getTousLesJoueurs().size() != 1);
                    tour = 0; //on repasse au premier joueur

                } while (win != 3 && plateau.getTousLesJoueurs().size() != 1 );//fin si un gagnant ou si que 1 joueur
                plateau.sauvegardeFinPartie(tour); //sauvegarde des joueurs
                std::cout << "C'est gagne !! " << plateau.getTousLesJoueurs()[tour].getNom()
                          << " ton nombre de victoire a ete mis a jour\n" << std::endl;

                std::cout << "Voulez vous relancer une partie ? : 0 non , 1 oui  " << std::endl;
                std::cin >> choix3;
                std::cout << std::endl << std::endl;


                break;
            }
            case 2: {
                break;
            }
        }
    } while (choix3);
    std::cout << "Merci d avoir jouer avec nous ! ";
    return 0;
}
