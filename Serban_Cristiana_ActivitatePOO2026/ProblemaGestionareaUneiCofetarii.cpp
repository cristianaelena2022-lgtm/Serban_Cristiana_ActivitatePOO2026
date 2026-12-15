//Problema gestionarea unei cofetarii
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <stdexcept>
using namespace std;

class Produs {
private:
	const int id;
	static int contor;
	char* denumire;
	string categorie;
	float pret;
	int nrIngrediente;
	float* cantitatiIngrediente;
	friend class Client;
public:
	Produs() : id(contor++) {
		this->denumire = new char[strlen("Tiramisu") + 1];
		strcpy(this->denumire, "Tiramisu");
		this->categorie = "Prajitura";
		this->pret = 150;
		this->nrIngrediente = 3;
		this->cantitatiIngrediente = new float[3] {3, 20, 30};
	}
	Produs(const char* denumireNoua, const string& categorieNoua, float pretNou, int numar, float* cantitati) : id(contor++) {
		if (denumireNoua != nullptr) {
			this->denumire = new char[strlen(denumireNoua) + 1];
			strcpy(this->denumire, denumireNoua);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->categorie = categorieNoua;
		this->pret = (pretNou > 0) ? pretNou : 0;
		this->nrIngrediente = (numar > 0 && cantitati != nullptr) ? numar : 0;
		this->cantitatiIngrediente = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
		if (this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				if (cantitati[i] > 0)
					this->cantitatiIngrediente[i] = cantitati[i];
				else
					this->cantitatiIngrediente[i] = 0;
	}
	Produs(const Produs& produs) : id(produs.id) {
		contor++;
		if (produs.denumire != nullptr) {
			this->denumire = new char[strlen(produs.denumire) + 1];
			strcpy(this->denumire, produs.denumire);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->categorie = produs.categorie;
		this->pret = produs.pret;
		this->nrIngrediente = (produs.nrIngrediente > 0 && produs.cantitatiIngrediente != nullptr) ? produs.nrIngrediente : 0;
		this->cantitatiIngrediente = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
		if (this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				this->cantitatiIngrediente[i] = produs.cantitatiIngrediente[i];
	}
	virtual ~Produs() {
		delete[] this->denumire;
		delete[] this->cantitatiIngrediente;
	}
	Produs& operator=(const Produs& produs) {
		if (this != &produs) {
			char* copieD;
			if (produs.denumire != nullptr) {
				copieD = new char[strlen(produs.denumire) + 1];
				strcpy(copieD, produs.denumire);
			}
			else {
				copieD = new char[strlen("Necunoscuta") + 1];
				strcpy(copieD, "Necunoscuta");
			}
			delete[] this->denumire;
			this->denumire = copieD;
			this->categorie = produs.categorie;
			this->pret = produs.pret;
			this->nrIngrediente = (produs.nrIngrediente > 0 && produs.cantitatiIngrediente != nullptr) ? produs.nrIngrediente : 0;
			float* copieC = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
			if (copieC != nullptr)
				for (int i = 0; i < this->nrIngrediente; i++)
					copieC[i] = produs.cantitatiIngrediente[i];
			delete[] this->cantitatiIngrediente;
			this->cantitatiIngrediente = copieC;
		}
		return *this;
	}
	const int getId() const {
		return this->id;
	}
	int getContor() const {
		return contor;
	}
	const char* getDenumire() const {
		return this->denumire;
	}
	void setDenumire(const char* valoare) {
		char* copie;
		if (valoare != nullptr) {
			copie = new char[strlen(valoare) + 1];
			strcpy(copie, valoare);
		}
		else {
			copie = new char[strlen("Necunoscuta") + 1];
			strcpy(copie, "Necunoscuta");
		}
		delete[] this->denumire;
		this->denumire = copie;
	}
	const string getCategorie() const {
		return this->categorie;
	}
	void setCategorie(const string& valoare) {
		this->categorie = valoare;
	}
	float getPret() const {
		return this->pret;
	}
	void setPret(float valoare) {
		this->pret = (valoare > 0) ? valoare : 0;
	}
	int getNrIngrediente() const {
		return this->nrIngrediente;
	}
	void setNrIngrediente(int valoare) {
		this->nrIngrediente = (valoare > 0) ? valoare : 0;
		float* copie = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
		if (copie != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				if (this->cantitatiIngrediente != nullptr)
					copie[i] = this->cantitatiIngrediente[i];
				else
					copie[i] = 0;
		delete[] this->cantitatiIngrediente;
		this->cantitatiIngrediente = copie;
	}
	float* getCantitatiIngrediente() const {
		return this->cantitatiIngrediente;
	}
	void setCantitatiIngrediente(float* valoare) {
		float* copie = (this->nrIngrediente > 0 && valoare != nullptr) ? new float[this->nrIngrediente] : nullptr;
		if (copie != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				copie[i] = valoare[i];
		delete[] this->cantitatiIngrediente;
		this->cantitatiIngrediente = copie;
	}
	float calculeazaCantitateTotala() const {
		float suma = 0;
		if (this->nrIngrediente > 0 && this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				suma += this->cantitatiIngrediente[i];
		return suma;
	}
	float calculeazaPretMediuPerIngredient() const {
		if (this->nrIngrediente > 0)
			return this->pret / this->nrIngrediente;
		else
			throw out_of_range("Nu exista elemente");
	}
	friend ostream& operator<<(ostream& out, const Produs& produs) {
		out << produs.id << endl;
		out << produs.denumire << endl;
		out << produs.categorie << endl;
		out << produs.pret << endl;
		out << produs.nrIngrediente << endl;
		if (produs.cantitatiIngrediente != nullptr)
			for (int i = 0; i < produs.nrIngrediente; i++)
				out << produs.cantitatiIngrediente[i] << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Produs& produs) {
		int id1;
		in >> id1;
		in.get();
		string denumireNoua;
		getline(in, denumireNoua);
		char* copie;
		if (denumireNoua != "") {
			copie = new char[denumireNoua.size() + 1];
			strcpy(copie, denumireNoua.c_str());
		}
		else {
			copie = new char[strlen("Necunoscuta") + 1];
			strcpy(copie, "Necunoscuta");
		}
		delete[] produs.denumire;
		produs.denumire = copie;
		string categorieNoua;
		getline(in, categorieNoua);
		produs.categorie = categorieNoua;
		float pretNou;
		in >> pretNou;
		produs.pret = (pretNou > 0) ? pretNou : 0;
		int numar;
		in >> numar;
		produs.nrIngrediente = (numar > 0) ? numar : 0;
		float* cantitati = (produs.nrIngrediente > 0) ? new float[produs.nrIngrediente] : nullptr;
		float* copieC = (produs.nrIngrediente > 0) ? new float[produs.nrIngrediente] : nullptr;
		if (cantitati != nullptr)
		   for (int i = 0; i < produs.nrIngrediente; i++) {
			  in >> cantitati[i];
			  copieC[i] = (cantitati[i] > 0) ? cantitati[i] : 0;
		}
		delete[] cantitati;
		delete[] produs.cantitatiIngrediente;
		produs.cantitatiIngrediente = copieC;
		return in;
	}
	bool operator==(const Produs& produs) const {
		return (this->pret == produs.pret && this->categorie == produs.categorie);
	}
	float operator+(const Produs& produs) const {
		return this->pret + produs.pret;
	}
	Produs& operator+=(const Produs& produs) {
		this->pret += produs.pret;
		return *this;
	}
	float operator[](int index) const {
		if (index >= 0 && index < this->nrIngrediente && this->cantitatiIngrediente != nullptr)
			return this->cantitatiIngrediente[index];
		else
			throw out_of_range("Index invalid");
	}
	float operator()() const {
		float suma = 0;
		if (this->nrIngrediente > 0 && this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				suma += this->cantitatiIngrediente[i];
		return suma;
	}
	virtual float calculeazaPretFinal() const {
		return this->pret;
	}
	void salveazaInFisierText(const string& numeFisier) {
		ofstream fisier(numeFisier);
		if (fisier.is_open()) 
			fisier << *this;
		fisier.close();
	}
	void citesteDinFisierText(const string& numeFisier) {
		ifstream fisier(numeFisier);
		if (fisier.is_open()) {
			Produs p;
			while (fisier >> p)
				*this = p;
		}
		fisier.close();
	}
	void adaugaInFisierText(const string& numeFisier) {
		fstream fisier(numeFisier, ios::out | ios::app);
		if (fisier.is_open())
			fisier << *this;
		fisier.close();
	}
	void scrieInFisierBinar(fstream& fisier) {
		if (fisier.is_open()) {
			int lungimeD = strlen(this->denumire);
			fisier.write((char*)&lungimeD, sizeof(int));
			for (int i = 0; i < lungimeD; i++)
				fisier.write((char*)&this->denumire[i], sizeof(char));
			int lungimeS = this->categorie.size();
			fisier.write((char*)&lungimeS, sizeof(int));
			for (int i = 0; i < lungimeS; i++)
				fisier.write((char*)&this->categorie[i], sizeof(char));
			fisier.write((char*)&this->pret, sizeof(float));
			fisier.write((char*)&this->nrIngrediente, sizeof(int));
			for (int i = 0; i < this->nrIngrediente; i++)
				fisier.write((char*)&this->cantitatiIngrediente[i], sizeof(float));
		}
	}
	void citesteDinFisierBinar(fstream& fisier) {
		if (fisier.is_open()) {
			int lungimeD;
			fisier.read((char*)&lungimeD, sizeof(int));
			if (!fisier || lungimeD < 0)
				return;
			char* copieD = new char[lungimeD + 1];
			for (int i = 0; i < lungimeD; i++)
				fisier.read((char*)&copieD[i], sizeof(char));
			if (!fisier) {
				delete[] copieD;
				return;
			}
			copieD[lungimeD] = '\0';
			int lungimeC;
			fisier.read((char*)&lungimeC, sizeof(int));
			if (!fisier || lungimeC < 0) {
				delete[] copieD;
				return;
			}
			string copieC;
			copieC.resize(lungimeC);
			for (int i = 0; i < lungimeC; i++)
				fisier.read((char*)&copieC[i], sizeof(char));
			if (!fisier) {
				delete[] copieD;
				return;
			}
			float pretNou;
			fisier.read((char*)&pretNou, sizeof(float));
			if (!fisier || pretNou < 0) {
				delete[] copieD;
				return;
			}
			int numar;
			fisier.read((char*)&numar, sizeof(int));
			if (!fisier || numar < 0) {
				delete[] copieD;
				return;
			}
			float* copieCi = (numar > 0) ? new float[numar] : nullptr;
			if (copieCi != nullptr)
				for (int i = 0; i < numar; i++)
					fisier.read((char*)&copieCi[i], sizeof(float));
			if (!fisier) {
				delete[] copieD;
				delete[] copieCi;
				return;
			}
			delete[] this->denumire;
			delete[] this->cantitatiIngrediente;
			this->denumire = copieD;
			this->categorie = copieC;
			this->pret = (pretNou > 0) ? pretNou : 0;
			this->nrIngrediente = numar;
			this->cantitatiIngrediente = copieCi;
		}
	}
};

int Produs::contor = 100;

class Client {
private:
	string nume;
	int varsta;
	Produs produsPreferat;
public:
	Client() : produsPreferat() {
		this->nume = "Popescu Georgel";
		this->varsta = 50;
	}
	Client(const string& numeNou, int varstaNoua, const char* denumire, const string& categorie, float pret, int nr, float* cantitati) : produsPreferat(denumire, categorie, pret, nr, cantitati) {
		this->nume = numeNou;
		this->varsta = (varstaNoua > 0) ? varstaNoua : 0;
	}
	Client(const Client& client) : produsPreferat(client.produsPreferat) {
		this->nume = client.nume;
		this->varsta = client.varsta;
	}
	~Client() {

	}
	void afiseazaInformatiileClientului() const {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << produsPreferat << endl;
		cout << endl;
	}
	void modificaProdusulPreferat() {
		this->produsPreferat.setDenumire("Ecler");
		this->produsPreferat.setCategorie("Prajitura");
		this->produsPreferat.setPret(200);
		this->produsPreferat.setNrIngrediente(2);
		float cantitati[2] = { 20, 30 };
		this->produsPreferat.setCantitatiIngrediente(cantitati);
	}
};

class ProdusPersonalizat : public Produs {
private:
	string mesaj;
	float costPersonalizare;
public:
	ProdusPersonalizat() : Produs() {
		this->mesaj = "Sarbatori fericite!";
		this->costPersonalizare = 30;
	}
	ProdusPersonalizat(const string& mesajNou, float cost) : Produs("Tort cu Ciocolata", "Prajituri", 100, 2, new float[2]{20, 30}) {
		this->mesaj = mesajNou;
		this->costPersonalizare = (cost > 0) ? cost : 0;
	}
	ProdusPersonalizat(const ProdusPersonalizat& produs) : Produs(produs) {
		this->mesaj = produs.mesaj;
		this->costPersonalizare = (produs.costPersonalizare > 0) ? produs.costPersonalizare : 0;
	}
	~ProdusPersonalizat() {

	}
	void afisareDetaliiProdusDetaliate() const {
		cout << (const Produs&)*this << endl;
		cout << this->mesaj << endl;
		cout << this->costPersonalizare << endl;
		cout << endl;
	}
	float calculeazaPretFinal() const override {
		return getPret() + this->costPersonalizare;
	}
};


int main() {
	float cantitati1[2] = { 10, 20 };
	float cantitati2[3] = { 15, 25, 30 };
	float cantitati3[2] = { 40, 50 };
	Produs p1("Ecler", "Prajituri", 25, 2, cantitati1);
	Produs p2("Tiramisu", "Desert", 35, 3, cantitati2);
	Produs p3("Cheesecake", "Torturi", 50, 2, cantitati3);
	Produs p4(p1);
	cout << "\nProdus copiat:\n" << p4;
	Produs p5;
	p5 = p2;
	cout << "\nProdus atribuit:\n" << p5;
	cout << "\nProdusele sunt egale? " << (p1 == p2) << endl;
	cout << "Suma preturilor: " << (p1 + p2) << endl;
	p1 += p2;
	cout << "Produs dupa +=:\n" << p1;
	cout << "Cantitatea ingredientului 0: " << p2[0] << endl;
	cout << "Cantitatea totala: " << p2() << endl;
	cout << "Pret mediu per ingredient: "
		<< p2.calculeazaPretMediuPerIngredient() << endl;
	try {
		Produs pGol;
		cout << pGol.calculeazaPretMediuPerIngredient() << endl;
	}
	catch (const exception& e) {
		cout << "Exceptie: " << e.what() << endl;
	}
	Client c;
	cout << "\nClient initial:\n";
	c.afiseazaInformatiileClientului();
	c.modificaProdusulPreferat();
	cout << "\nClient dupa modificare:\n";
	c.afiseazaInformatiileClientului();
	p2.salveazaInFisierText("produse.txt");
	p3.adaugaInFisierText("produse.txt");
	Produs pCititText;
	pCititText.citesteDinFisierText("produse.txt");
	cout << "\nProdus citit din fisier text:\n" << pCititText;
	{
		fstream fisier("produse.bin", ios::out | ios::binary);
		if (fisier.is_open()) {
			p2.scrieInFisierBinar(fisier);
			fisier.close();
		}
	}
	Produs pCititBinar;
	{
		fstream fisier("produse.bin", ios::in | ios::binary);
		if (fisier.is_open()) {
			pCititBinar.citesteDinFisierBinar(fisier);
			fisier.close();
		}
	}
	cout << "\nProdus citit din fisier binar:\n" << pCititBinar;
	ProdusPersonalizat pp1("La multi ani!", 20);
	ProdusPersonalizat pp2("Felicitari!", 30);
	Produs* produse[5] = {
		new Produs(p1),
		new Produs(p2),
		new Produs(p3),
		new ProdusPersonalizat(pp1),
		new ProdusPersonalizat(pp2)
	};
	cout << "\nAfisare vector de produse:\n";
	for (int i = 0; i < 5; i++) {
		cout << *produse[i];
	}
	cout << "\nCalcul pret final:\n";
	for (int i = 0; i < 5; i++) {
		cout << produse[i]->calculeazaPretFinal() << endl;
	}
	for (int i = 0; i < 5; i++) {
		delete produse[i];
	}
	return 0;
}
