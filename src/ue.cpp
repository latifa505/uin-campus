#include "uincampus/ue.hpp"
#include <format>
#include <stdexcept>
#include <utility>
namespace uin {
UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_{std::move(code)}, intitule_{std::move(intitule)},
      credits_{credits}, coefficient_{coefficient} {
    if (code_.empty() || intitule_.empty() || credits_ <= 0 || !(coefficient_ > 0.0)) {
        throw std::invalid_argument(std::format(
            "UE invalide : code/intitule vides ou credits/coefficient invalides"));
    }
}
// Constructeur délégant : coefficient = credits
UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits, static_cast<double>(credits)) {}
} // namespace uin