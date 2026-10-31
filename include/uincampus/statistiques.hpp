#pragma once
#include "uincampus/regles.hpp"
#include <array>
#include <span>
#include <string>

namespace uin {
struct Statistiques {
    double minimum = 0.0;
    double maximum = 0.0;
    double moyenne = 0.0;
    double ecartType = 0.0;
    int admis = 0;
    int nbAdmis = 0;
    int nbAjournes = 0;
    std::array<int, nbMentions> repartition{};
};

Statistiques calculer_statistiques(std::span<const double> notes);
void afficher_statistiques(const std::string& ue, int nb, const Statistiques& s);
} // namespace uin
