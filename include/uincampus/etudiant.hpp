#pragma once
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <string>
#include <vector>
namespace uin {
/// Agrégat : à initialiser avec des initialiseurs désignés
struct Identite {
    std::string matricule;
    std::string nom;
    std::string prenom;
};
struct ResultatUE {
    UE ue;
    Note note;
};
class Etudiant {
public:
    /// @throws std::invalid_argument si matricule, nom ou prenom vide
    explicit Etudiant(Identite identite);
    /// Etudiant + ses premiers résultats
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);
    [[nodiscard]] const std::string& matricule() const { return identite_.matricule; }
    [[nodiscard]] const std::string& nom() const { return identite_.nom; }
    [[nodiscard]] const std::string& prenom() const { return identite_.prenom; }
    [[nodiscard]] std::string nomComplet() const;
    void enregistrerResultat(const UE& ue, Note note);
    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] Mention mention() const;
private:
    Identite identite_;
    std::vector<ResultatUE> resultats_;
};
} // namespace uin