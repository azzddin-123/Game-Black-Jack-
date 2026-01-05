#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <ctime>

using namespace std;

// Classe Carte
class Carte {
public:
    int valeur;

    Carte(int v) : valeur(v) {}

    int getValeurNumerique() const {
        return valeur;
    }

    void afficher() const {
        cout << valeur;
    }
};

// Classe Deck
class Deck {
private:
    vector<Carte> cartes;

public:
    Deck() {
        vector<int> valeurs = {3, 5, 6, 7};

        for (int i = 0; i < 4; ++i) {
            for (const auto &valeur : valeurs) {
                cartes.emplace_back(valeur);
            }
        }

        melanger();
    }

    void melanger() {
        random_device rd;
        mt19937 g(rd());
        shuffle(cartes.begin(), cartes.end(), g);
    }

    Carte tirerCarte() {
        Carte carte = cartes.back();
        cartes.pop_back();
        return carte;
    }
};

// Classe Joueur
class Joueur {
private:
    vector<Carte> main;

public:
    void ajouterCarte(const Carte &carte) {
        main.push_back(carte);
    }

    int calculerScore() const {
        int score = 0;
        for (const auto &carte : main) {
            score += carte.getValeurNumerique();
        }
        return score;
    }

    void afficherMain() const {
        for (const auto &carte : main) {
            carte.afficher();
            cout << " ";
        }
        cout << "\n";
    }

    bool aDepasse21() const {
        return calculerScore() > 21;
    }
};

// Classe Jeu
class Jeu {
private:
    Deck deck;
    vector<Joueur> joueurs;
    int nombreAdversaires;

public:
    Jeu(int nbAdversaires) : nombreAdversaires(nbAdversaires) {
        joueurs.resize(nbAdversaires + 1); // Inclure le joueur principal
    }

    void jouer() {
        bool rejouer = true;

        while (rejouer) {
            // Reset pour un nouveau jeu
            deck = Deck();
            for (auto &joueur : joueurs) {
                joueur = Joueur();
            }

            // Chaque joueur tire 2 cartes au départ
            for (auto &joueur : joueurs) {
                for (int i = 0; i < 2; ++i) {
                    joueur.ajouterCarte(deck.tirerCarte());
                }
            }

            // Afficher les mains initiales
            cout << "Votre main : ";
            joueurs[0].afficherMain();
            cout << "Score : " << joueurs[0].calculerScore() << "\n";

            for (int i = 1; i <= nombreAdversaires; ++i) {
                cout << "Main de l'adversaire " << i << " : ";
                joueurs[i].afficherMain();
                cout << "Score : " << joueurs[i].calculerScore() << "\n";
            }

            // Tour du joueur principal
            string action;
            while (true) {
                cout << "Voulez-vous \"Hit\" ou \"Stand\" ? (h/s) : ";
                cin >> action;

                if (action == "h") {
                    joueurs[0].ajouterCarte(deck.tirerCarte());
                    cout << "Votre main : ";
                    joueurs[0].afficherMain();
                    cout << "Score : " << joueurs[0].calculerScore() << "\n";

                    if (joueurs[0].aDepasse21()) {
                        cout << "Vous avez dépassé 21. Vous perdez !\n";
                        break;
                    }
                } else if (action == "s") {
                    break;
                }
            }

            // Tour des adversaires (automatique)
            for (int i = 1; i <= nombreAdversaires; ++i) {
                while (joueurs[i].calculerScore() < 15) {
                    joueurs[i].ajouterCarte(deck.tirerCarte());
                }
                cout << "L'adversaire " << i << " a terminé avec un score de " << joueurs[i].calculerScore() << "\n";
            }

            // Comparaison des scores
            int scoreJoueur = joueurs[0].calculerScore();
            if (!joueurs[0].aDepasse21()) {
                cout << "Votre score final : " << scoreJoueur << "\n";
                for (int i = 1; i <= nombreAdversaires; ++i) {
                    int scoreAdversaire = joueurs[i].calculerScore();
                    if (scoreAdversaire > 21 || scoreJoueur > scoreAdversaire) {
                        cout << "Vous battez l'adversaire " << i << " !\n";
                    } else if (scoreJoueur < scoreAdversaire) {
                        cout << "L'adversaire " << i << " vous bat.\n";
                    } else {
                        cout << "Égalité avec l'adversaire " << i << " !\n";
                    }
                }
            } else {
                cout << "Vous avez perdu car vous avez dépassé 21.\n";
            }

            // Demander si le joueur veut rejouer
            cout << "Voulez-vous rejouer ? (yes/no) : ";
            string reponse;
            cin >> reponse;
            if (reponse != "yes") {
                rejouer = false;
            }
        }

        cout << "Merci d'avoir joué !\n";
    }
};

int main() {
    int nombreAdversaires;
    cout << "Entrez le nombre d'adversaires : ";
    cin >> nombreAdversaires;

    Jeu jeu(nombreAdversaires);
    jeu.jouer();
    return 0;
}
