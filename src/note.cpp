#include "uincampus/note.hpp"
#include <stdexcept>
namespace uin {
Note::Note(double valeur) : valeur_(valeur) {
  if (valeur < noteMin || valeur > noteMax) {
    throw std::out_of_range("Note hors borne [0,20]");
  }
}
}