
#include <iostream>
#include <cstring>
using namespace std;
class Produs {
private:
    char* denumire;
    float pret;
    int gramaj;
    char** ingrediente;
    int nrIngrediente;
    const int id;
    static int contor;
    void copiere(const Produs& p) {
        denumire = new char[strlen(p.denumire) + 1];
        strcpy(denumire, p.denumire);
        pret = p.pret;
        gramaj = p.gramaj;
        nrIngrediente = p.nrIngrediente;
        ingrediente = new char*[nrIngrediente];
        for (int i = 0; i < nrIngrediente; i++) {
            ingrediente[i] = new char[strlen(p.ingrediente[i]) + 1];
            strcpy(ingrediente[i], p.ingrediente[i]);
        }
    }
public:
    Produs() : id(++contor) {
        denumire = new char[1];
        denumire[0] = '\0';
        pret = 0;
        gramaj = 0;
        nrIngrediente = 0;
        ingrediente = nullptr;
    }
    Produs(const char* d, float p, int g, int nr) : id(++contor) {
        denumire = new char[strlen(d) + 1];
        strcpy(denumire, d);
        pret = p;
        gramaj = g;
        nrIngrediente = nr;
        ingrediente = new char*[nrIngrediente];
        for (int i = 0; i < nrIngrediente; i++) {
            char buffer[30];
            sprintf(buffer, "Ingredient%d", i + 1);
            ingrediente[i] = new char[strlen(buffer) + 1];
            strcpy(ingrediente[i], buffer);
        }
    }
    Produs(const Produs& p) : id(++contor) {
        copiere(p);
    }
    ~Produs() {
        delete[] denumire;
        for (int i = 0; i < nrIngrediente; i++)
            delete[] ingrediente[i];
        delete[] ingrediente;
    }
    Produs& operator=(const Produs& p) {
        if (this != &p) {
            delete[] denumire;
            for (int i = 0; i < nrIngrediente; i++)
                delete[] ingrediente[i];
            delete[] ingrediente;
            copiere(p);
        }
        return *this;
    }
    bool operator==(const Produs& p) const {
        return strcmp(denumire, p.denumire) == 0 &&
               pret == p.pret && gramaj == p.gramaj;
    }
    Produs operator+(const Produs& p) const {
        Produs rezultat(*this);
        rezultat.pret += p.pret;
        rezultat.gramaj += p.gramaj;
        return rezultat;
    }
    Produs& operator+=(const Produs& p) {
        *this = *this + p;
        return *this;
    }
    const char* operator[](int index) const {
        if (index >= 0 && index < nrIngrediente)
            return ingrediente[index];
        throw out_of_range("Index invalid");
    }
    void operator()(float pretNou) {
        if (pretNou < 0)
            throw invalid_argument("Pret invalid");
        pret = pretNou;
    }
    explicit operator float() const {
        return pret;
    }
    friend bool comparaGramaj(const Produs& p1, const Produs& p2);
    friend ostream& operator<<(ostream& out, const Produs& p);
    friend istream& operator>>(istream& in, Produs& p);
};
int Produs::contor = 100;
bool comparaGramaj(const Produs& p1, const Produs& p2) {
    return p1.gramaj > p2.gramaj;
}
ostream& operator<<(ostream& out, const Produs& p) {
    out << "ID: " << p.id << "\nDenumire: " << p.denumire
        << "\nPret: " << p.pret << "\nGramaj: " << p.gramaj
        << "\nIngrediente: ";
    for (int i = 0; i < p.nrIngrediente; i++)
        out << p.ingrediente[i] << " ";
    out << endl;
    return out;
}
istream& operator>>(istream& in, Produs& p) {
    char buffer[100];
    float pret;
    int gramaj, nr;
    in >> ws;
    in.getline(buffer, 100);
    in >> pret >> gramaj >> nr;
    if (!in || pret < 0 || gramaj < 0 || nr < 0)
        throw invalid_argument("Date invalide");
    delete[] p.denumire;
    for (int i = 0; i < p.nrIngrediente; i++)
        delete[] p.ingrediente[i];
    delete[] p.ingrediente;
    p.denumire = new char[strlen(buffer) + 1];
    strcpy(p.denumire, buffer);
    p.pret = pret;
    p.gramaj = gramaj;
    p.nrIngrediente = nr;
    p.ingrediente = new char*[nr];
    for (int i = 0; i < nr; i++) {
        char ingredient[100];
        in >> ws;
        in.getline(ingredient, 100);
        p.ingrediente[i] = new char[strlen(ingredient) + 1];
        strcpy(p.ingrediente[i], ingredient);
    }
    return in;
}
int main() {
    Produs p1("Ecler", 15.5, 120, 2);
    Produs p2("Amandina", 18, 150, 3);
    Produs p3(p1);
    Produs p4;
    p4 = p2;
    cout << p1 << p2 << p3;
    cout << (p1 == p2) << endl;
    cout << (p1 + p2);
    p1 += p2;
    cout << p1[0] << endl;
    p1(20.5);
    float pret = (float)p1;
    cout << pret << endl;
    cout << comparaGramaj(p1, p2) << endl;
    cin >> p4;
    cout << p4;
    return 0;
}
