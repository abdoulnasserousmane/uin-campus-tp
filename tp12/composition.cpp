#include <optional>
#include <print>
#include <string>
#include <utility>

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Personne {
public:
    explicit Personne(std::string nom) : nom_(std::move(nom)) {}
    [[nodiscard]] const std::string& nom() const { return nom_; }
private:
    std::string nom_;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne(std::move(nom)), matricule_(std::move(matricule)) {}

    void signerContrat(ContratMonitorat contrat) { monitorat_ = std::move(contrat); }
    void terminerContrat() { monitorat_.reset(); }

    [[nodiscard]] bool estMoniteur() const { return monitorat_.has_value(); }
    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const { return monitorat_; }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

int main() {
    Etudiant e{"Garba", "UIN-2026-042"};
    e.signerContrat({.indemnite = 45000, .ueEncadree = "INF201"});
    if (e.estMoniteur()) {
        std::println("{} encadre {} pour {} F",
                     e.nom(), e.monitorat()->ueEncadree, e.monitorat()->indemnite);
    }
    e.terminerContrat();
    std::println("Est moniteur apres fin : {}", e.estMoniteur());
}
