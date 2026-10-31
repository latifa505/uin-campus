#include "uincampus/etudiant.hpp"
#include <format>
#include <stdexcept>
#include <utility>
namespace uin {
Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)} {
    if (identite_.matricule.empty() || identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument("Etudiant : matricule, nom et prenom obligatoires");
    }
}
// Constructeur à liste, délégant
Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
    for (const auto& r : resultats) {
        enregistrerResultat(r.ue, r.note);
    }
}
std::string Etudiant::nomComplet() const {
    return std::format("{} {}", identite_.prenom, identite_.nom);
}
void Etudiant::enregistrerResultat(const UE& ue, Note note) {
    for (auto& r : resultats_) {
        if (r.ue.code() == ue.code()) {
            r.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{ue, note});
}
double Etudiant::moyenne() const {
    if (!aDesResultats()) throw std::logic_error("Etudiant : aucun resultat");
    double somme = 0.0, coeff = 0.0;
    for (const auto& r : resultats_) {
        somme += r.note.valeur() * r.ue.coefficient();
        coeff += r.ue.coefficient();
    }
    return somme / coeff;
}
int Etudiant::creditsObtenus() const {
    int total = 0;
    for (const auto& r : resultats_)
        if (r.note.estValidante()) total += r.ue.credits();
    return total;
}
int Etudiant::creditsInscrits() const {
    int total = 0;
    for (const auto& r : resultats_) total += r.ue.credits();
    return total;
}
Mention Etudiant::mention() const { return mentionPour(moyenne()); }
} // namespace uin