#define _CRT_SECURE_NO_WARNINGS
#include <cstring>
#include <string>
#include <iostream>
using namespace std;

class Angajat {
protected:
	char* nume;
	int varsta;
	const int id;
	static int contor;
public:
	Angajat(const char* numeNou, int varstaNoua) : id(contor++) {
		if (numeNou != nullptr){
			this->nume = new char[strlen(numeNou) + 1];
			strcpy(this->nume, numeNou);
		}
		else {
			this->nume = new char[strlen("Angajat necunoscut") + 1];
			strcpy(this->nume, "Angajat necunoscut");
		}
		this->varsta = (varstaNoua > 0) ? varstaNoua : 0;
	}
	Angajat(const Angajat& angajat) : id(angajat.id) {
		contor++;
		if (angajat.nume != nullptr) {
			this->nume = new char[strlen(angajat.nume) + 1];
			strcpy(this->nume, angajat.nume);
		}
		else {
			this->nume = new char[strlen("Angajat necunoscut") + 1];
			strcpy(this->nume, "Angajat necunoscut");
		}
		this->varsta = (angajat.varsta > 0) ? angajat.varsta : 0;
	}
	virtual ~Angajat() {
		delete[] this->nume;
	}
	virtual float calculeazaSalariu() = 0;
	virtual void afisare() = 0;
};

int Angajat::contor = 100;

class AngajatPermanent : public Angajat {
protected:
	float salariuFix;
public:
	AngajatPermanent(float salariu, const char* nume, int varsta) : Angajat(nume, varsta) {
		this->salariuFix = (salariu > 0) ? salariu : 0;
	}
	float calculeazaSalariu() override {
		return this->salariuFix;
	}
	void afisare() override {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->salariuFix << endl;
	}
};

class AngajatPartTime : public Angajat {
protected:
	int oreLucrate;
	float tarifOra;
public:
	AngajatPartTime(int ore, float tarif, const char* nume, int varsta) : Angajat(nume, varsta) {
		this->oreLucrate = (ore > 0) ? ore : 0;
		this->tarifOra = (tarif > 0) ? tarif : 0;
	}
	float calculeazaSalariu() override {
		return this->oreLucrate * this->tarifOra;
	}
	void afisare() override {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->oreLucrate << endl;
		cout << this->tarifOra << endl;
	}
};

class AngajatTemporar : public Angajat {
protected: 
	int luniContract;
public:
	AngajatTemporar(int luni, const char* nume, int varsta) : Angajat(nume, varsta) {
		this->luniContract = (luni > 0) ? luni : 0;
	}
	void afisare() override {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->luniContract << endl;
	}
};

int main() {
	Angajat** pp = new Angajat * [2];
	pp[0] = new AngajatPermanent(12000, "Popescu", 45);
	pp[1] = new AngajatPartTime(60, 100, "Aniela", 43);
	for (int i = 0; i < 2; i++) {
		pp[i]->afisare();
		cout << pp[i]->calculeazaSalariu() << endl;
	}
	for (int i = 0; i < 2; i++)
		delete pp[i];
	delete[] pp;
}
