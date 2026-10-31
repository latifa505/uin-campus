#pragma once
#include <vector>

namespace uin {

struct ResultatStatistiques {
    double moyenne = 0.0;
    double min = 0.0;
    double max = 0.0;
    int nbAdmis = 0;
    int nbAjournes = 0;
};

double moyenne(const std::vector<double>& notes, const std::vector<double>& coefficients);
double moyenne(const std::vector<double>& notes);
ResultatStatistiques calculerStatistiques(const std::vector<double>& notes);

}
