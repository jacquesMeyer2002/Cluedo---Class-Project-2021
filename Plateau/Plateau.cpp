#include "Plateau.h"

Plateau::Plateau() {
    //init board
    for (auto &i: m_board) {
        i = Case();
    }

}

Plateau::Plateau(std::vector<Joueur> &allPlayer, Case *board) {
    //init board
    for (int i = 0; i < 600; ++i) {
        m_board[i] = board[i];
    }

    //init allJoueur
    m_allPlayer = allPlayer;
}

Plateau::~Plateau() = default;

size_t Plateau::getNbJoueur() {
    return m_allPlayer.size();
}

std::vector<Joueur> Plateau::getTousLesJoueurs() {
    return m_allPlayer;
}

//mutateurs
void Plateau::setPlayer(Joueur actuelJ, int tour) {
    m_allPlayer[tour] = actuelJ;
}

void Plateau::sauvegardeFinPartie(int tour) {
    std::ofstream Sauvegarde("Sauvegarde.txt", std::ios::app);
    for (size_t i = 0; i < getNbJoueur(); i++) {
        if (i == tour) { //permet dajouter une victoire au gagnant
            Sauvegarde << m_allPlayer[i].getNom() << std::endl;
            Sauvegarde << m_allPlayer[i].getNbPartie() + 1 << std::endl;
            Sauvegarde << m_allPlayer[i].getNbWin() + 1 << std::endl;
        } else { //sinon juste +1 nb parties
            Sauvegarde << m_allPlayer[i].getNom() << std::endl;
            Sauvegarde << m_allPlayer[i].getNbPartie() + 1 << std::endl;
            Sauvegarde << m_allPlayer[i].getNbWin() << std::endl;
        }
    }
    Sauvegarde.close();
}

//joueur
void Plateau::initJoueur(Pioche &Pioche) {
    int compte;
    int nbJoueur = 0;

    do {
        std::cout << "Combien de joueur ?" << std::endl;
        std::cin >> nbJoueur;
    } while (nbJoueur > 7 || nbJoueur < 2); // tant qu'il n'y a pas le bon nombre de joueurs
    for (int i = 0; i < nbJoueur; i++) {
        std::cout << "--------------Joueur" << i + 1 << "------------------\n" << std::endl;
        Joueur joueur;
        int nbWin, nbPartie;
        do {
            std::cout << "Joueur " << i + 1 << " Avez vous deja un compte ?" << std::endl << "0 : non , 1 : oui\n";
            std::cin >> compte;
        } while (compte != 1 && (compte != 0));

        if (compte == 0) {
            std::cout << "Nous allons vous faire un compte " << std::endl; //m_nbWin,nbPartie
            joueur.demanderNom(i + 1);
            std::ofstream Sauvegarde("Sauvegarde.txt", std::ios::app);//On essaye d'ouvrir le fichier
            if (Sauvegarde)  //On teste si tout est OK
            {
                //Tout est OK, on peut utiliser le fichier

                joueur.setnbPartie(1);
                joueur.setnbWin(0);

                Sauvegarde << joueur.getNom() << std::endl;
                Sauvegarde << "1" << std::endl; //car aura fait 1 partie et 0 win
                Sauvegarde << "0" << std::endl;
                Sauvegarde.close();

                std::cout << "Votre nombre de parties et votre nombre de victoires sont mis a 0 " << std::endl;
                std::cout << "Votre nombre de parties est inferieur a 3, vous etes donc debutant \n " << std::endl;

            } else {
                std::cout << "ERREUR: Impossible d'ouvrir le fichier." << std::endl;
            }
        } else if (compte == 1) { //si possede un compte
            std::cout << "Nous allons recuperer votre compte" << std::endl;
            joueur.demanderNom(i + 1);
            std::ifstream Sauvegarde("Sauvegarde.txt");  //Ouverture d'un fichier en lecture
            if (Sauvegarde) {//Tout est prêt pour la lecture.
                int NbfoisMemeJoueur = 0;
                int compteur = 0;
                std::string ligne; //Une variable pour stocker les lignes lues

                while ((getline(Sauvegarde, ligne))) {
                    if (ligne == joueur.getNom()) {
                        NbfoisMemeJoueur++; //compte le nombre de connexion du joueur (nb foid nom apparait dans .txt)
                    }
                }
                Sauvegarde.close();
                std::ifstream Sauvegarde("Sauvegarde.txt");//mettre curceur au debut
                //Sauvegarde.seekg(1, std::ios::beg); //mettre curceur au debut

                while ((getline(Sauvegarde, ligne))) { //permet dafficher la derniere connexion du joueur
                    if (ligne == joueur.getNom()) {
                        compteur++;
                        if (compteur == NbfoisMemeJoueur) {
                            std::cout << "Nom :" << joueur.getNom() << std::endl;
                            std::getline(Sauvegarde, ligne);
                            int a = std::stoi(ligne);
                            joueur.setnbPartie(a + 1);
                            std::cout << "nombre de parties : " << a << std::endl;
                            // Sauvegarde.seekg(1,  std::ios::cur);
                            std::getline(Sauvegarde, ligne);
                            int b = std::stoi(ligne);
                            joueur.setnbWin(b);
                            std::cout << "nombre de victoires : " << b << std::endl;
                            if (a + 1 < 3) {
                                std::cout << "Votre nombre de parties est inferieur a 3, vous etes donc debutant \n "
                                          << std::endl;
                            } else {
                                std::cout
                                        << "Votre nombre de parties est superieur a 3, vous etes donc un joueur experimente\n"
                                        << std::endl;
                            }
                        }
                    }
                }
                if (compteur == 0) { //si le nom apparait pas dans le .txt
                    std::cout << "Votre compte est introuvable" << std::endl;
                }
                Sauvegarde.close();
            }

        } else {
            std::cout << "ERREUR: Impossible d'ouvrir le fichier en lecture." << std::endl;
        }
        //init pion joueur debut de partie
        joueur.demanderApparence();
        if (i == 0) joueur.attribCoords(6, 0);
        else if (i == 1) joueur.attribCoords(14, 6);
        else if (i == 2) joueur.attribCoords(1, 5);
        else if (i == 3) joueur.attribCoords(6, 12);
        else if (i == 4) joueur.attribCoords(12, 10);
        else if (i == 5) joueur.attribCoords(9, 13);
        m_allPlayer.push_back(joueur);
    }

    DistribuerCartesAllPlayer(Pioche);
}

void Plateau::supprimerJoueur(int tour) { //supprime joueur
    std::cout << "Le joueur " << m_allPlayer[tour].getNom() << " est elimine, son accusation sest revele etre fausse"
              << std::endl;
    std::swap(m_allPlayer.back(), m_allPlayer[tour]); //met a la fin
    m_allPlayer.pop_back(); //supprime dernier


}

void Plateau::DistribuerCartesAllPlayer(Pioche &Pioche) {

    //en fonction du nombre de joueur, les joueurs ont un nombre de carte different,
    // toutes les cartes sont distribuees

    int nbCartesParPersonneMax;
    if (getNbJoueur() == 3) {
        nbCartesParPersonneMax = 6;
    } else if (getNbJoueur() == 4) {
        nbCartesParPersonneMax = 4;
    } else if (getNbJoueur() == 5) {
        nbCartesParPersonneMax = 4;
    } else {
        nbCartesParPersonneMax = 3;
    }
    for (size_t i = 0; i < nbCartesParPersonneMax; i++) {
        for (size_t i = 0; i < m_allPlayer.size(); i++) {
            m_allPlayer[i].recevoirMain(Pioche);
        }
    }
}

//plateau
void Plateau::afficherPlateau() {
    int nb = 1;
    char lettre = 65;
    int coord = 0;
    int coordsJ;

    char angleHautG = 218;
    char angleHautD = 191;
    char angleBasG = 192;
    char angleBasD = 217;

    char barreHori = 196;
    char barreHoriMilieuBas = 194;
    char barreHoriMilieuHaut = 193;

    char barreVertiMilieuD = 195;
    char barreVertiMilieuG = 180;
    char barreVerti = 124;

    char croix = 197;

    char porteVerti = 186;
    char porteHori = 205;

    std::string espaceGrand = "   ";
    std::string espacePetit = "  ";
    std::string espaceDebut = "    ";
    std::string espaceDemiColonne = "   ";

    //actualise tableau
    for (auto &i: m_board) {
        i.setApparence(' ');
    }

    //passage secret
    m_board[0].setApparence('+');
    m_board[195].setApparence('+');

    //affichage pion
    for (auto &player: m_allPlayer) {
        coordsJ = player.calcCoords();
        m_board[coordsJ].setApparence(player.getPion().getApparence());
    }


    //placement lettres fixes tableau
    std::cout << "\t";
    for (int i = 0; i < 14; ++i) {
        std::cout << i + 1 << "\t";
        lettre++;
    }
    std::cout << std::endl;

    //1ere ligne
    std::cout << "    " << angleHautG;
    for (int i = 0; i < 14; ++i) {
        for (int j = 0; j < 7; ++j) {
            std::cout << barreHori;
        }
        if (i != 13) std::cout << barreHoriMilieuBas;
        else std::cout << angleHautD << std::endl;
    }

    //2,3,4emes lignes
    for (int i = 0; i < 4; ++i) {

        //ligne chiffre
        std::cout << nb << espaceGrand << barreVerti;
        nb++;
        //salle corner haut gauche
        for (int j = 0; j < 5; ++j) {
            if (j != 4) std::cout << "    " << m_board[coord].getApparence() << "   ";
            else std::cout << "   " << m_board[coord].getApparence() << "   ";
            coord++;
        }

        //inter salle
        if (i == 1) std::cout << porteVerti;
        else std::cout << barreVerti;
        for (int j = 0; j < 4; ++j) {
            if (j == 3 && i == 1) std::cout << "   " << m_board[coord].getApparence() << "   " << porteVerti;
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }

        //salle corner haut droit
        for (int j = 0; j < 5; ++j) {
            if (j != 4) std::cout << "    " << m_board[coord].getApparence() << "   ";
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }
        std::cout << std::endl;

        //ligne inter chiffre
        std::cout << espaceGrand << " " << barreVertiMilieuD;

        //sale corner haut gauche
        for (int j = 0; j < 5; ++j) {

            if (i == 1) {
                if (j == 2) std::cout << " Great Hall ";
                else if (j != 4) std::cout << "      ";
                else std::cout << "         ";
            } else if (i == 3) {
                if (j == 1) {
                    for (int k = 0; k < 7; ++k) {
                        std::cout << porteHori;
                    }
                } else
                    for (int k = 0; k < 7; ++k) {
                        std::cout << barreHori;
                    }
                if (j != 4)std::cout << croix;

            } else if (j != 4) std::cout << "        ";
            else std::cout << "       ";
        }

        //inter salle
        std::cout << croix;
        for (int j = 0; j < 4; ++j) {
            for (int k = 0; k < 7; ++k) {
                std::cout << barreHori;
            }
            std::cout << croix;
        }

        for (int j = 0; j < 5; ++j) {
            //sale corner haut droit
            if (i == 1) {
                if (j == 2) std::cout << " Malfoy Manor";
                else if (j != 4) std::cout << "      ";
                else std::cout << "        " << barreVertiMilieuG;
            } else if (i == 3) {
                if (j == 1) {
                    for (int k = 0; k < 7; ++k) {
                        std::cout << porteHori;
                    }
                } else
                    for (int k = 0; k < 7; ++k) {
                        std::cout << barreHori;
                    }
                if (j != 4)std::cout << croix;
                else std::cout << barreVertiMilieuG;
            } else if (j != 4) std::cout << "        ";
            else std::cout << "       " << barreVertiMilieuG;
        }
        std::cout << std::endl;
    }

    //5,6emes lignes
    for (int i = 0; i < 2; ++i) {
        std::cout << nb << espaceGrand << barreVerti;
        for (int j = 0; j < 14; ++j) {
            std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }
        std::cout << std::endl << espaceGrand << " " << barreVertiMilieuD;
        for (int j = 0; j < 14; ++j) {
            if (i == 1 && j == 0 || i == 1 && j == 11 || i == 1 && j == 6) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << porteHori;
                }
                std::cout << croix;
            } else {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                std::cout << croix;
            }
        }
        nb++;
        std::cout << std::endl;
    }

    //7,8emes lignes
    for (int i = 0; i < 2; ++i) {

        //ligne chiffre
        std::cout << nb << espaceGrand << barreVerti;
        nb++;
        //salle middle gauche
        for (int j = 0; j < 4; ++j) {
            if (j != 3) std::cout << "   " << m_board[coord].getApparence() << "    ";
            else std::cout << "   " << m_board[coord].getApparence() << "   ";
            coord++;
        }

        //inter salle
        std::cout << barreVerti;
        for (int j = 0; j < 6; ++j) {
            //salle middle
            if (j == 1 && i == 0) std::cout << "   " << m_board[coord].getApparence() << "   " << porteVerti;
            else if (j == 2) std::cout << "   " << m_board[coord].getApparence() << "    ";
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }

        //salle middle droit
        for (int j = 0; j < 4; ++j) {
            if (j != 3) std::cout << "   " << m_board[coord].getApparence() << "    ";
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }
        std::cout << std::endl;

        //ligne inter chiffre
        std::cout << espaceGrand << " " << barreVertiMilieuD;

        //sale middle gauche
        for (int j = 0; j < 4; ++j) {

            if (i == 0) {
                if (j == 1) std::cout << "Hogwarts Library";
                else if (j != 4) std::cout << "     ";
                else std::cout << "        ";
            } else if (i == 1 && j == 2) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << porteHori;
                }
                std::cout << croix;
            } else {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                if (j != 3)std::cout << croix;
            }

        }

        //inter salle
        std::cout << croix;
        for (int j = 0; j < 6; ++j) {
            if (i == 0) {
                //salle middle
                if (j == 2) {

                    std::cout << " Hagrid s Hut ";

                    std::cout << " ";
                } else if (j == 3) {
                    std::cout << croix;
                } else {
                    for (int k = 0; k < 7; ++k) {
                        std::cout << barreHori;
                    }
                    std::cout << croix;
                }
            } else {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                std::cout << croix;
            }
        }

        for (int j = 0; j < 4; ++j) {
            //sale middle droit
            if (i == 0) {
                if (j == 0) std::cout << "     Gryffindor Common Room    ";
                else if (j == 3) std::cout << barreVertiMilieuG;
            } else if (i == 1 && j == 2) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << porteHori;
                }
                std::cout << croix;
            } else if (i == 1) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                std::cout << croix;
            }

        }
        std::cout << std::endl;
    }

    //9,10emes lignes
    for (int i = 0; i < 2; ++i) {
        if (i == 0) std::cout << nb << espaceGrand << barreVerti;
        else std::cout << nb << espacePetit << barreVerti;
        for (int j = 0; j < 14; ++j) {
            std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }
        std::cout << std::endl << espaceGrand << " " << barreVertiMilieuD;
        for (int j = 0; j < 14; ++j) {
            if (i == 1 && j == 3 || i == 1 && j == 11) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << porteHori;
                }
            } else {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
            }
            std::cout << croix;
        }
        nb++;
        std::cout << std::endl;
    }

    //11,12,13,14emes lignes
    for (int i = 0; i < 4; ++i) {

        //ligne chiffre
        std::cout << nb << espacePetit << barreVerti;
        nb++;
        //salle corner bas gauche
        for (int j = 0; j < 5; ++j) {
            if (j != 4) std::cout << "   " << m_board[coord].getApparence() << "    ";
            else std::cout << "   " << m_board[coord].getApparence() << "   ";
            coord++;
        }

        //inter salle
        if (i == 3) std::cout << porteVerti;
        else std::cout << barreVerti;
        for (int j = 0; j < 4; ++j) {
            if (i == 2 && j == 3) std::cout << "   " << m_board[coord].getApparence() << "   " << porteVerti;
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }

        //salle corner bas droit
        for (int j = 0; j < 5; ++j) {
            if (j != 4) std::cout << "   " << m_board[coord].getApparence() << "    ";
            else std::cout << "   " << m_board[coord].getApparence() << "   " << barreVerti;
            coord++;
        }
        std::cout << std::endl;

        //ligne inter chiffre
        if (i == 3) std::cout << espaceGrand << " " << angleBasG;
        else std::cout << espaceGrand << " " << barreVertiMilieuD;

        //sale corner bas gauche
        for (int j = 0; j < 5; ++j) {

            if (i == 1) {
                if (j == 2) std::cout << " Diagon Alley ";
                else if (j != 4) std::cout << "      ";
                else std::cout << "       ";
            } else if (i == 3) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                if (j != 4)std::cout << barreHoriMilieuHaut;

            } else if (j != 4) std::cout << "        ";
            else std::cout << "       ";
        }

        //inter salle
        if (i == 3) std::cout << barreHoriMilieuHaut;
        else std::cout << croix;
        for (int j = 0; j < 4; ++j) {
            if (i == 3) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                std::cout << barreHoriMilieuHaut;
            } else {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                std::cout << croix;
            }
        }

        for (int j = 0; j < 5; ++j) {
            //sale corner bas droit
            if (i == 1) {
                if (j == 2) std::cout << "Forbidden Forest";
                else if (j != 4) std::cout << "      ";
                else std::cout << "     " << barreVertiMilieuG;
            } else if (i == 3) {
                for (int k = 0; k < 7; ++k) {
                    std::cout << barreHori;
                }
                if (j != 4)std::cout << barreHoriMilieuHaut;
                else std::cout << angleBasD;
            } else if (j != 4) std::cout << "        ";
            else std::cout << "       " << barreVertiMilieuG;
        }
        std::cout << std::endl;
    }

}

void Plateau::initPlateau() {

    for (int i = 0; i < 196; ++i) {

        //1ere salle
        if (i < 5 || i > 13 && i < 18 || i > 27 && i < 33 || i > 43 && i < 47 || i == 42) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(1);
        }
            //porte
        else if (i == 18 || i == 43) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(1);
        }


            //2eme salle
        else if (i > 8 && i < 14 || i > 23 && i < 28 || i > 36 && i < 42 || i == 51 || i > 52 && i < 56) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(2);
        }
            //porte
        else if (i == 23 || i == 52) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(2);
        }

            //3eme salle
        else if (i > 84 && i < 88 || i > 97 && i < 100 || i == 101) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(3);
        } else if (i == 84 || i == 100) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(3);
        }

            //4eme salle
        else if (i == 91 || i == 104 || i == 105) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(7);
        } else if (i == 90) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(7);
        }

            //5eme salle
        else if (i > 95 && i < 98 || i == 94 || i == 111 || i > 107 && i < 110) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(4);
        } else if (i == 95 || i == 110) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(4);
        }

            //6eme salle
        else if (i > 139 && i < 143 || i == 144 || i > 153 && i < 159 || i > 167 && i < 172 || i > 181 && i < 186) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(5);
        } else if (i == 143 || i == 186) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(5);
        }

            //7eme salle
        else if (i == 149 || i == 150 || i > 151 && i < 154 || i > 162 && i < 168 || i > 177 && i < 182 ||
                 i > 190 && i < 196) {
            m_board[i].setAccess(false);
            m_board[i].setNumSalle(6);
        } else if (i == 151 || i == 177) {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(6);
        } else {
            m_board[i].setAccess(true);
            m_board[i].setNumSalle(0);
        }


    }
}

//tour d'un joueur
int Plateau::accuser(std::vector<Carte> enveloppe, int win, Plateau &plateau, int tour) {
    int l, p, w;
    do {
        std::cout << "Ou a eu lieu le crime ?" << std::endl;
        std::cout << "1) Great Hall\n"
                     "2) Malfoy Manor\n"
                     "3) Hogwarts Library\n"
                     "4) Gryffindor Common Room\n"
                     "5) Diagon Alley\n"
                     "6) Forbidden Forest\n"
                     "7) Hagrid’s Hut\n" << std::endl;
        std::cin >> l;
    } while (l > 7 || l < 1); // choix du lieu
    if (l == enveloppe[0].GetNumeroCarte()) { // verification si le numero correspond à la premiere case de l'enveloppe qui contient le lieu du crime
        win += 1;
    }
    do {
        std::cout << "Qui a commis le crime ?" << std::endl;
        std::cout << "1) Ginny Weasley\n"
                     "2) Ron Weasley\n"
                     "3) Hermione Granger\n"
                     "4) Harry Potter\n"
                     "5) Luna Lovegood\n"
                     "6) Neville Longbottom\n" << std::endl;
        std::cin >> p;
    } while (p > 6 || p < 1);

    if (p == enveloppe[1].GetNumeroCarte()) { // verification si le numero correspond à la premiere case de l'enveloppe qui contient le coupable du crime
        win += 1;
    }
    do {
        std::cout << "Avec quelle arme le crime a-t-il etait commis ?" << std::endl;
        std::cout << "1) Love Potion\n"
                     "2) Hypnosis\n"
                     "3) Snake Poison\n"
                     "4) Black Magic\n"
                     "5) Fire\n"
                     "6) Sleeping potion" << std::endl;
        std::cin >> w;
    } while (w > 6 || w < 1);
    if (w == enveloppe[2].GetNumeroCarte()) {// verification si le numero correspond à la premiere case de l'enveloppe qui contient l'arme du crime
        win += 1;
    }
    if (win != 3) {
        win = 0;
        plateau.supprimerJoueur(tour); // suppression du joueur qui s'est trompe et re initialisation de win
    }

    return win;
}

void Plateau::soupconner(int tour) {
    int numCarteSuspect;
    int numCarteLieu;
    int numCarteArme;
    int continuer = 1;
    int contCarteLieu = 1;
    int contCarteArme = 1;
    int contCarteSuspect = 1;

    //le joueur donne son hypothèse
    std::cout << std::endl
              << "Veuillez rentrez le joueur suspecte avec l'arme du crime ainsi que le lieu de celui-ci svp"
              << std::endl << std::endl;

    //demande arme
    std::cout << "1) Ginny Weasley\n"
                 "2) Ron Weasley\n"
                 "3) Hermione Granger\n"
                 "4) Harry Potter\n"
                 "5) Luna Lovegood\n"
                 "6) Neville Longbottom\n" << std::endl;

    std::cout << "Le suspect suspectee: ";
    std::cin >> numCarteSuspect;
    std::cout << std::endl;

    //demande lieu
    std::cout << "1) Great Hall\n"
                 "2) Malfoy Manor\n"
                 "3) Hogwarts Library\n"
                 "4) Gryffindor Common Room\n"
                 "5) Diagon Alley\n"
                 "6) Forbidden Forest\n"
                 "7) Hagrid’s Hut\n" << std::endl;

    //verification bon lieu
    do {
        std::cout << std::endl << "Le lieu du crime suspectee: ";
        std::cin >> numCarteLieu;
        if (numCarteLieu != m_board[m_allPlayer[tour].calcCoords()].getNumSalle()) {
            std::cout
                    << "Vous netes pas dans cette salle, ressaisissez une Salle, si vous netes pas dans une salle\n faite 0 pour quitter la boucle ,cette erreur vous coutera votre tour :P"
                    << std::endl;
        }
    } while (numCarteLieu != m_board[m_allPlayer[tour].calcCoords()].getNumSalle());

    //demande arme
    std::cout << std::endl;
    std::cout << "1) Love Potion\n"
                 "2) Hypnosis\n"
                 "3) Snake Poison\n"
                 "4) Black Magic\n"
                 "5) Fire\n"
                 "6) Sleeping potion\n" << std::endl;

    std::cout << std::endl << "L'arme du crime suspectee: ";
    std::cin >> numCarteArme;
    std::cout << std::endl;

    //comparaison avec joueur suivant etc
    for (const auto &joueur: m_allPlayer) {

        if (continuer == 1) {

            //on vérifie on compare pas avec le joueur actuel
            if (&joueur != &m_allPlayer[tour]) {

                //on compare avec decks autre joueur
                for (const auto &carte: joueur.getDeck()) {

                    switch (carte.getType()) {

                        //si carte lieu
                        case 1 :

                            //on regarde si carte demandé
                            if (numCarteLieu == carte.GetNumeroCarte()) {
                                std::cout << "Le joueur ";
                                joueur.afficherNom();
                                std::cout << " possede la carte : ";
                                carte.afficherCarte();
                                std::cout << std::endl;
                                continuer = 0;
                                contCarteLieu = 0;
                            } else if (contCarteLieu == 1) {
                                std::cout << std::endl << "Le joueur " << joueur.getNom()
                                          << " n'a pas la carte lieu demandee" << std::endl;
                                contCarteLieu = 0;
                            }
                            break;

                            //si carte suspect
                        case 2 :

                            //on regarde si carte demandé
                            if (numCarteSuspect == carte.GetNumeroCarte()) {
                                std::cout << "Le joueur ";
                                joueur.afficherNom();
                                std::cout << " possede la carte : ";
                                carte.afficherCarte();
                                std::cout << std::endl;
                                continuer = 0;
                                contCarteSuspect = 0;
                            } else if (contCarteSuspect == 1) {
                                std::cout << "Le joueur " << joueur.getNom() << " n'a pas la carte suspect demandee"
                                          << std::endl;
                                contCarteSuspect = 0;
                            }
                            break;

                            //si carte arme
                        case 3 :

                            //on regarde si carte demandé
                            if (numCarteArme == carte.GetNumeroCarte()) {
                                std::cout << "Le joueur ";
                                joueur.afficherNom();
                                std::cout << " possede la carte : ";
                                carte.afficherCarte();
                                std::cout << std::endl;
                                continuer = 0;
                                contCarteArme = 0;
                            } else if (contCarteArme == 1) {
                                std::cout << "Le joueur " << joueur.getNom() << " n'a pas la carte arme demandee"
                                          << std::endl;
                                contCarteArme = 0;
                            }
                            break;
                    }
                }
            }
        }
    }

}

void Plateau::deplacer(Joueur &actuelJ, int tour) {

    //si joueur
    if (!actuelJ.getIA()) {
        int n = 0;
        Pion pionTmp;
        int coordsJ;
        bool passageSecret;

        //se deplacer interieur salle
        coordsJ = actuelJ.calcCoords();

        if (m_board[coordsJ].getNumSalle() != 0) {
            if (m_board[coordsJ].getNumSalle() == 1) {
                std::cout << "Desirez vous prendre le passage secret vers : Forbidden Forest ?" << std::endl
                          << "oui : 1"
                          << std::endl << "non : 0" << std::endl;
                std::cin >> passageSecret;
                if (passageSecret) actuelJ.attribCoords(12, 11);
            } else if (m_board[coordsJ].getNumSalle() == 6) {
                std::cout << "Desirez vous prendre le passage secret vers : Great Hall ?" << std::endl << "oui : 1"
                          << std::endl << "non : 0" << std::endl;
                std::cin >> passageSecret;
                if (passageSecret) actuelJ.attribCoords(5, 2);
            }
            m_allPlayer[tour] = actuelJ;
            afficherPlateau();
            std::cout << "Vous voila teleporte !" << std::endl;
            std::cout << "Par quelle porte desirez vous ressortir ? Saisir les coords " << std::endl;
            actuelJ.saisirCoords();
            m_allPlayer[tour] = actuelJ;
            afficherPlateau();
            std::cout << "Vous voila a la porte souhaite !" << std::endl;
        }

        //se deplacer dehors salle
        std::cout << "Rappel votre apparence de Pion est : " << actuelJ.getPion().getApparence() << std::endl;
        std::cout << "Lancement du de......" << std::endl << std::endl;
        n = actuelJ.nbAleaDes();
        std::cout << "Saisir les coordonnes du futur emplacement svp" << std::endl;

        //on saisit les coords
        pionTmp.saisirCoords();

        //vérification
        while ((abs(pionTmp.getCoords().getX() - actuelJ.getPion().getCoords().getX()) +
                abs(pionTmp.getCoords().getY() - actuelJ.getPion().getCoords().getY())) > n
               || !verifAccess(pionTmp)) {
            std::cout << "Erreur, votre deplacement est impossible" << std::endl
                      << "Veuillez saisir un deplacement approprie merci" << std::endl;

            pionTmp.saisirCoords();
        }

        //attribution :
        actuelJ.attribCoords(pionTmp.getCoords().getX(), pionTmp.getCoords().getY());
    }

    //si IA
    if (actuelJ.getIA()) {
        std::cout << "L'IA ne se deplace pas" << std::endl;
    }

}

//access
bool Plateau::verifAccess(Pion pion) {
    return m_board[pion.calcCoords()].getAccess();
}

void Plateau::afficherAccess(Joueur actuelJ) {
    if (m_board[actuelJ.calcCoords()].getAccess()) std::cout << "acces";
    else std::cout << "non acces";
}



