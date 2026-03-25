/* * DESCRIEREA PROBLEMEI
 * Programul este un simulator de creditare bancara (Tema 28)
 * Scopul este de a oferi clientului o simulare comparativa pentru același credit
 * pe perioade diferite (6, 12, 24 luni) pentru a facilita alegerea unei opțiuni.
 * * DATE DE INTRARE
 * - Date identificare: Nume, Telefon, Email (std::string)
 * - Date financiare: Suma dorita (double) si Dobanda anuala (double)
 * * OPERAȚII POSIBILE
 * - Calculul ratei lunare prin formula de amortizare
 * - Generarea automata a scadențarelor pe 3 durate diferite.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <fstream>

class Rata {
    int luna{0};
    double suma{0.0};

public:
    explicit Rata(int l = 0, double s = 0.0) : luna{l}, suma{s} {}

    // Regula celor trei
    Rata(const Rata& other) : luna{other.luna}, suma{other.suma} {}
    Rata& operator=(const Rata& other) {
        if (this != &other) {
            luna = other.luna;
            suma = other.suma;
        }
        return *this;
    }
    ~Rata() = default;

    double getSuma() const { return suma; }
    void setSuma(double s) { suma = s; }

    friend std::ostream& operator<<(std::ostream& os, const Rata& r) {
        os << "  Luna " << r.luna << ": " << r.suma << " RON\n";
        return os;
    }
};

class Credit {
    double suma;
    double dobanda;
    int durata;
    std::vector<Rata> rate;

    // Functie privata pentru calcul
    double calculeazaRata() const {
        double dL = dobanda / 100.0 / 12.0;
        return suma * dL / (1 - std::pow(1 + dL, -durata));
    }

    void genereazaRate() {
        rate.clear();
        double val = calculeazaRata();
        for (int i = 1; i <= durata; i++)
            rate.emplace_back(i, val);
    }

public:
    explicit Credit(double s = 0, double d = 0, int dur = 6)
        : suma{s}, dobanda{d}, durata{dur} {
        genereazaRate();
    }

    // Functie Membru Complexa 1: Simulare rambursare
    void aplicaRambursare(double sumaPlatita) {
        if (sumaPlatita > 0 && sumaPlatita < suma) {
            suma -= sumaPlatita;
            genereazaRate();
        }
    }

    // Functie Membru Complexa 2: Renegociere
    void aplicaReducereFidelitate(double puncte) {
        if (dobanda - puncte > 0) {
            dobanda -= puncte;
            genereazaRate();
        }
    }

    double totalDePlata() const {
        double total = 0;
        for (const auto& r : rate)
            total += r.getSuma();
        return total;
    }

    friend std::ostream& operator<<(std::ostream& os, const Credit& c) {
        os << "OPTIUNE: " << c.durata << " luni | Dobanda: "
           << c.dobanda << "% | Suma Imprumutata: " << c.suma << " RON\n";
        for (const auto& r : c.rate)
            os << r;
        os << "TOTAL DE RAMBURSAT: " << c.totalDePlata() << " RON\n\n";
        return os;
    }

    // Regula celor trei
    Credit(const Credit& other) : suma{other.suma}, dobanda{other.dobanda}, durata{other.durata}, rate{other.rate} {}
    Credit& operator=(const Credit& other) {
        if (this != &other) {
            suma = other.suma; dobanda = other.dobanda; durata = other.durata; rate = other.rate;
        }
        return *this;
    }
    ~Credit() = default;
};

class Client {
    std::string nume;
    std::string telefon;
    std::string email;
    std::vector<Credit> optiuniSimulate;

public:
    explicit Client(const std::string& n = "", const std::string& t = "", const std::string& e = "")
        : nume{n}, telefon{t}, email{e} {}

    void setNume(const std::string& n) { nume = n; }
    void setTelefon(std::string t) { telefon = t; }
    void setEmail(std::string e) { email = e; }    void adaugaSimulare(const Credit& c) {
        optiuniSimulate.push_back(c);
    }

    friend std::ostream& operator<<(std::ostream& os, const Client& c) {
        os << "========================================\n";
        os << "SIMULARE CREDIT PENTRU: " << c.nume << "\n";
        os << "Contact: " << c.telefon << " | " << c.email << "\n";
        os << "========================================\n\n";
        for (const auto& opt : c.optiuniSimulate)
            os << opt;
        return os;
    }

    // Regula celor trei
    Client(const Client& other) : nume{other.nume}, telefon{other.telefon}, email{other.email}, optiuniSimulate{other.optiuniSimulate} {}
    Client& operator=(const Client& other) {
        if (this != &other) {
            nume = other.nume; telefon = other.telefon; email = other.email; optiuniSimulate = other.optiuniSimulate;
        }
        return *this;
    }
    ~Client() = default;
};

int main() {
    std::string nume, telefon, email;
    double sumaDorita, dobandaAnuala;

    std::cout << "Numele clientului: ";
    std::getline(std::cin, nume);
    std::cout << "Telefon: ";
    std::getline(std::cin, telefon);
    std::cout << "Email: ";
    std::getline(std::cin, email);

    Client client{nume, telefon, email};

    std::cout << "\nSuma: ";
    std::cin >> sumaDorita;
    std::cout << "Dobanda anuala(%): ";
    std::cin >> dobandaAnuala;

    // Generam automat cele 3 scenarii informative
    Credit opt6{sumaDorita, dobandaAnuala, 6};
    Credit opt12{sumaDorita, dobandaAnuala, 12};
    Credit opt24{sumaDorita, dobandaAnuala, 24};

    // Demonstratie functie complexa: Se simuleaza o reducere de fidelitate pentru varianta de 12 luni
    opt12.aplicaReducereFidelitate(1.0);

    client.adaugaSimulare(opt6);
    client.adaugaSimulare(opt12);
    client.adaugaSimulare(opt24);

    // Afisare rezultate simulare
    std::cout << client;

    // Salvare raport text
    std::ofstream fout{"simulare_credit.txt"};
    if (fout) {
        fout << client;
        fout.close();
        std::cout << "\nSimularile au fost salvate in 'simulare_credit.txt'.\n";
    }

    return 0;
}