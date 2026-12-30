#include "uincampus/version.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <string>
#include <utility>
#include <vector>

namespace uin {
} // namespace uin

namespace {

[[nodiscard]] uin::Matricule saisirMatricule(uin::Matricule::Generateur& generateur) {
    while (true) {
        const std::string saisie =
            uin::lireTexte("  Matricule (Entrée = attribution automatique) : ");
        if (saisie.empty()) {
            uin::Matricule attribue = generateur.suivant();
            std::println("  -> matricule attribué : {}", attribue.texte());
            return attribue;
        }
        if (uin::Matricule::estValide(saisie)) {
            return uin::Matricule(saisie);
        }
        std::println("  Format attendu : {}-AAAA-NNN (ex. {}-2026-001).",
                     uin::Matricule::prefixe, uin::Matricule::prefixe);
    }
}

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::println("\nUE {} :", numero);
    std::string code = uin::lireTexteNonVide("  Code : ");
    std::string intitule = uin::lireTexteNonVide("  Intitulé : ");
    const int credits = uin::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    const int coefficient =
        uin::lireEntier("  Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

    if (coefficient == 0) {
        return uin::UE(std::move(code), std::move(intitule), credits);
    }
    return uin::UE(std::move(code), std::move(intitule), credits,
                   static_cast<double>(coefficient));
}

void afficherClassement(const uin::Promotion& promotion) {
    std::println("\n{:=<64}", "");
    std::println("Classement — {} ({} étudiant(s))", promotion.nom(), promotion.effectif());
    std::println("{:=<64}", "");
    for (const auto& [rang, etudiant] : promotion.classement()) {
        std::println("{:>3}. {:<32} {:>6.2f}  {}", rang, etudiant->nomComplet(),
                     uin::arrondir(etudiant->moyenne()), uin::libelle(etudiant->mention()));
    }
}

} // namespace

namespace uin { class Etudiant; void afficherReleve(const Etudiant& etudiant); }

namespace uin { double arrondir(double valeur); }

int main() {
    try {
        std::println("UIN-Campus {} — Saisie d'une promotion\n", uin::version());

        uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        const int annee = uin::lireEntier("\nAnnée d'inscription (2000 à 2100) : ", 2000, 2100);
        uin::Matricule::Generateur generateur{annee};

        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::println("\nÉtudiant {} :", i);
            uin::Etudiant etudiant{uin::Identite{
                .matricule = saisirMatricule(generateur),
                .nom = uin::lireTexteNonVide("  Nom : "),
                .prenom = uin::lireTexteNonVide("  Prénom : "),
            }};

            for (const uin::UE& ue : ues) {
                const double note = uin::lireNote(std::format("  Note en {} : ", ue.code()));
                etudiant.enregistrerResultat(ue, uin::Note(note));
            }

            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::exception& e) {
                std::println(stderr, "  {} — étudiant ignoré", e.what());
            }
        }

        for (const uin::Etudiant& e : promotion.etudiants()) {
            uin::afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
