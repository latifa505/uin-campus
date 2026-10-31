#include "uincampus/etudiant.hpp"
#include "uincampus/regles.hpp"
#include <stdexcept>
#include <utility>
namespace uin {
Etudiant::Etudiant(std::string matricule, std::string nom, std::string prenom,
                    std::vector<UE> ues, std::vector<Note> notes)
    : matricule_(std::move(matricule)), nom_(std::move(nom)),
      prenom_(std::move(prenom)), ues_(std::move(ues)), notes_(std::move(notes)) {
  if (matricule_.empty()) {
    throw std::invalid_argument("Etudiant: matricule non vide");
  }
  if (ues_.size() != notes_.size()) {
    throw std::invalid_argument("Etudiant: autant de notes que d'UE");
  }
}
double Etudiant::moyenneGenerale() const {
  double somme = 0, totalCoef = 0;
  for (size_t i = 0; i < ues_.size(); ++i) {
    somme += notes_[i].valeur() * ues_[i].coefficient();
    totalCoef += ues_[i].coefficient();
  }
  return totalCoef == 0 ? 0 : somme / totalCoef;
}
int Etudiant::creditsValides() const {
  int total = 0;
  for (size_t i = 0; i < ues_.size(); ++i) {
    if (notes_[i].estValidante()) total += ues_[i].credits();
  }
  return total;
}
bool Etudiant::estAdmis() const {
  return moyenneGenerale() >= seuilValidation;
}
}