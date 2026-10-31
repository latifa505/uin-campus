#pragma once
#include "uincampus/regles.hpp"
namespace uin {
class Note {
public:
    /// @throws std::invalid_argument si la valeur est hors de [noteMin ; noteMax]
    explicit Note(double valeur);
    /// 45 sur 60 -> 15 sur 20
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);
    [[nodiscard]] double valeur() const { return valeur_; }
    [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }
    [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }
private:
    double valeur_;
};
} // namespace uin