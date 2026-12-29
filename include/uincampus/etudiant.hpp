#pragma once

#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <string>
#include <vector>

namespace uin {

/// Note obtenue par un etudiant dans une UE.
struct ResultatUE {
    UE ue;
    Note note;
};

/// Etudiant inscrit a l'UIN.
/// Invariants : matricule, nom et prenom non vides ; au plus un resultat par code d'UE.
class Etudiant {
public:
    /// @throws std::invalid_argument si le matricule, le nom ou le prenom est vide
    Etudiant(std::string matricule, std::string nom, std::string prenom);

    [[nodiscard]] const std::string& matricule() const { return matricule_; }
    [[nodiscard]] const std::string& nom() const { return nom_; }
    [[nodiscard]] const std::string& prenom() const { return prenom_; }
    [[nodiscard]] std::string nomComplet() const;

    /// Enregistre la note obtenue dans une UE.
    /// Si l'UE figure deja dans les resultats, sa note est remplacee.
    void enregistrerResultat(const UE& ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }

    /// Moyenne ponderee par les coefficients des UE.
    /// @pre aDesResultats()
    [[nodiscard]] double moyenne() const;

    /// Somme des credits des UE validees.
    [[nodiscard]] int creditsObtenus() const;

    /// Somme des credits de toutes les UE presentes dans les resultats.
    [[nodiscard]] int creditsInscrits() const;

    /// @pre aDesResultats()
    [[nodiscard]] Mention mention() const;

private:
    std::string matricule_;
    std::string nom_;
    std::string prenom_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
