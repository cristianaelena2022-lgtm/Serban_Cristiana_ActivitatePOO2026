#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <stdexcept>
using namespace std;

class Carte {
private:
	char* titlu;
	char* autor;
	float pret;
	static int contor;
	const int id;
	friend class Biblioteca;
	friend class CompararePreturi;
public:
	Carte(const char* denumire, const char* nume, float suma) : id(contor++) {
		if (denumire != nullptr) {
			this->titlu = new char[strlen(denumire) + 1];
			strcpy(this->titlu, denumire);
		}
		else {
			this->titlu = new char[strlen("Necunoscut") + 1];
			strcpy(this->titlu, "Necunoscut");
		}
		if (nume != nullptr) {
			this->autor = new char[strlen(nume) + 1];
			strcpy(this->autor, nume);
		}
		else {
			this->autor = new char[strlen("Necunoscut") + 1];
			strcpy(this->autor, "Necunoscut");
		}
		this->pret = (suma > 0) ? suma : 0;
	}
	Carte(const Carte& c) : id(contor++) {
		this->titlu = new char[strlen(c.titlu) + 1];
		strcpy(this->titlu, c.titlu);
		this->autor = new char[strlen(c.autor) + 1];
		strcpy(this->autor, c.autor);
		this->pret = c.pret;
	}
	virtual ~Carte() {
		delete[] this->titlu;
		delete[] this->autor;
 	}
	Carte& operator=(const Carte& c) {
		if (this != &c) {
			if (this->titlu != nullptr)
				delete[] this->titlu;
			char* copieTitlu = new char[strlen(c.titlu) + 1];
			strcpy(copieTitlu, c.titlu);
			this->titlu = copieTitlu;
			if (this->autor != nullptr)
				delete[] this->autor;
			char* copieAutor = new char[strlen(c.autor) + 1];
			strcpy(copieAutor, c.autor);
			this->autor = copieAutor;
			this->pret = (c.pret > 0) ? c.pret : 0;
		}
		return *this;
	}
	virtual Carte* clone() const {
		return new Carte(*this);
	}
	void setTitlu(const char* valoare) {
		if (valoare != nullptr) {
			if (this->titlu != nullptr)
				delete[] this->titlu;
		    char* copieTitlu = new char[strlen(valoare) + 1];
			strcpy(copieTitlu, valoare);
			this->titlu = copieTitlu;
		}
		else {
			if (this->titlu != nullptr)
				delete[] this->titlu;
			char* copieTitlu = new char[strlen("Necunoscut") + 1];
			strcpy(copieTitlu, "Necunoscut");
			this->titlu = copieTitlu;
		}
	}
	const char* getTitlu() const {
		return this->titlu;
	}
	void setAutor(const char* valoare) {
		if (valoare != nullptr) {
			if (this->autor != nullptr)
				delete[] this->autor;
			char* copieAutor = new char[strlen(valoare) + 1];
			strcpy(copieAutor, valoare);
			this->autor = copieAutor;
		}
		else {
			if (this->autor != nullptr)
				delete[] this->autor;
			char* copieAutor = new char[strlen("Necunoscut") + 1];
			strcpy(copieAutor, "Necunoscut");
			this->autor = copieAutor;
		}
	}
	const char* getAutor() const {
		return this->autor;
	}
	void setPret(float valoare) {
		this->pret = (valoare > 0) ? valoare : 0;
	}
	float getPret() const {
		return this->pret;
	}
	static int getContor() {
		return contor;
	}
	int getId() const {
		return this->id;
	}
	void descriere() const {
		cout << "Descriere carte de baza." << endl;
	}
	virtual void afisare() {
		cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
		cout << "Id: " << this->id << endl;
		cout << "Contor: " << this->contor << endl;
		cout << "Titlul: " << this->titlu << endl;
		cout << "Autor: " << this->autor << endl;
		cout << "Pret: " << this->pret << endl;
		cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
	}
	friend ostream& operator<<(ostream& out, const Carte& c) {
		out << "-----------------------------------" << endl;
		out << "Id: " << c.id << endl;
		out << "Contor: " << c.contor << endl;
		out << "Titlu: " << c.titlu << endl;
		out << "Autor: " << c.autor << endl;
		out << "Pret: " << c.pret << endl;
		out << "-----------------------------------" << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Carte& c) {
		string titlu1;
		getline(in, titlu1);
		if (c.titlu != nullptr)
			delete[] c.titlu;
		char* copieTitlu = new char[titlu1.size() + 1];
		strcpy(copieTitlu, titlu1.c_str());
		c.titlu = copieTitlu;
		string autor1;
		getline(in, autor1);
		if (c.autor != nullptr)
			delete[] c.autor;
		char* copieAutor = new char[autor1.size() + 1];
		strcpy(copieAutor, autor1.c_str());
		c.autor = copieAutor;
		float suma;
		in >> suma;
		c.pret = (suma > 0) ? suma : 0;
		return in;
	}
	bool operator==(const Carte& c) const {
		return (this->id == c.id);
	}
	Carte operator+(float valoare) {
		Carte copie = *this;
		if (valoare > 0)
			copie.pret += valoare;
		return copie;
	}
	Carte& operator++() {
		this->pret++;
		return *this;
	}
	Carte operator++(int) {
		Carte copie = *this;
		this->pret++;
		return copie;
	}
};

int Carte::contor = 0;

class CarteDigitala : virtual public Carte {
private:
	int dimensiuneMB;
	char* format;
public:
	CarteDigitala(const char* titlu1, const char* autor1, float pret1, int dimensiune1, const char* forma) : Carte(titlu1, autor1, pret1) {
		this->dimensiuneMB = (dimensiune1 > 0) ? dimensiune1 : 0;
		if (forma != nullptr) {
			this->format = new char[strlen(forma) + 1];
			strcpy(this->format, forma);
		}
		else{
			this->format = new char[strlen("Necunoscut") + 1];
			strcpy(this->format, "Necunoscut");
		}
	}
	CarteDigitala(const CarteDigitala& cd) : Carte(cd) {
		this->dimensiuneMB = cd.dimensiuneMB;
		this->format = new char[strlen(cd.format) + 1];
		strcpy(this->format, cd.format);
	}
	~CarteDigitala() {
		delete[] this->format;
	}
	CarteDigitala& operator=(const CarteDigitala& cd) {
		if (this != &cd) {
			Carte::operator=(cd);
			this->dimensiuneMB = cd.dimensiuneMB;
			if (this->format != nullptr)
				delete[] this->format;
			char* copieFormat = new char[strlen(cd.format) + 1];
			strcpy(copieFormat, cd.format);
			this->format = copieFormat;
		}
		return *this;
	}
	Carte* clone() const override {

		return new CarteDigitala(*this);
	}
 	void afisare() override {
		Carte::afisare();
		cout << "Dimensiune in MB: " << this->dimensiuneMB << endl;
		cout << "Format: " << this->format << endl;
	}
	void descriere() const {
		cout << "Descriere carte digitala." << endl;
	}
	bool operator()(int numar) const {
		return (this->dimensiuneMB <= numar);
	}
	CarteDigitala& operator+=(int valoare) {
		if (valoare >= 0)
			this->dimensiuneMB += valoare;
		return *this;
	}
};

class Biblioteca {
private:
	Carte** carti;
	int nrCarti;
public:
	Biblioteca(Carte** cartulici, int numar) {
		this->nrCarti = (numar > 0 && cartulici != nullptr) ? numar : 0;
		this->carti = new Carte * [this->nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
			if (cartulici[i] != nullptr)
				this->carti[i] = cartulici[i]->clone();
			else
				this->carti[i] = nullptr;
	}
	virtual ~Biblioteca(){
		for (int i = 0; i < this->nrCarti; i++)
			delete this->carti[i];
		delete[] this->carti;
	}
	Biblioteca(const Biblioteca& b) {
		this->nrCarti = b.nrCarti;
		this->carti = new Carte * [this->nrCarti];
		for (int i = 0; i < this->nrCarti; i++)
			if (b.carti[i] != nullptr)
				this->carti[i] = b.carti[i]->clone();
			else
				this->carti[i] = nullptr;
	}
	Biblioteca& operator=(const Biblioteca& b) {
		if (this != &b) {
			Carte** copieCarti = new Carte * [b.nrCarti];
			for (int i = 0; i < b.nrCarti; i++)
				if (b.carti[i] != nullptr)
					copieCarti[i] = b.carti[i]->clone();
				else
					copieCarti[i] = nullptr;
			for (int i = 0; i < this->nrCarti; i++)
				delete this->carti[i];
			delete[] this->carti;
			this->carti = copieCarti;
			this->nrCarti = b.nrCarti;
		}
		return *this;
	}
	class Statistici {
	private:
		int nrCarti;
		float pretMediu;
    public:
		Statistici(const Biblioteca& b) {
			this->nrCarti = b.nrCarti;
			float suma = 0;
			int nrPreturi = 0;
			for (int i = 0; i < b.nrCarti; i++) {
				if (b.carti[i] != nullptr) {
					suma += b.carti[i]->getPret();
					nrPreturi++;
				}
			}
			this->pretMediu = (nrPreturi > 0) ? suma / nrPreturi : 0;
		}
		int getNumarCarti() const {
			return this->nrCarti;
		}
		float getPretMediu() const {
			return this->pretMediu;
		}
		void afisareStatistici() const {
			cout << "Numar carti: " << this->nrCarti << endl;
			cout << "Pret mediu: " << this->pretMediu << endl;
		}
	};
	const Carte& operator[](int index) const {
		if (index >= 0 && index < this->nrCarti && this->carti[index] != nullptr)
			return *this->carti[index];
		else
			throw out_of_range("Index invalid!");
	}
	void AdaugareCarte(Carte* c) {
		if (c != nullptr) {
			Carte** copie = new Carte*[this->nrCarti + 1];
			for (int i = 0; i < this->nrCarti; i++)
				copie[i] = this->carti[i];
			copie[this->nrCarti] = c->clone();
			delete[] this->carti;
			this->nrCarti++;
			this->carti = copie;
		}
	}
	virtual void afisare() {
		cout << "Numar carti: " << this->nrCarti << endl;
		for (int i = 0; i < this->nrCarti; i++)
			if (this->carti[i] != nullptr) {
				cout << "Cartea " << i + 1 << ": " << endl;
				this->carti[i]->afisare();
			}
	}
};

class BibliotecaPremium : public Biblioteca {
private: 
	float taxaAbonament;
public:
	BibliotecaPremium(Carte** carticele, int numar, float taxa) : Biblioteca(carticele, numar) {
		this->taxaAbonament = (taxa > 0) ? taxa : 0;
	}
	void afisare() override {
		Biblioteca::afisare();
		cout << "Taxa pe abonament: " << this->taxaAbonament << endl;
	}
	BibliotecaPremium& operator+=(float pret) {
		if (pret >= 0)
			this->taxaAbonament += pret;
		return *this;
	}
};

enum TipCarte {
	FIZICA,
	DIGITALA
};

class CompararePreturi {
public:
	static void compara(const Carte& c1, const Carte& c2) {
		if (c1.pret > c2.pret)
			cout << "Prima carte este mai scumpa." << endl;
		else if (c1.pret < c2.pret)
			cout << "A doua carte este mai scumpa." << endl;
		else
			cout << "Cartile au acelasi pret." << endl;
	}
};


int main() {
	Carte c1("POO", "Autor 1", 50);
	Carte c2("Baze de date", "Autor 2", 70);
	CarteDigitala cd1("C++", "Autor 3", 40, 300, "PDF");
	CarteDigitala cd2("SQL", "Autor 4", 60, 500, "EPUB");
	cout << "===== CARTI =====" << endl;
	cout << c1 << endl;
	cout << cd1 << endl;
	Carte c3 = c1;
	Carte c4("Temporar", "Autor", 10);
	c4 = c2;
	cout << "===== COPIERE =====" << endl;
	cout << c3 << endl;
	cout << c4 << endl;
	cout << "===== OPERATORI CARTE =====" << endl;
	cout << "Cartile au acelasi ID? "
		<< (c1 == c2) << endl;
	Carte c5 = c1 + 20;
	cout << "Pret dupa +20: " << c5.getPret() << endl;
	++c1;
	cout << "Pret dupa prefix ++: " << c1.getPret() << endl;
	c1++;
	cout << "Pret dupa postfix ++: " << c1.getPret() << endl;
	cout << "===== OPERATORI CARTE DIGITALA =====" << endl;
	cd1 += 100;
	cout << "Dimensiune dupa +=100: " << cd1(400) << endl;
	cout << "Este mai mica sau egala cu 400 MB? " << cd1(400) << endl;
	cout << "===== CITIRE CARTE =====" << endl;
	Carte c6("Initial", "Initial", 10);
	cout << "Introduceti titlul, autorul si pretul, pe linii separate:" << endl;
	cin >> c6;
	cout << c6 << endl;
	cout << "===== BIBLIOTECA =====" << endl;
	Carte* vectorCarti[3] = { &c1, &cd1, &c2 };
	Biblioteca b1(vectorCarti, 3);
	b1.afisare();
	cout << "Prima carte din biblioteca: " << b1[0].getTitlu() << endl;
	b1.AdaugareCarte(&cd2);
	cout << "Dupa adaugare:" << endl;
	b1.afisare();
	Biblioteca b2 = b1;
	Biblioteca b3(vectorCarti, 1);
	b3 = b1;
	cout << "Biblioteca copiata:" << endl;
	b2.afisare();
	cout << "===== BIBLIOTECA PREMIUM =====" << endl;
	BibliotecaPremium bp(vectorCarti, 3, 100);
	bp += 50;
	bp.afisare();
	cout << "===== FRIEND CLASS =====" << endl;
	CompararePreturi::compara(c1, c2);
	cout << "===== ENUM =====" << endl;
	TipCarte tip = DIGITALA;
	if (tip == FIZICA)
		cout << "Cartea este fizica." << endl;
	else
		cout << "Cartea este digitala." << endl;
	Biblioteca::Statistici statistici(b1);
	cout << "Numar carti: " << statistici.getNumarCarti() << endl;
	cout << "Pret mediu: " << statistici.getPretMediu() << endl;
	cout << "===== UPCASTING =====" << endl;
	Carte* p = new CarteDigitala(
		"Programare", "Autor 5", 80, 700, "PDF"
	);
	p->afisare();
	p->descriere();
	cout << "===== DOWNCASTING =====" << endl;
	CarteDigitala* pd = dynamic_cast<CarteDigitala*>(p);
	if (pd != nullptr) {
		cout << "Downcasting realizat cu succes!" << endl;

		cout << "Dimensiune <= 800 MB? "
			<< (*pd)(800) << endl;

		pd->descriere();
	}
	cout << "===== CONTOR =====" << endl;
	cout << "Numar obiecte Carte create: "
		<< Carte::getContor() << endl;
	delete p;
	return 0;
}
