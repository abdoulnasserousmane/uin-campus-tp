#include <string_view>
#include "uincampus/regles.hpp"

namespace uin {

Mention mentionPour(double moyenne) {
    int rang{0};
    for (double seuil : seuilsMentions) {
        if (moyenne >= seuil) {
            ++rang;
        }
    }
    return static_cast<Mention>(rang);
}

}  // namespace uin

// À placer dans namespace uin si ce bloc est en dehors, ou adapte les valeurs de Mention :

namespace uin {
std::string_view libelle(Mention mention) {
    switch (mention) {
        case Mention::Ajourne:   return "Ajourné";
        case Mention::Passable:  return "Passable";
        case Mention::AssezBien: return "Assez bien";
        case Mention::Bien:      return "Bien";
        case Mention::TresBien:  return "Très bien";
        default:                 return "Inconnu";
    }
}
}
