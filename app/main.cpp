#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
#include <string>
#include <string_view>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

void afficherAide() {
    std::println("Usage : uin-campus [--version | --help]");
}

Suite traiterOptions(std::span<const char* const> args) {
    for (std::size_t i = 1; i < args.size(); ++i) {
        const std::string_view arg{args[i]};
        if (arg == "--version") {
            std::println("uin-campus {}", uin::version());
            return Suite::Terminer;
        }
        if (arg == "--help" || arg == "-h") {
            afficherAide();
            return Suite::Terminer;
        }
        std::println(stderr, "Option inconnue : {}", arg);
        return Suite::Erreur;
    }
    return Suite::Continuer;
}

void afficherReleve(const uin::Etudiant& etudiant) {
    std::println("\n{:=<72}", "");
    std::println("Releve de notes - {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:-<72}", "");
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}",
                 "Code", "Intitule", "Coef", "Credits", "Note", "Statut");
    std::println("{:-<72}", "");

    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5.1f} {:>8} {:>6.2f} {}",
                     ue.code(), ue.intitule(), ue.coefficient(), ue.credits(),
                     note.valeur(), note.estValidante() ? "Validee" : "Non validee");
    }

    std::println("{:-<72}", "");
    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f} | Credits : {} / {} | Mention : {}",
                     uin::arrondir(etudiant.moyenne()),
                     etudiant.creditsObtenus(),
                     etudiant.creditsInscrits(),
                     uin::libelle(etudiant.mention()));
    }
}

[[nodiscard]] uin::UE saisirUE(int numero) {
    std::println("\nUE {}", numero);
    const std::string code = uin::lireTexteNonVide("Code : ");
    const std::string intitule = uin::lireTexteNonVide("Intitule : ");
    const int credits = uin::lireEntier("Credits (1 a 30) : ", 1, 30);
    const double coef = static_cast<double>(uin::lireEntier("Coefficient (1 a 10) : ", 1, 10));
    return uin::UE{code, intitule, credits, coef};
}

} // namespace

int main(int argc, char* argv[]) {
    switch (traiterOptions(std::span<const char* const>{argv, static_cast<std::size_t>(argc)})) {
        case Suite::Terminer: return EXIT_SUCCESS;
        case Suite::Erreur:   return EXIT_FAILURE;
        case Suite::Continuer: break;
    }

    try {
        std::println("UIN-Campus {} - Releve d'un etudiant", uin::version());

        const std::string matricule = uin::lireTexteNonVide("Matricule : ");
        const std::string nom = uin::lireTexteNonVide("Nom : ");
        const std::string prenom = uin::lireTexteNonVide("Prenom : ");
        uin::Etudiant etudiant{uin::Identite{
            .matricule = matricule,
            .nom = nom,
            .prenom = prenom,
        }};

        const int nbUE = uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);
        for (int i = 1; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);
            const double val = uin::lireNote("Note : ");
            etudiant.enregistrerResultat(ue, uin::Note{val});
        }

        afficherReleve(etudiant);
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
