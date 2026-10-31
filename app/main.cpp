#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/statistiques.hpp"
#include "uincampus/version.hpp"
#include <cstdlib>
#include <format>
#include <iostream>
#include <print>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {
enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::println("Usage : uin-campus [--version] [--aide]");
    std::println(" --version affiche la version");
    std::println(" --aide affiche cette aide");
}

[[nodiscard]] Suite traiterOptions(std::span<char*> arguments) {
    if (arguments.size() <= 1) {
        return Suite::Continuer;
    }
    for (const std::string_view option : arguments.subspan(1)) {
        if (option == "--version") {
            std::println("uin-campus {}", uin::version());
            return Suite::Terminer;
        }
        if (option == "--aide") {
            afficherAide();
            return Suite::Terminer;
        }
        std::println(stderr, "Option inconnue : {}", option);
        afficherAide();
        return Suite::Erreur;
    }
    return Suite::Continuer;
}
} // namespace

int main(int argc, char* argv[]) {
    switch (traiterOptions(std::span{argv, static_cast<std::size_t>(argc)})) {
        case Suite::Terminer: return EXIT_SUCCESS;
        case Suite::Erreur: return EXIT_FAILURE;
        case Suite::Continuer: break;
    }

    std::cout << "Nom de l'UE: ";
    std::string ue;
    std::getline(std::cin, ue);

    const int nb = uin::lireEntier("Nombre d'etudiants (1 a 200): ", 1, 200);

    std::vector<double> notes;
    std::vector<double> coefficients;
    notes.reserve(static_cast<std::size_t>(nb));
    coefficients.reserve(static_cast<std::size_t>(nb));

    for (int i{1}; i <= nb; ++i) {
        notes.push_back(uin::lireNote(std::format("Note de l'etudiant {}: ", i)));
        coefficients.push_back(static_cast<double>(uin::lireEntier(std::format("Coefficient de l'etudiant {} (1 a 5): ", i), 1, 5)));
    }

    const auto stats = uin::calculer_statistiques(notes);
    uin::afficher_statistiques(ue, nb, stats);

    double moyPonderee = uin::moyenne(notes, coefficients);
    double moySimple = uin::moyenne(notes);

    std::cout << "\n--- Chapitre 5 : Vues / span ---\n";
    std::cout << "Moyenne simple : " << moySimple << "\n";
    std::cout << "Moyenne ponderee : " << uin::arrondir(moyPonderee) << "\n";
    std::cout << "Mention : " << uin::libelle(uin::mentionPour(moyPonderee)) << "\n";
    std::cout << "Min / Max (calculs) : " << stats.minimum << " / " << stats.maximum << "\n";
    std::cout << "Ecart-type : " << uin::arrondir(stats.ecartType) << "\n";
    std::cout << "Admis / Ajournes (calculs) : " << stats.nbAdmis << " / " << stats.nbAjournes << "\n";
    return EXIT_SUCCESS;
}
