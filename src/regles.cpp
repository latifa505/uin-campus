#include "uincampus/regles.hpp"

namespace uin {
Mention mentionPour(double valeur) {
  if (valeur < seuilValidation) return Mention::Insuffisant;
  if (valeur < 12.0) return Mention::Passable;
  if (valeur < seuilMentionBien) return Mention::AssezBien;
  if (valeur < seuilMentionTresBien) return Mention::Bien;
  if (valeur < 18.0) return Mention::TresBien;
  return Mention::Excellent;
}

std::string libelle(Mention m) {
  switch (m) {
    case Mention::Insuffisant: return "Insuffisant";
    case Mention::Passable: return "Passable";
    case Mention::AssezBien: return "AssezBien";
    case Mention::Bien: return "Bien";
    case Mention::TresBien: return "TresBien";
    case Mention::Excellent: return "Excellent";
  }
  return "Inconnu";
}
} // namespace uin