#pragma once
#include "uincampus/statistiques.hpp"
#include <span>

namespace uin {
double moyenne(std::span<const double> notes);
double moyenne(std::span<const double> notes, std::span<const double> coefficients);
double arrondir(double valeur);
Statistiques calculerStatistiques(std::span<const double> notes);
} // namespace uin
