#pragma once
#include <cstddef>
#include <string>

namespace uin {
inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;
inline constexpr double seuilValidation = 10.0;
inline constexpr double seuilMentionBien = 14.0;
inline constexpr double seuilMentionTresBien = 16.0;

enum class Mention {
  Insuffisant,
  Passable,
  AssezBien,
  Bien,
  TresBien,
  Excellent
};

inline constexpr std::size_t nbMentions = 6;

[[nodiscard]] Mention mentionPour(double valeur);
[[nodiscard]] std::string libelle(Mention m);
} // namespace uin