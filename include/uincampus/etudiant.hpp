#pragma once
#include <string>
#include <vector>
#include "uincampus/note.hpp"
#include "uincampus/ue.hpp"
namespace uin {
/// Etudiant : identite + notes par UE (meme taille que ues).
/// Invariant : matricule non vide ; notes_.size() == ues_.size().
class Etudiant {
public:
  Etudiant(std::string matricule, std::string nom, std::string prenom,
           std::vector<UE> ues, std::vector<Note> notes);
  [[nodiscard]] const std::string& matricule() const { return matricule_; }
  [[nodiscard]] const std::string& nom() const { return nom_; }
  [[nodiscard]] const std::string& prenom() const { return prenom_; }
  [[nodiscard]] const std::vector<UE>& ues() const { return ues_; }
  [[nodiscard]] const std::vector<Note>& notes() const { return notes_; }
  [[nodiscard]] double moyenneGenerale() const;
  [[nodiscard]] int creditsValides() const;
  [[nodiscard]] bool estAdmis() const;
private:
  std::string matricule_;
  std::string nom_;
  std::string prenom_;
  std::vector<UE> ues_;
  std::vector<Note> notes_;
};
}