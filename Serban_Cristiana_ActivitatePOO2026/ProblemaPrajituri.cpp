#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <stdexcept>
using namespace std;

class Prajitura {
private:
	float gramaj;
	float pret;
	string denumire;
	char* ingredientePrincipale;
	int nrIngrediente;
	float* cantitatiIngrediente;
	const int id;
	static int contor;
	friend class Client;
public:
	Prajitura() : id(contor++) {
		this->gramaj = 120;
		this->pret = 18.5;
		this->denumire = "Ecler cu vanilie";
		this->ingredientePrincipale = new char[strlen("faina, lapte, oua") + 1];
		strcpy(this->ingredientePrincipale, "faina, lapte, oua");
		this->nrIngrediente = 3;
		this->cantitatiIngrediente = new float[3];
		this->cantitatiIngrediente[0] = 50;
		this->cantitatiIngrediente[1] = 40;
		this->cantitatiIngrediente[2] = 30;
	}
	Prajitura(float gramaj1, float pret1, const string& denumire1, const char* ingdr, int numar, float* cantitati) : id(contor++) {
		this->gramaj = (gramaj1 > 0) ? gramaj1 : 0;
		this->pret = (pret1 > 0) ? pret1 : 0;
		this->denumire = (denumire1 != "") ? denumire1 : "";
		if (ingdr != nullptr) {
			this->ingredientePrincipale = new char[strlen(ingdr) + 1];
			strcpy(this->ingredientePrincipale, ingdr);
		}
		else {
			this->ingredientePrincipale = new char[strlen("Necunoscute") + 1];
			strcpy(this->ingredientePrincipale, "Necunoscute");
		}
		this->nrIngrediente = (numar > 0 && cantitati != nullptr) ? numar : 0;
		if (this->nrIngrediente > 0)
		{
			this->cantitatiIngrediente = new float[this->nrIngrediente];
			for (int i = 0; i < this->nrIngrediente; i++)
				if (cantitati[i] > 0)
					this->cantitatiIngrediente[i] = cantitati[i];
				else
					this->cantitatiIngrediente[i] = 0;
		}
		else
			this->cantitatiIngrediente = nullptr;
	}
	Prajitura(const Prajitura& p) : id(contor++) {
		this->gramaj = (p.gramaj > 0) ? p.gramaj : 0;
		this->pret = (p.pret > 0) ? p.pret : 0;
		this->denumire = p.denumire;
		if (p.ingredientePrincipale != nullptr) {
			this->ingredientePrincipale = new char[strlen(p.ingredientePrincipale) + 1];
			strcpy(this->ingredientePrincipale, p.ingredientePrincipale);
		}
		else {
			this->ingredientePrincipale = new char[strlen("Necunoscute") + 1];
			strcpy(this->ingredientePrincipale, "Necunoscute");
		}
		this->nrIngrediente = (p.nrIngrediente > 0 && p.cantitatiIngrediente != nullptr) ? p.nrIngrediente : 0;
		if (this->nrIngrediente > 0) {
			this->cantitatiIngrediente = new float[this->nrIngrediente];
			for (int i = 0; i < this->nrIngrediente; i++)
				if (p.cantitatiIngrediente[i] > 0)
					this->cantitatiIngrediente[i] = p.cantitatiIngrediente[i];
				else
					this->cantitatiIngrediente[i] = 0;
		}
		else
			this->cantitatiIngrediente = nullptr;

	}
	Prajitura& operator=(const Prajitura& p) {
		if (this != &p) {
			this->gramaj = (p.gramaj > 0) ? p.gramaj : 0;
			this->pret = (p.pret > 0) ? p.pret : 0;
			this->denumire = p.denumire;
			char* copieIngrediente;
			if (p.ingredientePrincipale != nullptr) {
				copieIngrediente = new char[strlen(p.ingredientePrincipale) + 1];
				strcpy(copieIngrediente, p.ingredientePrincipale);
			}
			else {
				copieIngrediente = new char[strlen("Necunoscute") + 1];
				strcpy(copieIngrediente, "Necunoscute");
			}
			delete[] this->ingredientePrincipale;
			this->ingredientePrincipale = copieIngrediente;
			this->nrIngrediente = (p.nrIngrediente > 0 && p.cantitatiIngrediente != nullptr) ? p.nrIngrediente : 0;
			float* copieCantitati;
			if (this->nrIngrediente > 0) {
				copieCantitati = new float[this->nrIngrediente];
				for (int i = 0; i < this->nrIngrediente; i++)
					if (p.cantitatiIngrediente[i] > 0)
						copieCantitati[i] = p.cantitatiIngrediente[i];
					else
						copieCantitati[i] = 0;
			}
			else
				copieCantitati = nullptr;
			delete[] this->cantitatiIngrediente;
			this->cantitatiIngrediente = copieCantitati;
		}
		return *this;
	}
	virtual ~Prajitura() {
		delete[] this->ingredientePrincipale;
		delete[] this->cantitatiIngrediente;
	}
	virtual void afiseazaTip() const {
		cout << "Prajitura simpla" << endl;
	}
	float getGramaj() const {
		return this->gramaj;
	}
	float getPret() const {
		return this->pret;
	}
	const string getDenumire() const {
		return this->denumire;
	}
	const char* getIngredientePrincipale() const {
		return this->ingredientePrincipale;
	}
	int getNrIngrediente() const {
		return this->nrIngrediente;
	}
	const float* getCantitatiIngrediente() const {
		return this->cantitatiIngrediente;
	}
	int getId() const {
		return id;
	}
	void setGramaj(float valoare) {
		this->gramaj = (valoare > 0) ? valoare : this->gramaj;
	}
	void setPret(float valoare) {
		this->pret = (valoare > 0) ? valoare : this->pret;
	}
	void setDenumire(const string& valoare) {
		this->denumire = valoare;
	}
	void setIngredientePrincipale(const char* valoare) {
		char* copie;
		if (valoare != nullptr) {
			copie = new char[strlen(valoare) + 1];
			strcpy(copie, valoare);
			delete[] this->ingredientePrincipale;
			this->ingredientePrincipale = copie;
		}
	}
	void setCantitatiIngrediente(int index, const float* valoare) {
		if (index > 0 && valoare != nullptr) {
			float* copie = new float[index];
			for (int i = 0; i < index; i++)
				if (valoare[i] > 0)
					copie[i] = valoare[i];
				else
					copie[i] = 0;
			delete[] this->cantitatiIngrediente;
			this->cantitatiIngrediente = copie;
			this->nrIngrediente = index;
		}
	}
	float calculeazaCantitateTotala() const {
		float suma = 0;
		if(this->cantitatiIngrediente != nullptr)
		   for (int i = 0; i < this->nrIngrediente; i++)
			  suma += this->cantitatiIngrediente[i];
		return suma;
	}
	float calculeazaPretPer100g() const {
		if (this->gramaj > 0)
		   return this->pret / this->gramaj * 100;
		throw out_of_range("Gramaj invalid");
	}
	float calculeazaProcentIngredient(int index) const{
		if (index >= 0 && index < this->nrIngrediente && this->cantitatiIngrediente != nullptr)
			if(calculeazaCantitateTotala() > 0)
			   return this->cantitatiIngrediente[index] / calculeazaCantitateTotala() * 100;
		throw out_of_range("Index invalid");
	}
	Prajitura operator+(float valoare) {
		Prajitura copie = *this;
		if (valoare > 0 || (valoare < 0 && -valoare < copie.pret))
			copie.pret += valoare;
		return copie;
	}
	Prajitura& operator+=(float valoare) {
		if (valoare > 0 || (valoare < 0 && -valoare < this->pret))
			this->pret += valoare;
		return *this;
	}
	bool operator==(const Prajitura& p) const {
		return (this->denumire == p.denumire && this->gramaj == p.gramaj);
	}
	Prajitura& operator--(){
		if (this->gramaj - 10 >= 0)
			 this->gramaj -= 10;
		return *this;
	}
	explicit operator float() const {
		return this->pret;
	}
	explicit operator int() const {
		return (int)this->gramaj;
	}
	friend ostream& operator<<(ostream& out, const Prajitura& p) {
		out << "Id: " << p.id << endl;
		out << "Denumire: " << p.denumire << endl;
		out << "Gramaj: " << p.gramaj << endl;
		out << "Pret: " << p.pret << endl;
		out << "Ingredientele principale: " << p.ingredientePrincipale << endl;
		out << "Nr. ingredientelor: " << p.nrIngrediente << endl;
		out << "Cantitatile ingredientelor: ";
		if (p.cantitatiIngrediente != nullptr)
	       for (int i = 0; i < p.nrIngrediente; i++)
			  out << p.cantitatiIngrediente[i] << " , ";
		out << endl;
		out << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Prajitura& p) {
		float pret1;
		in >> pret1;
		p.pret = (pret1 > 0) ? pret1 : 0;
		float gramaj1;
		in >> gramaj1;
		p.gramaj = (gramaj1 > 0) ? gramaj1 : 0;
		string denumire1;
		in.get();
		getline(in, denumire1);
		p.denumire = denumire1;
		string ingrediente;
		getline(in, ingrediente);
		char* copie = new char[ingrediente.size() + 1];
		strcpy(copie, ingrediente.c_str());
		delete[] p.ingredientePrincipale;
		p.ingredientePrincipale = copie;
		int numar;
		in >> numar;
		p.nrIngrediente = (numar > 0) ? numar : 0;
		float* copie1 = (p.nrIngrediente > 0) ? new float[p.nrIngrediente] : nullptr;
		if (copie1 != nullptr)
		   for (int i = 0; i < p.nrIngrediente; i++) {
			   float valoare;
			   in >> valoare;
			   copie1[i] = valoare;
		   }
	   delete[] p.cantitatiIngrediente;
	   p.cantitatiIngrediente = copie1;
	   return in;
	}
	void salveazaInFisierText(const string& numeFisier) {
		ofstream fisier(numeFisier);
		if (fisier.is_open()) {
			fisier << *this;
		}
		fisier.close();
	}
	void citesteDinFisierText(const string& numeFisier) {
		ifstream citire(numeFisier);
		if (citire.is_open()) {
			Prajitura copie;
			citire >> copie;
			if(citire)
			   *this = copie;
		}
		citire.close();
	}
	void salveazaInFisierBinar(const string& numeFisier) {
		ofstream fisier(numeFisier, ios::binary);
		if (fisier.is_open()) {
			fisier.write((const char*)&this->id, sizeof(int));
			fisier.write((const char*)&this->gramaj, sizeof(float));
			fisier.write((const char*)&this->pret, sizeof(float));
			int lungimeDenumire = this->denumire.size();
			fisier.write((const char*)&lungimeDenumire, sizeof(int));
			fisier.write(this->denumire.c_str(), lungimeDenumire);
			int lungimeIngrediente = strlen(this->ingredientePrincipale);
			fisier.write((const char*)&lungimeIngrediente, sizeof(int));
			fisier.write(this->ingredientePrincipale, lungimeIngrediente);
			fisier.write((const char*)&this->nrIngrediente, sizeof(int));
			if (this->cantitatiIngrediente != nullptr && this->nrIngrediente > 0)
			   for (int i = 0; i < this->nrIngrediente; i++)
				  fisier.write((const char*)&this->cantitatiIngrediente[i], sizeof(float));
		}
		fisier.close();
	}
	void citesteDinFisierBinar(const string& numeFisier) {
		ifstream citire(numeFisier, ios::binary);
		if (citire.is_open()) {
			int idCitit;
			citire.read((char*)&idCitit, sizeof(int));
			citire.read((char*)&this->gramaj, sizeof(float));
			citire.read((char*)&this->pret, sizeof(float));
			int lungimeDenumire;
			citire.read((char*)&lungimeDenumire, sizeof(int));
			char* copieDenumire = new char[lungimeDenumire + 1];
			for (int i = 0; i < lungimeDenumire; i++)
				citire.read((char*)&copieDenumire[i], sizeof(char));
			copieDenumire[lungimeDenumire] = '\0';
			this->denumire = copieDenumire;
			delete[] copieDenumire;
			int lungimeIngrediente;
			citire.read((char*)&lungimeIngrediente, sizeof(int));
			char* copieIngrediente = new char[lungimeIngrediente + 1];
			for (int i = 0; i < lungimeIngrediente; i++)
				citire.read((char*)&copieIngrediente[i], sizeof(char));
			copieIngrediente[lungimeIngrediente] = '\0';
			if (this->ingredientePrincipale != nullptr)
				delete[] this->ingredientePrincipale;
			this->ingredientePrincipale = copieIngrediente;
			citire.read((char*)&this->nrIngrediente, sizeof(int));
			float* copieCantitati = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
			for (int i = 0; i < this->nrIngrediente; i++)
				citire.read((char*)&copieCantitati[i], sizeof(float));
			if (this->cantitatiIngrediente != nullptr)
				delete[] this->cantitatiIngrediente;
			this->cantitatiIngrediente = copieCantitati;
		}
		citire.close();
	}
};

int Prajitura::contor = 1000;

class Client {
private:
	string nume;
	string telefon;
	Prajitura ecler;
public:
	Client() : ecler() {
		this->nume = "Popescu Aurel";
		this->telefon = "077777777";
	}
	Client(const string& nume1, const string& telefon1, const Prajitura& retetaecler) : ecler(retetaecler) {
		this->nume = nume1;
		this->telefon = telefon1;
	}
	Client(const Client& c) : ecler(c.ecler) {
		this->nume = c.nume;
		this->telefon = c.telefon;
	}
	const string& getNume() const {
		return this->nume;
	}
	const string& getTelefon() const {
		return this->telefon;
	}
	const Prajitura& getEcler() const {
		return this->ecler;
	}
	void setNume(const string& numeNou) {
		this->nume = numeNou;
	}
	void setTelefon(const string& telefonNou) {
		this->telefon = telefonNou;
	}
	void setPrajitura(const Prajitura& p) {
		this->ecler = p;
	}
	Client& operator=(const Client& c) {
		if (this != &c) {
			this->nume = c.nume;
			this->telefon = c.telefon;
			this->ecler = c.ecler;
		}
		return *this;
	}
	bool operator==(const Client& c) const {
		return (this->nume == c.nume && this->telefon == c.telefon);
	}
	friend ostream& operator<<(ostream& out, const Client& c) {
		out << "Nume: " << c.nume << endl;
		out << "Telefon: " << c.telefon << endl;
		out << "Prajitura: " << c.ecler << endl;
		return out;
	}
	float calculeazaValoareComanda() const {
		return this->ecler.getPret();
	}
};

class PrajituraPersonalizata : public Prajitura {
private:
	string mesajPersonalizat;
	float costPersonalizare;
public:
	PrajituraPersonalizata() : Prajitura() {
		this->mesajPersonalizat = "Sarbatori fericite!";
		this->costPersonalizare = 100;
	}
	PrajituraPersonalizata(float g, float p, string d, const char* i, int n, float* c, string mesaj, float cost) : Prajitura(g, p, d, i, n, c) {
		this->mesajPersonalizat = mesaj;
		this->costPersonalizare = cost;
	}
	PrajituraPersonalizata(const PrajituraPersonalizata& pp) : Prajitura(pp) {
		this->mesajPersonalizat = pp.mesajPersonalizat;
		this->costPersonalizare = pp.costPersonalizare;
	}
	void afiseazaTip() const override {
		cout << "Prajitura Personalizata" << endl;
	}
	const string& getMesajPersonalizat() const {
		return this->mesajPersonalizat;
	}
	float getCostPersonalizare() const {
		return this->costPersonalizare;
	}
	void setMesajPersonalizat(const string& mesaj) {
		this->mesajPersonalizat = mesaj;
	}
	void setCostPersonalizat(float pret) {
		this->costPersonalizare = pret;
	}
	float calculeazaPretFinal() const {
		return this->costPersonalizare + getPret();
	}
	PrajituraPersonalizata& operator=(const PrajituraPersonalizata& pp) {
		if (this != &pp) {
			Prajitura::operator=(pp);
			this->mesajPersonalizat = pp.mesajPersonalizat;
			this->costPersonalizare = pp.costPersonalizare;
		}
		return *this;
	}
	bool operator==(const PrajituraPersonalizata& pp) const {
		return (this->mesajPersonalizat == pp.mesajPersonalizat && this->costPersonalizare == pp.costPersonalizare);
	}
	friend ostream& operator<<(ostream& out, const PrajituraPersonalizata& pp) {
		out << static_cast<const Prajitura&>(pp);
		out << "Mesaj: " << pp.mesajPersonalizat << endl;
		out << "Cost suplimentar: " << pp.costPersonalizare << endl;
		out << "Pret final: " << pp.calculeazaPretFinal() << endl;
		out << endl;
		return out;
	}
};

int main() {
	float cantitati[] = { 100, 50, 25 };
	Prajitura p1(175, 25, "Tiramisu", "mascarpone, cafea, piscoturi", 3, cantitati);
	Prajitura p2(p1);
	Prajitura p3;
	p1 = p3;
	Prajitura p4 = p1 + 10;
	cout << (float)p4 << endl;
	cout << (float)p1 << endl;
	p1 += 5;
	cout << (float)p1 << endl;
	--p1;
	cout << (int)p1 << endl;
	cout << (p1 == p2) << endl;
	Prajitura p5;
	cin >> p5;
	cout << p5;
	p1.salveazaInFisierText("prajitura.txt");
	p2.citesteDinFisierText("prajitura.txt");
	p3.salveazaInFisierBinar("prajitura.bin");
	p4.citesteDinFisierBinar("prajitura.bin");
	cout << "Prajitura initiala: " << p3 << endl;
	cout << "Prajitura citita din fisierul binar: " << p4 << endl;
	PrajituraPersonalizata p6(250, 45, "Tort de ciocolata", "ciocolata, frisca", 2, cantitati, "La multi ani!", 30);
	PrajituraPersonalizata p7(p6);
	Prajitura* ptr = new PrajituraPersonalizata(p6);
	cout << *ptr << endl;
	delete ptr;
	return 0;
}
