#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace uin {
double moyenne(std::span<const double> notes) {
    if (notes.empty()) {
        return 0.0;
    }
    return std::accumulate(notes.begin(), notes.end(), 0.0) / static_cast<double>(notes.size());
}

double moyenne(std::span<const double> notes, std::span<const double> coefficients) {
    if (notes.empty() || notes.size() != coefficients.size()) {
        return 0.0;
    }
    const double sommePonderee = std::inner_product(notes.begin(), notes.end(), coefficients.begin(), 0.0);
    const double sommeCoeffs = std::accumulate(coefficients.begin(), coefficients.end(), 0.0);
    if (sommeCoeffs == 0.0) {
        return 0.0;
    }
    return sommePonderee / sommeCoeffs;
}

double arrondir(double valeur) {
    return std::round(valeur * 100.0) / 100.0;
}

Statistiques calculerStatistiques(std::span<const double> notes) {
    return calculer_statistiques(notes);
}
} // namespace uin
