#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <stdexcept>
#include <cstdio>
using namespace std;

class Angajat {
private:
	int id;
	string nume;
	string prenume;
	char* departament;
	int varsta;
	int vechime;
	float salariu;
	bool esteManager;
	int nrProiecte;
	float* bonusuri;
public:
	Angajat() {
		this->id = 10;
		this->nume = "Popescu";
		this->prenume = "Emilian-Aurel";
		this->departament = new char[strlen("Departamentul civil") + 1];
		strcpy(this->departament, "Departamentul civil");
		this->varsta = 50;
		this->vechime = 22;
		this->salariu = 8500;
		this->esteManager = false;
		this->nrProiecte = 4;
		this->bonusuri = new float[4];
		this->bonusuri[0] = 3400;
		this->bonusuri[1] = 2000;
		this->bonusuri[2] = 5000;
		this->bonusuri[3] = 600;
	}
	Angajat(int id1, const string& nume1, const string& prenume1, const char* departament1, int varsta1, int vechime1, float salariu1, bool esteManager1, int nrProiecte1, float* bonusuri1) {
		this->id = (id1 > 0) ? id1 : 0;
		this->nume = nume1;
		this->prenume = prenume1;
		if (departament1 != nullptr) {
			this->departament = new char[strlen(departament1) + 1];
			strcpy(this->departament, departament1);
		}
		else {
			this->departament = new char[strlen("Departament necunoscut") + 1];
			strcpy(this->departament, "Departament necunoscut");
		}
		this->varsta = (varsta1 > 0) ? varsta1 : 0;
		this->vechime = (vechime1 > 0) ? vechime1 : 0;
		this->salariu = (salariu1 > 0) ? salariu1 : 0;
		this->esteManager = esteManager1;
		this->nrProiecte = (nrProiecte1 > 0 && bonusuri1 != nullptr) ? nrProiecte1 : 0;
		this->bonusuri = (this->nrProiecte > 0) ? new float[this->nrProiecte] : nullptr;
		if (this->bonusuri != nullptr)
			for (int i = 0; i < this->nrProiecte; i++)
				if (bonusuri1[i] > 0)
					this->bonusuri[i] = bonusuri1[i];
				else
					this->bonusuri[i] = 0;
	}
	Angajat(const Angajat& ang) {
		this->id = ang.id;
		this->nume = ang.nume;
		this->prenume = ang.prenume;
		this->departament = new char[strlen(ang.departament) + 1];
		strcpy(this->departament, ang.departament);
		this->varsta = ang.varsta;
		this->vechime = ang.vechime;
		this->salariu = ang.salariu;
		this->esteManager = ang.esteManager;
		this->nrProiecte = ang.nrProiecte;
		this->bonusuri = (this->nrProiecte > 0) ? new float[this->nrProiecte] : nullptr;
		if (this->bonusuri != nullptr)
			for (int i = 0; i < this->nrProiecte; i++)
				this->bonusuri[i] = ang.bonusuri[i];
	}
	~Angajat() {
		delete[] this->departament;
		delete[] this->bonusuri;
	}
	Angajat& operator=(const Angajat& ang) {
		if (this != &ang) {
			this->id = (ang.id > 0) ? ang.id : 0;
			this->nume = ang.nume;
			this->prenume = ang.prenume;
			char* copieDep = new char[strlen(ang.departament) + 1];
			strcpy(copieDep, ang.departament);
			delete[] this->departament;
			this->departament = copieDep;
			this->varsta = (ang.varsta > 0) ? ang.varsta : 0;
			this->vechime = (ang.vechime > 0) ? ang.vechime : 0;
			this->salariu = (ang.salariu > 0) ? ang.salariu : 0;
			this->esteManager = (ang.esteManager > 0) ? ang.esteManager : 0;
			this->nrProiecte = (ang.nrProiecte > 0 && ang.bonusuri != nullptr) ? ang.nrProiecte : 0;
			float* copieBons = (ang.nrProiecte > 0) ? new float[ang.nrProiecte] : nullptr;
			if (ang.bonusuri != nullptr)
				for (int i = 0; i < this->nrProiecte; i++)
					if (ang.bonusuri[i] > 0)
						copieBons[i] = ang.bonusuri[i];
					else
						copieBons[i] = 0;
			delete[] this->bonusuri;
			this->bonusuri = copieBons;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Angajat& ang) {
		out << ang.id << endl;
		out << ang.nume << endl;
		out << ang.prenume << endl;
		out << ang.departament << endl;
		out << ang.varsta << endl;
		out << ang.vechime << endl;
		out << ang.salariu << endl;
		out << ang.esteManager << endl;
		out << ang.nrProiecte << endl;
		if (ang.nrProiecte > 0)
			for (int i = 0; i < ang.nrProiecte; i++)
				out << ang.bonusuri[i] << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Angajat& ang) {
		int id1;
		in >> id1;
		ang.id = (id1 > 0) ? id1 : 0;
		string nume1;
		in.get();
		getline(in, nume1);
		ang.nume = nume1;
		string prenume1;
		getline(in, prenume1);
		ang.prenume = prenume1;
		string departament1;
		getline(in, departament1);
		char* copie;
		if (departament1 != "") {
			copie = new char[departament1.size() + 1];
			strcpy(copie, departament1.c_str());
		}
		else {
			copie = new char[strlen("Necunoscut") + 1];
			strcpy(copie, "Necunoscut");
		}
		delete[] ang.departament;
		ang.departament = copie;
		int varsta1;
		in >> varsta1;
		ang.varsta = (varsta1 > 0) ? varsta1 : 0;
		int vechime1;
		in >> vechime1;
		ang.vechime = (vechime1 > 0) ? vechime1 : 0;
		float salariu1;
		in >> salariu1;
		ang.salariu = (salariu1 > 0) ? salariu1 : 0;
		bool esteManager1;
		in >> esteManager1;
		ang.esteManager = esteManager1;
		int nrProiecte1;
		in >> nrProiecte1;
		ang.nrProiecte = (nrProiecte1 > 0) ? nrProiecte1 : 0;
		float* bonbon = (ang.nrProiecte > 0) ? new float[ang.nrProiecte] : nullptr;
		if (bonbon != nullptr)
		    for (int i = 0; i < ang.nrProiecte; i++) {
			   in >> bonbon[i];
		}
		delete[] ang.bonusuri;
		ang.bonusuri = bonbon;
		return in;
	}
	bool operator==(const Angajat& ang) const {
		if (this->id != ang.id)
			return 0;
		if (this->nume != ang.nume)
			return 0;
		if (this->prenume != ang.prenume)
			return 0;
		if (strcmp(this->departament, ang.departament) != 0)
			return 0;
		if (this->varsta != ang.varsta)
			return 0;
		if (this->vechime != ang.vechime)
			return 0;
		if (this->salariu != ang.salariu)
			return 0;
		if (this->esteManager != ang.esteManager)
			return 0;
		if (this->nrProiecte != ang.nrProiecte)
			return 0;
		for (int i = 0; i < this->nrProiecte; i++)
			if (this->bonusuri[i] != ang.bonusuri[i])
				return 0;
		return 1;
	}
	Angajat& operator+(float valoare) {
		if (valoare > 0)
			this->salariu += valoare;
		return *this;
	}
	float operator[](int index) {
		if (index >= 0 && index < this->nrProiecte)
			return this->bonusuri[index];
		throw out_of_range("Index invalid!");
	}
	operator float() const{
		return this->salariu;
	}
	void setId(int id1) {
		this->id = (id1 > 0) ? id1 : 0;
	}
	void setNume(const string& nume1) {
		this->nume = nume1;
	}
	void setPrenume(const string& prenume1) {
		this->prenume = prenume1;
	}
	void setDepartament(const char* departament1) {
		char* copie;
		if (departament1 != nullptr) {
			copie = new char[strlen(departament1) + 1];
			strcpy(copie, departament1);
		}
		else {
			copie = new char[strlen("Necunoscut") + 1];
			strcpy(copie, "Necunoscut");
		}
		delete[] this->departament;
		this->departament = copie;
	}
	void setVarsta(int varsta1) {
		this->varsta = (varsta1 > 0) ? varsta1 : 0;
	}
	void setVechime(int vechime1) {
		this->vechime = (vechime1 > 0) ? vechime1 : 0;
	}
	void setSalariu(float salariu1) {
		this->salariu = (salariu1 > 0) ? salariu1 : 0;
	}
	void setEsteManager(bool esteManager1) {
		this->esteManager = esteManager1;
	}
	void setNrProiecte(int nrProiecte1) {
		this->nrProiecte = (nrProiecte1 > 0) ? nrProiecte1 : 0;
	}
	void setBonusuri(float* bonusuri1) {
		float* copie = (this->nrProiecte > 0 && bonusuri1 != nullptr) ? new float[this->nrProiecte] : nullptr;
		if (copie != nullptr)
			for (int i = 0; i < this->nrProiecte; i++)
				if (bonusuri1[i] > 0)
					copie[i] = bonusuri1[i];
				else
					copie[i] = 0;
		delete[] this->bonusuri;
		this->bonusuri = copie;
	}
	int getId() const {
		return this->id;
	}
	const string getNume() const {
		return this->nume;
	}
	const string getPrenume() const {
		return this->prenume;
	}
	const char* getDepartament() const {
		return this->departament;
	}
	int getVarsta() const {
		return this->varsta;
	}
	int getVechime() const {
		return this->vechime;
	}
	float getSalariu() const {
		return this->salariu;
	}
	bool getEsteManager() const {
		return this->esteManager;
	}
	int getNrProiecte() const {
		return this->nrProiecte;
	}
	float* getBonusuri() const {
		return this->bonusuri;
	}
	float calculeazaBonusTotal() const {
		float suma = 0;
		if (this->nrProiecte > 0 && this->bonusuri != nullptr)
			for (int i = 0; i < this->nrProiecte; i++)
				suma += this->bonusuri[i];
		return suma;
	}
	float calculeazaSalariuTotal() const {
		return this->salariu + calculeazaBonusTotal();
	}
	bool esteSenior() const {
		if (this->vechime > 5)
			return true;
		return false;
	}
	void afiseazaProiecte() const {
		cout << "Nr. proiecte: " << this->nrProiecte << endl;
		cout << "Bonusuri: ";
		for (int i = 0; i < this->nrProiecte; i++)
			cout << this->bonusuri[i] << " ";
		cout << endl;
	}
	void salveazaInFisierText() const {
		ofstream scriere("angajati.txt");
		if (scriere.is_open())
		   scriere << *this;
		scriere.close();
	}
	void citesteDinFisierText() {
		ifstream citire("angajati.txt");
		if (citire.is_open())
	 	   citire >> *this;
		citire.close();
	}
	int numaraAngajatiFisierText() const {
		int numar = 0;
		ifstream numarare("angajati.txt");
		Angajat ang;
		while (numarare >> ang) {
			numar++;
		}
		numarare.close();
		return numar;
	}
	void afiseazaAngajatiText() const {
		ifstream afisare("angajati.txt");
		Angajat ang;
		while (afisare >> ang)
			cout << ang << endl;
		afisare.close();
	}
	void cautaAngajatDupaNume(const string& numeCautat) const {
		ifstream fisier("angajati.txt");
		Angajat ang;
		bool ok = 0;
		if (fisier.is_open()) {
			while (fisier >> ang)
				if (ang.nume == numeCautat) {
					ok = 1;
					cout << ang.nume << endl;
				}
			if (ok == 0)
				cout << "Nu exista niciun agent cu numele cautat" << endl;
		}
		else
			cout << "Fisierul nu s-a putut deschide!";
		fisier.close();
	}
	void afiseazaAngajatiCuSalariulPeste(float salariuMinim) const {
		ifstream metoda("angajati.txt");
		Angajat ang;
		bool ok = 0;
		if (metoda.is_open()) {
			while (metoda >> ang)
				if (ang.salariu > salariuMinim) {
					ok = 1;
					cout << ang << endl;
				}
			if (ok == 0)
				cout << "Nu exista niciun agent cu salariul mai mare decat salariul minim" << endl;
		}
		else
			cout << "Fisierul nu s-a putut deschide!";
		metoda.close();
	}
	float calculeazaSalariuMediuFisierText() const {
		ifstream texte("angajati.txt");
		Angajat ang;
		float media = 0;
		int numar = 0;
		if (texte.is_open()) {
			while (texte >> ang) {
				media += ang.salariu;
				numar++;
			}
		}
		else
			throw out_of_range("Fisierul nu s-a putut deschide");
		texte.close();
		if (numar)
			return media / numar;
		else
			throw out_of_range("Nu exista angajati in fisier");
	}
};

int main() {
	float b1[] = { 1000, 2000, 500 };
	float b2[] = { 1500, 700 };
	float b3[] = { 3000, 1200, 800 };
	Angajat a1(1, "Popescu", "Andrei", "IT", 25, 3, 5000, false, 3, b1);
	Angajat a2(2, "Ionescu", "Maria", "HR", 30, 7, 6500, true, 2, b2);
	Angajat a3(3, "Georgescu", "Alex", "Cybersecurity", 28, 5, 8000, false, 3, b3);
	ofstream scriere("angajati.txt");
	if (scriere.is_open()) {
		scriere << a1;
		scriere << a2;
		scriere << a3;
	}
	scriere.close();
	cout << "Angajati initiali:" << endl;
	a1.afiseazaAngajatiText();
	cout << "\nAngajati dupa stergere:" << endl;
	a1.afiseazaAngajatiText();
	return 0;
}
