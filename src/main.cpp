#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    string nomUE;
    int nbEtudiants;

    cout << "Nom de l'UE : ";
    getline(cin, nomUE);

    cout << "Nombre d'étudiants (1 à 200) : ";
    cin >> nbEtudiants;

    vector<double> notes;
    for (int i = 0; i < nbEtudiants; ++i) {
        double note;
        do {
            cout << "Note de l'étudiant " << (i + 1) << " [0-20] : ";
            cin >> note;
        } while (note < 0 || note > 20);
        notes.push_back(note);
    }

    // Calculs statistiques
    double min_note = notes[0];
    double max_note = notes[0];
    double somme = 0;
    int admis = 0;

    int ajourne = 0, passable = 0, assez_bien = 0, bien = 0, tres_bien = 0;

    for (double note : notes) {
        if (note < min_note) min_note = note;
        if (note > max_note) max_note = note;
        somme += note;

        if (note >= 10) admis++;

        // Répartition par mention
        if (note < 10) ajourne++;
        else if (note < 12) passable++;
        else if (note < 14) assez_bien++;
        else if (note < 16) bien++;
        else tres_bien++;
    }

    double moyenne = somme / notes.size();

    double somme_variance = 0;
    for (double note : notes) {
        somme_variance += pow(note - moyenne, 2);
    }
    double ecart_type = sqrt(somme_variance / notes.size());

    // Affichage des résultats
    cout << fixed << setprecision(2);
    cout << "\nStatistiques - " << nomUE << " (" << nbEtudiants << " étudiants)\n";
    cout << "----------------------------------------\n";
    cout << "Note minimale   : " << min_note << endl;
    cout << "Note maximale   : " << max_note << endl;
    cout << "Moyenne         : " << moyenne << endl;
    cout << "Écart-type      : " << ecart_type << endl;
    cout << "Admis           : " << admis << " (" << setprecision(1) << (static_cast<double>(admis) / nbEtudiants) * 100 << " %)\n";

    cout << "\nRépartition par mention\n";
    auto afficherEtoiles = [](int count) {
        string s = "";
        for (int i = 0; i < count; ++i) s += "*";
        return s;
    };

    cout << "Ajourné     " << afficherEtoiles(ajourne) << " (" << ajourne << ")\n";
    cout << "Passable    " << afficherEtoiles(passable) << " (" << passable << ")\n";
    cout << "Assez bien  " << afficherEtoiles(assez_bien) << " (" << assez_bien << ")\n";
    cout << "Bien        " << afficherEtoiles(bien) << " (" << bien << ")\n";
    cout << "Très bien   " << afficherEtoiles(tres_bien) << " (" << tres_bien << ")\n";

    return 0;
}
