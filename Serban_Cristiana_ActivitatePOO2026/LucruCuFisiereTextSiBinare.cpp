#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <stdexcept>
#include <fstream>
#include <cstdio>
#include <vector>
#include <sstream>
using namespace std;

class Comanda {
private:
	int id;
	string numeClient;
	char* produs;
	int cantitate;
	float pretUnitar;
	bool esteAchitata;
	int nrIngrediente;
	float* cantitatiIngrediente;
public:
	Comanda() {
		this->id = 100;
		this->numeClient = "Popescu Gheorghe";
		this->produs = new char[strlen("Masa de bucatarie") + 1];
		strcpy(this->produs, "Masa de bucatarie");
		this->cantitate = 2;
		this->pretUnitar = 1000;
		this->esteAchitata = false;
		this->nrIngrediente = 3;
		this->cantitatiIngrediente = new float[3];
		this->cantitatiIngrediente[0] = 30;
		this->cantitatiIngrediente[1] = 40;
		this->cantitatiIngrediente[2] = 50;
	}
	Comanda(int i, const string& n, const char* p, int c, float pu, bool ea, int nr, const float* ci) {
		this->id = (i > 0) ? i : 0;
		this->numeClient = n;
		if (p != nullptr) {
			this->produs = new char[strlen(p) + 1];
			strcpy(this->produs, p);
		}
		else {
			this->produs = new char[strlen("Necunoscut") + 1];
			strcpy(this->produs, "Necunoscut");
		}
		this->cantitate = (c > 0) ? c : 0;
		this->pretUnitar = (pu > 0) ? pu : 0;
		this->esteAchitata = ea;
		this->nrIngrediente = (nr > 0 && ci != nullptr) ? nr : 0;
		this->cantitatiIngrediente = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
		if (this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				if (ci[i] > 0)
					this->cantitatiIngrediente[i] = ci[i];
				else
					this->cantitatiIngrediente[i] = 0;
	}
	Comanda(const Comanda& com) {
		this->id = com.id;
		this->numeClient = com.numeClient;
		this->produs = new char[strlen(com.produs) + 1];
		strcpy(this->produs, com.produs);
		this->cantitate = com.cantitate;
		this->pretUnitar = com.pretUnitar;
		this->esteAchitata = com.esteAchitata;
		this->nrIngrediente = com.nrIngrediente;
		this->cantitatiIngrediente = new float[this->nrIngrediente];
		for (int i = 0; i < this->nrIngrediente; i++)
			this->cantitatiIngrediente[i] = com.cantitatiIngrediente[i];
	}
	virtual ~Comanda() {
		delete[] this->produs;
		delete[] this->cantitatiIngrediente;
	}
	friend ostream& operator<<(ostream& out, const Comanda& com) {
		out << com.id << endl;
		out << com.numeClient << endl;
		out << com.produs << endl;
		out << com.cantitate << endl;
		out << com.pretUnitar << endl;
		out << com.esteAchitata << endl;
		out << com.nrIngrediente << endl;
		if (com.cantitatiIngrediente != nullptr)
			for (int i = 0; i < com.nrIngrediente; i++)
				out << com.cantitatiIngrediente[i] << " ";
		out << endl;
		return out;
	}
	friend istream& operator>>(istream& in, Comanda& com) {
		int id1;
		in >> id1;
		com.id = (id1 > 0) ? id1 : 0;
		in.get();
		string numeClient1;
		getline(in, numeClient1);
		com.numeClient = numeClient1;
		string produs1;
		getline(in, produs1);
		char* copieProdus = (produs1 != "") ? new char[produs1.size() + 1] : new char[strlen("Necunoscut") + 1];
		strcpy(copieProdus, produs1.c_str());
		delete[] com.produs;
		com.produs = copieProdus;
		int cantitate1;
		in >> cantitate1;
		com.cantitate = (cantitate1 > 0) ? cantitate1 : 0;
		float pu;
		in >> pu;
		com.pretUnitar = (pu > 0) ? pu : 0;
		bool esteAchitata1;
		in >> esteAchitata1;
		com.esteAchitata = esteAchitata1;
		int nr;
		in >> nr;
		com.nrIngrediente = (nr > 0) ? nr : 0;
		float* ci = (com.nrIngrediente > 0) ? new float[com.nrIngrediente] : nullptr;
		if (ci != nullptr)
		   for (int i = 0; i < com.nrIngrediente; i++) {
			  float x;
			  in >> x;
			  ci[i] = (x > 0) ? x : 0;
		}
		delete[] com.cantitatiIngrediente;
		com.cantitatiIngrediente = ci;
		return in;
	}
	void salveazaInFisier(const string& numeFisier) {
		ofstream salvare(numeFisier);
		if (salvare.is_open())
			salvare << *this;
		salvare.close();
	}
	void adaugaInFisierText(const string& numeFisier) {
		ofstream adaugare(numeFisier, ios::app);
		if (adaugare.is_open())
			adaugare << *this;
		adaugare.close();
	}
	void citesteDinFisierText(const string& numeFisier) {
		ifstream citire(numeFisier);
		Comanda c;
		if (citire.is_open())
		   while (citire >> c) {
			   cout << c;
		}
		citire.close();
	}
	int numaraComenziFisierText(const string& numeFisier) {
		ifstream numarare(numeFisier);
		Comanda x;
		int numar = 0;
		if (numarare.is_open())
		   while (numarare >> x) {
			  numar++;
		}
		numarare.close();
		return numar;
	}
	bool cautaComandaDupaID(const string& numeFisier, int idCautat) {
		ifstream cautare(numeFisier);
		Comanda com;
		if (cautare.is_open())
		   while (cautare >> com)
			   if (com.id == idCautat) {
				  cautare.close();
				  cout << com;
				  return true;
			}
		cautare.close();
		return false;
	}
	float calculeazaValoareTotalaComenzi(const string& numeFisier) {
		ifstream calcul(numeFisier);
		Comanda c1;
		float valoare = 0;
		if (calcul.is_open())
			while (calcul >> c1)
				valoare += c1.cantitate * c1.pretUnitar;
		calcul.close();
		return valoare;
	}
	void stergeComandaDupaId(const string& numeFisier, int idSters) {
		ifstream citire(numeFisier);
		ofstream temporar("temp.txt");
		if (!citire.is_open() || !temporar.is_open()) {
            cout << "Eroare la deschiderea fisierelor! " << endl;
			return;
		}
		Comanda c;
		bool gasit = false;
		while (citire >> c)
			if (c.id == idSters)
				gasit = true;
			else
				temporar << c;
		citire.close();
		temporar.close();
		if (gasit) {
			remove(numeFisier.c_str());
			rename("temp.txt", numeFisier.c_str());
			cout << "Comanda a fost stearsa!" << endl;
		}
		else {
			remove("temp.txt");
			cout << "Comanda nu a fost gasita!" << endl;
		}
 	}
	void modificaCantitateComanda(const string& numeFisier, int idCautat, int cantitateNoua) {
		if (cantitateNoua <= 0) {
			cout << "Cantitatea este invalida!" << endl;
			return;
		}
		ifstream citire(numeFisier);
		ofstream temporar("temp.txt");
		if (!citire.is_open() || !temporar.is_open()) {
			cout << "Eroare la deschiderea fisierelor!" << endl;
			return;
		}
		Comanda comanda;
		bool gasit = false;
		while (citire >> comanda)
			if (comanda.id == idCautat) {
				gasit = true;
				comanda.cantitate = cantitateNoua;
				temporar << comanda;
			}
			else
				temporar << comanda;
		citire.close();
		temporar.close();
		if (gasit) {
			remove(numeFisier.c_str());
			rename("temp.txt", numeFisier.c_str());
			cout << "Cantitatea a fost modificata cu succes!" << endl;
		}
		else {
			remove("temp.txt");
			cout << "Comanda cu id-ul cautat nu a fost gasita!" << endl;
		}
	}
	void scriereInFisierBinar(fstream& fisier) {
		fisier.write((char*)&this->id, sizeof(int));
		int lungime1 = this->numeClient.size();
		fisier.write((char*)&lungime1, sizeof(int));
		for (int i = 0; i < lungime1; i++)
			fisier.write((char*)&this->numeClient[i], sizeof(char));
		int lungime2 = strlen(this->produs);
		fisier.write((char*)&lungime2, sizeof(int));
		for (int i = 0; i < lungime2; i++)
			fisier.write((char*)&this->produs[i], sizeof(char));
		fisier.write((char*)&this->cantitate, sizeof(int));
		fisier.write((char*)&this->pretUnitar, sizeof(float));
		fisier.write((char*)&this->esteAchitata, sizeof(bool));
		fisier.write((char*)&this->nrIngrediente, sizeof(int));
		if (this->cantitatiIngrediente != nullptr)
		   for (int i = 0; i < this->nrIngrediente; i++)
			  fisier.write((char*)&this->cantitatiIngrediente[i], sizeof(float));
	}
	void citireDinFisierBinar(fstream& fisier) {
		fisier.read((char*)&this->id, sizeof(int));
		int lungime1;
		fisier.read((char*)&lungime1, sizeof(int));
		this->numeClient.resize(lungime1);
		for (int i = 0; i < lungime1; i++)
			fisier.read((char*)&this->numeClient[i], sizeof(char));
		int lungime2;
		fisier.read((char*)&lungime2, sizeof(int));
		if (this->produs != nullptr)
			delete[] this->produs;
		this->produs = new char[lungime2 + 1];
		for (int i = 0; i < lungime2; i++)
			fisier.read((char*)&this->produs[i], sizeof(char));
		this->produs[lungime2] = '\0';
		fisier.read((char*)&this->cantitate, sizeof(int));
		fisier.read((char*)&this->pretUnitar, sizeof(float));
		fisier.read((char*)&this->esteAchitata, sizeof(bool));
		fisier.read((char*)&this->nrIngrediente, sizeof(int));
		if (this->cantitatiIngrediente != nullptr)
			delete[] this->cantitatiIngrediente;
		this->cantitatiIngrediente = (this->nrIngrediente > 0) ? new float[this->nrIngrediente] : nullptr;
		if (this->cantitatiIngrediente != nullptr)
			for (int i = 0; i < this->nrIngrediente; i++)
				fisier.read((char*)&this->cantitatiIngrediente[i], sizeof(float));
	}
	void adaugaInFisierBinar(const string& numeFisier) {
		fstream fisier(numeFisier, ios::out | ios::binary | ios::app);
		if (fisier.is_open()) {
			scriereInFisierBinar(fisier);
			fisier.close();
		}
	}
	int numarComenziFisierBinar(const string& numeFisier) const {
		fstream fisier(numeFisier, ios::in | ios::binary);
		int numar = 0;
		if (fisier.is_open())
			while (fisier.peek() != EOF) {
				Comanda comanda;
				comanda.citireDinFisierBinar(fisier);
				numar++;
			}
		fisier.close();
		return numar;
	}
	void afiseazaComenziFisierBinar(const string& numeFisier) const {
		fstream fisier(numeFisier, ios::in | ios::binary);
		if (fisier.is_open())
			while (fisier.peek() != EOF) {
				Comanda comanda;
				comanda.citireDinFisierBinar(fisier);
				cout << comanda;
			}
		fisier.close();
	}
	bool cautComandaDupaIDBinar(const string& numeFisier, int idCautat) const {
		fstream fisier(numeFisier, ios::in | ios::binary);
		bool gasita = false;
		if (fisier.is_open())
			while (fisier.peek() != EOF) {
				Comanda comanda;
				comanda.citireDinFisierBinar(fisier);
				if (comanda.id == idCautat) {
					gasita = true;
					cout << comanda << endl;
					fisier.close();
					return true;
				}
			}
		cout << "Comanda nu a fost gasita!" << endl;
		fisier.close();
		return gasita;
	}
	void modificaPretComandBinar(const string& numeFisier, int idCautat, float pretNou) {
		fstream fisier(numeFisier, ios::in | ios::out | ios::binary);
		bool gasita = false;
		if (fisier.is_open())
			while (fisier.peek() != EOF) {
				Comanda comanda;
				comanda.citireDinFisierBinar(fisier);
				if (comanda.id == idCautat) {
					gasita = true;
					streampos pozitiePret = fisier.tellg() - streamoff(sizeof(float));
					fisier.seekp(pozitiePret);
					fisier.write((char*)&pretNou, sizeof(float));
					break;
				}
			}
		fisier.close();
		if (gasita)
			cout << "Pretul a fost modificat!" << endl;
		else
			cout << "Comanda nu a fost gasita!" << endl;
	}
};


void main() {
	float ingrediente1[] = { 10, 20, 30 };
	float ingrediente2[] = { 15, 25 };
	float ingrediente3[] = { 5, 10, 15, 20 };
	float ingrediente4[] = { 40, 50 };
	Comanda c1(101, "Cristiana Popescu", "Laptop", 2, 3500, true, 3, ingrediente1);
	Comanda c2(102, "Andrei Ionescu", "Telefon", 1, 2000, false, 2, ingrediente2);
	Comanda c3(103, "Maria Georgescu", "Tableta", 3, 1500, true, 4, ingrediente3);
	Comanda c4(104, "Alex Marin", "Monitor", 2, 1200, false, 2, ingrediente4);
	c1.salveazaInFisier("comenzi.txt");
	c2.adaugaInFisierText("comenzi.txt");
	c3.adaugaInFisierText("comenzi.txt");
	c4.adaugaInFisierText("comenzi.txt");
	cout << "\nToate comenzile:\n";
	c1.citesteDinFisierText("comenzi.txt");
	cout << "\nNumar comenzi: ";
	cout << c1.numaraComenziFisierText("comenzi.txt") << endl;
	cout << "\nCautare comanda cu ID 102:\n";
	cout << "\nValoare totala comenzi: ";
	cout << c1.calculeazaValoareTotalaComenzi("comenzi.txt") << endl;
	cout << "\nModificare cantitate pentru ID 103:\n";
	c1.modificaCantitateComanda("comenzi.txt", 103, 5);
	cout << "\nStergere comanda cu ID 102:\n";
	c1.stergeComandaDupaId("comenzi.txt", 102);
	cout << "\nComenzi dupa modificare si stergere:\n";
	c1.citesteDinFisierText("comenzi.txt");
	fstream fisier("comenzi.bin", ios::out | ios::binary | ios::trunc);
	if (fisier.is_open()) {
		c1.scriereInFisierBinar(fisier);
		c2.scriereInFisierBinar(fisier);
		fisier.close();
	}
	c3.adaugaInFisierBinar("comenzi.bin");
	c4.adaugaInFisierBinar("comenzi.bin");
	cout << "\nNumar comenzi binare: ";
	cout << "\nToate comenzile din fisierul binar:\n";
	c1.afiseazaComenziFisierBinar("comenzi.bin");
	cout << "\nCautare comanda binara cu ID 103:\n";
	c1.cautComandaDupaIDBinar("comenzi.bin", 103);
}
