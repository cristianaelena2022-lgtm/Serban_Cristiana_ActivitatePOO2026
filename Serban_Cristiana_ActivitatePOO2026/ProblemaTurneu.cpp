
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Competition {
private:
    char* nickname;
    int meciuriJucate;
    const int id;
    static int generatorID;
public:
    Competition(const char* nume, int meci) : id(generatorID++) {
        if (nume != nullptr) {
            this->nickname = new char[strlen(nume) + 1];
            strcpy(this->nickname, nume);
        }
        else {
            this->nickname = new char[strlen("Necunoscut") + 1];
            strcpy(this->nickname, "Necunoscut");
        }
        this->meciuriJucate = (meci > 0) ? meci : 0;
    }
    Competition(const Competition& c) : id(generatorID++) {
        this->nickname = new char[strlen(c.nickname) + 1];
        strcpy(this->nickname, c.nickname);
        this->meciuriJucate = c.meciuriJucate;
    }
    Competition& operator=(const Competition& c) {
        if (this != &c) {
            char* copieNickname = new char[strlen(c.nickname) + 1];
            strcpy(copieNickname, c.nickname);
            delete[] this->nickname;
            this->nickname = copieNickname;
            this->meciuriJucate = c.meciuriJucate;
        }
        return *this;
    }
    virtual ~Competition() {
        delete[] this->nickname;
    }
    virtual float calculeazaScor() const = 0;
    virtual void afisare() const {
        cout << "Nickname: " << this->nickname << endl;
        cout << "Meciuri jucate: " << this->meciuriJucate << endl;
        cout << "ID: " << this->id << endl;
    }
};

int Competition::generatorID = 1;

class Player : public Competition {
private:
    float rataVictoriilor;
    int eliminari;
public:
    Player(const char* nickname, int meciuri, float rata, int elim) : Competition(nickname, meciuri) {
        this->rataVictoriilor = (rata >= 0 && rata <= 1) ? rata : 0;
        this->eliminari = (elim > 0) ? elim : 0;
    }
    Player(const Player& p) : Competition(p) {
        this->rataVictoriilor = p.rataVictoriilor;
        this->eliminari = p.eliminari;
    }
    Player& operator=(const Player& p) {
        if (this != &p) {
            Competition::operator=(p);
            this->rataVictoriilor = (p.rataVictoriilor >= 0 && p.rataVictoriilor <= 1) ? p.rataVictoriilor : 0;
            this->eliminari = (p.eliminari > 0) ? p.eliminari : 0;
        }
        return *this;
    }
    float calculeazaScor() const override {
        return this->rataVictoriilor * 100 + this->eliminari * 5;
    }
    void afisare() const override {
        Competition::afisare();
        cout << "Rata victoriilor: " << this->rataVictoriilor << endl;
        cout << "Numar eliminari: " << this->eliminari << endl;
        cout << "Scor: " << this->calculeazaScor() << endl;
    }
};

class Team {
private:
    char* numeEchipa;
    Competition** membri;
    int nrMembri;
public:
    Team(const char* nume, Competition** pp, int numar) {
        if (nume != nullptr) {
            this->numeEchipa = new char[strlen(nume) + 1];
            strcpy(this->numeEchipa, nume);
        }
        else {
            this->numeEchipa = new char[strlen("Echipa necunoscuta") + 1];
            strcpy(this->numeEchipa, "Echipa necunoscuta");
        }
        this->nrMembri = (numar > 0 && pp != nullptr) ? numar : 0;
        this->membri = (this->nrMembri > 0) ? new Competition*[this->nrMembri] : nullptr;
        for (int i = 0; i < this->nrMembri; i++) {
            this->membri[i] = pp[i];
        }
    }
    Team(const Team& t) {
        this->numeEchipa = new char[strlen(t.numeEchipa) + 1];
        strcpy(this->numeEchipa, t.numeEchipa);
        this->nrMembri = t.nrMembri;
        this->membri = (this->nrMembri > 0) ? new Competition*[this->nrMembri] : nullptr;
        for (int i = 0; i < this->nrMembri; i++) {
            this->membri[i] = t.membri[i];
        }
    }
    Team& operator=(const Team& t) {
        if (this != &t) {
            char* copieNume = new char[strlen(t.numeEchipa) + 1];
            strcpy(copieNume, t.numeEchipa);
            Competition** copieMembri = (t.nrMembri > 0) ? new Competition*[t.nrMembri] : nullptr;
            for (int i = 0; i < t.nrMembri; i++) {
                copieMembri[i] = t.membri[i];
            }
            delete[] this->numeEchipa;
            delete[] this->membri;
            this->numeEchipa = copieNume;
            this->membri = copieMembri;
            this->nrMembri = t.nrMembri;
        }
        return *this;
    }
    ~Team() {
        delete[] this->numeEchipa;
        delete[] this->membri;
    }
    float calculeazaScorTotal() const {
        float suma = 0;
        for (int i = 0; i < this->nrMembri; i++) {
            if (this->membri[i] != nullptr) {
                suma += this->membri[i]->calculeazaScor();
            }
        }
        return suma;
    }
    void afisare() const {
        cout << "\nEchipa: " << this->numeEchipa << endl;
        cout << "Numar membri: " << this->nrMembri << endl;
        for (int i = 0; i < this->nrMembri; i++) {
            if (this->membri[i] != nullptr) {
                this->membri[i]->afisare();
                cout << "------------------" << endl;
            }
        }
        cout << "Scor total echipa: " << this->calculeazaScorTotal() << endl;
    }
};

int main() {
    Competition* membri[3];
    membri[0] = new Player("Shadow", 20, 0.8f, 15);
    membri[1] = new Player("Blaze", 15, 0.6f, 10);
    membri[2] = new Player("Viper", 25, 0.9f, 20);

    Team t1("Alpha", membri, 3);
    t1.afisare();

    cout << "\nTest constructor de copiere:" << endl;
    Team t2(t1);
    t2.afisare();

    cout << "\nTest operator de atribuire:" << endl;
    Competition* altiMembri[2];
    altiMembri[0] = new Player("Ghost", 10, 0.7f, 8);
    altiMembri[1] = new Player("Raven", 18, 0.85f, 12);
    Team t3("Beta", altiMembri, 2);
    t3.afisare();

    t3 = t1;
    t3.afisare();

    cout << "\nTest polimorfism:" << endl;
    for (int i = 0; i < 3; i++) {
        membri[i]->afisare();
        cout << "Scor individual: " << membri[i]->calculeazaScor() << endl;
    }

    delete membri[0];
    delete membri[1];
    delete membri[2];
    delete altiMembri[0];
    delete altiMembri[1];

    return 0;
}
