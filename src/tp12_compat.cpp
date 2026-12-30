#include <cmath>
#include <print>
#include "uincampus/etudiant.hpp"

namespace uin {

double arrondir(double valeur) {
    return std::round(valeur * 100.0) / 100.0;
}

void afficherReleve(const Etudiant& etudiant) {
    std::println("Releve - {} ({})", etudiant.nomComplet(), arrondir(etudiant.moyenne()));
}

} // namespace uin
