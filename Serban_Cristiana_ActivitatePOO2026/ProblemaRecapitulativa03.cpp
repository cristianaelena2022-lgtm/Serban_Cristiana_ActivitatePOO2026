
#include <iostream>
#include <cstring>
using namespace std;
class Carte {
private:
    char* titlu;
    string autor;
    float pret;
    int nrPagini;
public:
    Carte() {
        titlu = new char[1];
        titlu[0] = '\0';
        pret = 0;
        nrPagini = 0;
    }
    Carte(const char* t, string a, float p, int nr) {
        titlu = new char[strlen(t) + 1];
        strcpy(titlu, t);
        autor = a;
        pret = p;
        nrPagini = nr;
    }
    Carte(const Carte& c) {
        titlu = new char[strlen(c.titlu) + 1];
        strcpy(titlu, c.titlu);
        autor = c.autor;
        pret = c.pret;
        nrPagini = c.nrPagini;
    }
    ~Carte() {
        delete[] titlu;
    }
    Carte& operator=(const Carte& c) {
        if (this != &c) {
            delete[] titlu;
            titlu = new char[strlen(c.titlu) + 1];
            strcpy(titlu, c.titlu);
            autor = c.autor;
            pret = c.pret;
            nrPagini = c.nrPagini;
        }
        return *this;
    }
    float getPret() const {
        return pret;
    }
    friend ostream& operator<<(ostream& out, const Carte& c) {
        out << "Titlu: " << c.titlu
            << "\nAutor: " << c.autor
            << "\nPret: " << c.pret
            << "\nPagini: " << c.nrPagini << endl;
        return out;
    }
};
class Client {
private:
    string nume;
    string adresa;
    Carte cartePreferata;
public:
    Client() {}
    Client(string n, string a, const Carte& c)
        : nume(n), adresa(a), cartePreferata(c) {}
    Client(const Client& c)
        : nume(c.nume), adresa(c.adresa),
          cartePreferata(c.cartePreferata) {}
    Client& operator=(const Client& c) {
        if (this != &c) {
            nume = c.nume;
            adresa = c.adresa;
            cartePreferata = c.cartePreferata;
        }
        return *this;
    }
    friend ostream& operator<<(ostream& out, const Client& c) {
        out << "Client: " << c.nume
            << "\nAdresa: " << c.adresa
            << "\nCarte preferata:\n" << c.cartePreferata;
        return out;
    }
};
class Comanda {
private:
    int id;
    Client client;
    Carte** carti;
    int nrCarti;
    int capacitate;
    void copiere(const Comanda& c) {
        id = c.id;
        client = c.client;
        nrCarti = c.nrCarti;
        capacitate = c.capacitate;
        carti = new Carte*[capacitate];
        for (int i = 0; i < nrCarti; i++)
            carti[i] = new Carte(*c.carti[i]);
        for (int i = nrCarti; i < capacitate; i++)
            carti[i] = nullptr;
    }
public:
    Comanda() : id(0), nrCarti(0), capacitate(2) {
        carti = new Carte*[capacitate]{};
    }
    Comanda(int i, const Client& c, int cap)
        : id(i), client(c), nrCarti(0), capacitate(cap) {
        if (capacitate < 1)
            capacitate = 1;
        carti = new Carte*[capacitate]{};
    }
    Comanda(const Comanda& c) {
        copiere(c);
    }
    ~Comanda() {
        for (int i = 0; i < nrCarti; i++)
            delete carti[i];
        delete[] carti;
    }
    Comanda& operator=(const Comanda& c) {
        if (this != &c) {
            for (int i = 0; i < nrCarti; i++)
                delete carti[i];
            delete[] carti;
            copiere(c);
        }
        return *this;
    }
    Comanda& operator+=(const Carte& c) {
        if (nrCarti == capacitate) {
            int capacitateNoua = capacitate * 2;
            Carte** copie = new Carte*[capacitateNoua]{};
            for (int i = 0; i < nrCarti; i++)
                copie[i] = carti[i];
            delete[] carti;
            carti = copie;
            capacitate = capacitateNoua;
        }
        carti[nrCarti++] = new Carte(c);
        return *this;
    }
    Carte& operator[](int index) {
        if (index < 0 || index >= nrCarti)
            throw out_of_range("Index invalid");
        return *carti[index];
    }
    void operator()(float procent) {
        if (procent < 0 || procent > 100)
            throw invalid_argument("Reducere invalida");
        for (int i = 0; i < nrCarti; i++) {
            float pretNou = carti[i]->getPret() * (100 - procent) / 100;
            cout << "Pret redus cartea " << i << ": " << pretNou << endl;
        }
    }
    friend float valoareComanda(const Comanda& c);
    friend ostream& operator<<(ostream& out, const Comanda& c);
};
float valoareComanda(const Comanda& c) {
    float suma = 0;
    for (int i = 0; i < c.nrCarti; i++)
        suma += c.carti[i]->getPret();
    return suma;
}
ostream& operator<<(ostream& out, const Comanda& c) {
    out << "Comanda: " << c.id << endl;
    out << c.client;
    for (int i = 0; i < c.nrCarti; i++)
        out << *c.carti[i];
    out << "Valoare: " << valoareComanda(c) << endl;
    return out;
}
int main() {
    Carte c1("Ion", "Liviu Rebreanu", 35, 300);
    Carte c2("Morometii", "Marin Preda", 40, 450);
    Carte c3("Baltagul", "Mihail Sadoveanu", 30, 200);
    Client cl("Ana", "Pitesti", c1);
    Comanda com1(1, cl, 2);
    com1 += c1;
    com1 += c2;
    com1 += c3;
    cout << com1;
    cout << com1[0];
    com1(10);
    cout << valoareComanda(com1) << endl;
    Comanda com2(com1);
    Comanda com3;
    com3 = com2;
    cout << com2;
    cout << com3;
    return 0;
}
