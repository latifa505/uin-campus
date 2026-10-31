#include "uincampus/calculs.hpp"
#include "uincampus/regles.hpp"

namespace uin {

double moyenne(const std::vector<double>& notes, const std::vector<double>& coefficients) {
    if (notes.empty()) return 0.0;
    double sommePonderee = 0.0;
    double sommeCoef = 0.0;
    for (size_t i = 0; i < notes.size(); i++) {
        double coef = (i < coefficients.size()) ? coefficients[i] : 1.0;
        sommePonderee += notes[i] * coef;
        sommeCoef += coef;
    }
    if (sommeCoef == 0.0) return 0.0;
    return sommePonderee / sommeCoef;
}

double moyenne(const std::vector<double>& notes) {
    if (notes.empty()) return 0.0;
    double somme = 0.0;
    for (double n : notes) somme += n;
    return somme / static_cast<double>(notes.size());
}

ResultatStatistiques calculerStatistiques(const std::vector<double>& notes) {
    ResultatStatistiques r;
    if (notes.empty()) return r;
    r.moyenne = moyenne(notes);
    r.min = notes[0];
    r.max = notes[0];
    for (double n : notes) {
        if (n < r.min) r.min = n;
        if (n > r.max) r.max = n;
        if (n >= seuilValidation) r.nbAdmis++;
        else r.nbAjournes++;
    }
    return r;
}

}
