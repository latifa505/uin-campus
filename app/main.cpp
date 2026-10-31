#include "uincampus/saisie.hpp"
#include "uincampus/statistiques.hpp"
#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include <format>
#include <iostream>
#include <vector>

int main() {
    std::cout << "Nom de l'UE: ";
    std::string ue;
    std::getline(std::cin, ue);

    const int nb = uin::lireEntier("Nombre d'etudiants (1 a 200): ", 1, 200);

    std::vector<double> notes;
    std::vector<double> coefficients;
    for (int i{1}; i <= nb; ++i) {
        notes.push_back(uin::lireNote(std::format("Note de l'etudiant {}: ", i)));
        coefficients.push_back(static_cast<double>(uin::lireEntier(std::format("Coefficient de l'etudiant {} (1 a 5): ", i), 1, 5)));
    }

    const auto stats = uin::calculer_statistiques(notes);
    uin::afficher_statistiques(ue, nb, stats);

    double moyPonderee = uin::moyenne(notes, coefficients);
    double moySimple = uin::moyenne(notes);
    auto res = uin::calculerStatistiques(notes);

    std::cout << "\n--- Chapitre 4 : Calculs ---\n";
    std::cout << "Moyenne simple : " << moySimple << "\n";
    std::cout << "Moyenne ponderee : " << moyPonderee << "\n";
    std::cout << "Mention : " << uin::libelle(uin::mentionPour(moyPonderee)) << "\n";
    std::cout << "Min / Max (calculs) : " << res.min << " / " << res.max << "\n";
    std::cout << "Admis / Ajournes (calculs) : " << res.nbAdmis << " / " << res.nbAjournes << "\n";
}
