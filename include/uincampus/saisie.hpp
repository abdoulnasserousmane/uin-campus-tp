#pragma once

#include <string>
#include <string_view>

namespace uin {

    /// Lit une ligne de texte (espaces compris).
    std::string lireLigne(std::string_view invite);

    /// Lit une ligne de texte (sans invite).
    std::string lireTexte(std::string_view invite);

    /// Lit un entier valide compris entre min et max (inclus).
    int lireEntier(std::string_view invite, int min, int max);

    /// Lit une note valide : accepte la virgule décimale.
    double lireNote(std::string_view invite);

std::string lireTexteNonVide(std::string_view invite);
} // namespace uin
