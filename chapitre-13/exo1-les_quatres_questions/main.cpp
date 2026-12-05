#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string kw_couts;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    if (!(std::cin >> kw_couts >> c1 >> c2 >> c3 >> c4)) {
        return 0;
    }

    int n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    long long chez_vous_count = 0;
    long long en_dessous_count = 0;
    long long total_minutes = 0;
    std::vector<std::string> over_one_hour;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        std::string kw_arrive, arrive;
        std::string kw_lu, lu;
        std::string kw_ailleurs, ailleurs;
        std::string kw_temoin, temoin;

        if (!(std::cin >> nom >> kw_arrive >> arrive >> kw_lu >> lu >>
              kw_ailleurs >> ailleurs >> kw_temoin >> temoin)) {
            break;
        }

        std::string etage;
        int q = 0;
        long long m = 0;
        q = 1;
        m += c1;
        if (arrive == "NON") {
            etage = "CHEZ_VOUS";
        } else {
            q = 2;
            m += c2;
            if (lu == "NON") {
                etage = "EN_DESSOUS";
            } else {
                q = 3;
                m += c3;
                if (ailleurs == "ECHOUE") {
                    etage = "EN_DESSOUS";
                } else {
                    q = 4;
                    m += c4;
                    if (temoin == "REPRODUIT") {
                        etage = "EN_DESSOUS";
                    } else {
                        etage = "CHEZ_VOUS";
                    }
                }
            }
        }

        std::cout << nom << " " << etage << " " << q << " " << m << "\n";

        if (etage == "CHEZ_VOUS") {
            ++chez_vous_count;
        } else {
            ++en_dessous_count;
        }

        total_minutes += m;
        if (m > 60) {
            over_one_hour.push_back(nom);
        }
    }

    std::cout << "CHEZ_VOUS " << chez_vous_count << "\n";
    std::cout << "EN_DESSOUS " << en_dessous_count << "\n";
    std::cout << "MINUTES " << total_minutes << "\n";
    std::cout << "PLUS_D_UNE_HEURE";
    if (over_one_hour.empty()) {
        std::cout << " AUCUN\n";
    } else {
        for (const std::string& name : over_one_hour) {
            std::cout << " " << name;
        }
        std::cout << "\n";
    }

    return 0;
}
