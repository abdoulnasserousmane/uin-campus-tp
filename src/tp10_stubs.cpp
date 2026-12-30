#include "uincampus/etudiant.hpp"
#include <cmath>
#include <print>
#include <string>

namespace uin {
double arrondir(double valeur) { return std::round(valeur * 100.0) / 100.0; }
std::string version() { return "tp10"; }
void afficherReleve(const Etudiant& etudiant) {
    std::println("Relevé — {} ({})", etudiant.nomComplet(), arrondir(etudiant.moyenne()));
}
} // namespace uin
