#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
using namespace std;

class NavaSpatiala {
private:
	char* codIdentificare;
	float combustibil;
	int anFabricatie;
	const int serie;
	static int generatorSerie;
	friend class Misiune;
public:
	NavaSpatiala(const char* cod, float x, int an) : serie(generatorSerie++) {
		if (cod != nullptr) {
			this->codIdentificare = new char[strlen(cod) + 1];
			strcpy(this->codIdentificare, cod);
		}
		else {
			this->codIdentificare = new char[strlen("Necunoscut") + 1];
			strcpy(this->codIdentificare, "Necunoscut");
		}
		this->combustibil = (x > 0) ? x : 0;
		this->anFabricatie = (an > 0) ? an : 0;
	}
	NavaSpatiala(const NavaSpatiala& ns) : serie(generatorSerie++) {
		this->codIdentificare = new char[strlen(ns.codIdentificare) + 1];
		strcpy(this->codIdentificare, ns.codIdentificare);
		this->combustibil = ns.combustibil;
		this->anFabricatie = ns.anFabricatie;
	}
	NavaSpatiala& operator=(const NavaSpatiala& ns) {
		if (this != &ns) {
			char* copieCod = new char[strlen(ns.codIdentificare) + 1];
			strcpy(copieCod, ns.codIdentificare);
			delete[] this->codIdentificare;
			this->codIdentificare = copieCod;
			this->combustibil = (ns.combustibil > 0) ? ns.combustibil : 0;
			this->anFabricatie = (ns.anFabricatie > 0) ? ns.anFabricatie : 0;
		}
		return *this;
	}
	virtual ~NavaSpatiala() {
		delete[] this->codIdentificare;
	}
	const char* getCodIdentificare() const {
		return this->codIdentificare;
	}
	float getCombustibil() const {
		return this->combustibil;
	}
	int getAnFabricatie() const {
		return this->anFabricatie;
	}
	static int getGeneratorSerie() {
		return generatorSerie;
	}
	const int getSerie() const {
		return this->serie;
	}
	void setCodIdentificare(const char* cod1) {
		if (cod1 != nullptr) {
			char* copieCod = new char[strlen(cod1) + 1];
			strcpy(copieCod, cod1);
			delete[] this->codIdentificare;
			this->codIdentificare = copieCod;
		}
		else {
			char* copieCod = new char[strlen("Necunoscut") + 1];
			strcpy(copieCod, "Necunoscut");
			delete[] this->codIdentificare;
			this->codIdentificare = copieCod;
		}
	}
	void setCombustibil(float valoare) {
		this->combustibil = (valoare > 0) ? valoare : 0;
	}
	void setAnFabricatie(int valoare) {
		this->anFabricatie = (valoare > 0) ? valoare : 0;
	}
	virtual float calculeazaAutonomie() const {
		return this->combustibil;
	}
	virtual void afisare() const {
		cout << "Codul navei: " << this->codIdentificare << endl;
		cout << "Seria navei este: " << this->serie << endl;
		cout << "Anul fabricatiei navei: " << this->anFabricatie << endl;
		cout << "Combustibilul este in valoare de: " << this->combustibil << endl;
	}
};

class NavaTransport : public NavaSpatiala {
private:
	float capacitateIncarcare;
	int numarContainere;
public:
	NavaTransport(const char* i, float c, int an, float capacitate, int numar) : NavaSpatiala(i, c, an) {
		this->capacitateIncarcare = (capacitate > 0) ? capacitate : 0;
		this->numarContainere = (numar > 0) ? numar : 0;
	}
	NavaTransport(const NavaTransport& nt) : NavaSpatiala(nt) {
		this->capacitateIncarcare = nt.capacitateIncarcare;
		this->numarContainere = nt.numarContainere;
	}
	NavaTransport& operator=(const NavaTransport& nt) {
		if (this != &nt) {
			NavaSpatiala::operator=(nt);
			this->capacitateIncarcare = (nt.capacitateIncarcare > 0) ? nt.capacitateIncarcare : 0;
			this->numarContainere = (nt.numarContainere > 0) ? nt.numarContainere : 0;
		}
		return *this;
	}
	~NavaTransport() {

	}
	float calculeazaAutonomie() const override {
		if ((getCombustibil() * 2 - this->capacitateIncarcare * 0.5) > 0)
			return getCombustibil() * 2 - this->capacitateIncarcare * 0.5;
		else
			return 0;
	}
	void afisare() const override {
		NavaSpatiala::afisare();
		cout << "Capacitatea navei este: " << this->capacitateIncarcare << endl;
		cout << "Numarul de containere este: " << this->numarContainere << endl;
	}
};

class NavaCercetare : public NavaSpatiala {
private:
	float nivelRadiatiiSuportat;
	bool areLaborator;
public:
	NavaCercetare(const char* n, float c, int an, float nivel, bool ok) : NavaSpatiala(n, c, an) {
		this->nivelRadiatiiSuportat = (nivel > 0) ? nivel : 0;
		this->areLaborator = ok;
	}
	NavaCercetare(const NavaCercetare& nc) : NavaSpatiala(nc) {
		this->nivelRadiatiiSuportat = nc.nivelRadiatiiSuportat;
		this->areLaborator = nc.areLaborator;
	}
	NavaCercetare& operator=(const NavaCercetare& nc) {
		if (this != &nc) {
			NavaSpatiala::operator=(nc);
			this->nivelRadiatiiSuportat = (nc.nivelRadiatiiSuportat > 0) ? nc.nivelRadiatiiSuportat : 0;
			this->areLaborator = nc.areLaborator;
		}
		return *this;
	}
	~NavaCercetare() {

	}
	float calculeazaAutonomie() const override{
		if ((getCombustibil() * 3 + this->nivelRadiatiiSuportat * 10) >= -20 && this->areLaborator == 1)
			return getCombustibil() * 3 + this->nivelRadiatiiSuportat * 10 + 20;
		else if ((getCombustibil() * 3 + this->nivelRadiatiiSuportat * 10) > 0 && this->areLaborator == 0)
			return getCombustibil() * 3 + this->nivelRadiatiiSuportat * 10;
		else
			return 0;
	}
	void afisare() const override {
		NavaSpatiala::afisare();
		cout << "Nivelul radiatilor este de: " << this->nivelRadiatiiSuportat << endl;
		cout << "Are Laborator? (0/1): " << this->areLaborator << endl;
	}
};

class Echipaj {
private:
	char* numeComandant;
	int numarMembri;
	float experientaMedie;
	friend class Misiune;
public:
	Echipaj(const char* nume, int numar, float experienta) {
		if (nume != nullptr) {
			this->numeComandant = new char[strlen(nume) + 1];
			strcpy(this->numeComandant, nume);
		}
		else {
			this->numeComandant = new char[strlen("Necunoscut") + 1];
			strcpy(this->numeComandant, "Necunoscut");
		}
		this->numarMembri = (numar > 0) ? numar : 0;
		this->experientaMedie = (experienta > 0) ? experienta : 0;
	}
	Echipaj(const Echipaj& e) {
		this->numeComandant = new char[strlen(e.numeComandant) + 1];
		strcpy(this->numeComandant, e.numeComandant);
		this->numarMembri = e.numarMembri;
		this->experientaMedie = e.experientaMedie;
	}
	~Echipaj() {
		delete[] this->numeComandant;
	}
	Echipaj& operator=(const Echipaj& e) {
		if (this != &e) {
			char* copieNume = new char[strlen(e.numeComandant) + 1];
			strcpy(copieNume, e.numeComandant);
			delete[] this->numeComandant;
			this->numeComandant = copieNume;
			this->numarMembri = (e.numarMembri > 0) ? e.numarMembri : 0;
			this->experientaMedie = (e.experientaMedie > 0) ? e.experientaMedie : 0;
		}
		return *this;
	}
	void afisare() const {
		cout << "Numele comandantului este: " << this->numeComandant << endl;
		cout << "Numarul membrilor: " << this->numarMembri << endl;
		cout << "Experienta medie este: " << this->experientaMedie << endl;
	}
};

class Misiune {
private:
	char* denumire;
	NavaSpatiala* nava;
	Echipaj echipaj;
	float distanta;
	static int misiuniActive;
public:
	Misiune(const char* nume, NavaSpatiala* n, const Echipaj& e, float d) : echipaj(e) {
		if (nume != nullptr) {
			this->denumire = new char[strlen(nume) + 1];
			strcpy(this->denumire, nume);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->nava = n;
		this->distanta = (d > 0) ? d : 0;
		misiuniActive++;
	}
	Misiune(const Misiune& m) : echipaj(m.echipaj) {
		this->denumire = new char[strlen(m.denumire) + 1];
		strcpy(this->denumire, m.denumire);
		this->nava = m.nava;
		this->distanta = m.distanta;
		misiuniActive++;
	}
	Misiune& operator=(const Misiune& m) {
		if (this != &m) {
			char* copieDenumire = new char[strlen(m.denumire) + 1];
			strcpy(copieDenumire, m.denumire);
			delete[] this->denumire;
			this->denumire = copieDenumire;
			this->nava = m.nava;
			this->echipaj = m.echipaj;
			this->distanta = (m.distanta > 0) ? m.distanta : 0;
		}
		return *this;
	}
	~Misiune() {
		delete[] this->denumire;
		misiuniActive--;
	}
	bool executaMisiune() const {
		if (this->nava != nullptr && this->nava->calculeazaAutonomie() >= this->distanta)
			return 1;
		else
			return 0;
	}
	void afisare() const {
		cout << "Denumirea misiunii este: " << this->denumire << endl;
		if (this->nava != nullptr)
			this->nava->afisare();
		else
			cout << "Misiunea nu are o nava asociata! " << endl;
		cout << endl;
		this->echipaj.afisare();
		cout << "Distanta misiunii este: " << this->distanta << endl;
	}
	static int getMisiuniActive() {
		return misiuniActive;
	}
};

int Misiune::misiuniActive = 0

int main() {
	NavaTransport n1("TR-101", 100, 2020, 50, 3);
	NavaCercetare n2("CR-202", 150, 2023, 80, true);
	Echipaj e1("Alex", 5, 8.5);
	Echipaj e2("Mihai", 4, 9.2);
	Misiune m1("Transport resurse", &n1, e1, 150);
	Misiune m2("Explorare planeta", &n2, e2, 300);
	cout << "=== AFISARE MISIUNI ===" << endl;
	m1.afisare();
	cout << endl;
	m2.afisare();
	cout << endl;
	cout << "=== VERIFICARE EXECUTARE ===" << endl;
	cout << "Misiunea 1: " << (m1.executaMisiune() ? "Poate fi executata" : "Nu poate fi executata") << endl;
	cout << "Misiunea 2: " << (m2.executaMisiune() ? "Poate fi executata" : "Nu poate fi executata") << endl;
	cout << endl;
	cout << "=== CONSTRUCTOR DE COPIERE ===" << endl;
	Misiune m3(m1);
	m3.afisare();
	cout << endl;
	cout << "=== OPERATOR DE ATRIBUIRE ===" << endl;
	Misiune m4("Misiune temporara", &n2, e2, 50);
	m4 = m1;
	m4.afisare();
	cout << endl;
	cout << "=== POLIMORFISM ===" << endl;
	NavaSpatiala** nave = new NavaSpatiala * [4];
	nave[0] = new NavaTransport("TR-303", 120, 2021, 60, 4);
	nave[1] = new NavaCercetare("CR-404", 200, 2024, 90, true);
	nave[2] = new NavaTransport("TR-505", 80, 2019, 30, 2);
	nave[3] = new NavaCercetare("CR-606", 100, 2022, 40, false);
	for (int i = 0; i < 4; i++) {
		cout << "\nNava " << i + 1 << ":" << endl;
		nave[i]->afisare();
		cout << "Autonomie: " << nave[i]->calculeazaAutonomie() << endl;
	}
	cout << endl;
	cout << "=== CONTOR MISIUNI ACTIVE ===" << endl;
	cout << Misiune::getMisiuniActive() << endl;
	for (int i = 0; i < 4; i++) {
		delete nave[i];
	}
	delete[] nave;
	cout << "Misiuni active inainte de terminarea programului: " << Misiune::getMisiuniActive() << endl;
	return 0;
}
