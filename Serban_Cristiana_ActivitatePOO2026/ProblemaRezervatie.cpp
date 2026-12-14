#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <stdexcept>
using namespace std;

class Rezervatie {
private:
	const int id;
	static int contor;
	char* denumire;
	float suprafata;
	int nrSpecii;
	int* populatii;
public:
	Rezervatie() : id(contor++){
		this->denumire = new char[strlen("Necunoscuta") + 1];
		strcpy(this->denumire, "Necunoscuta");
		this->suprafata = 0;
		this->nrSpecii = 0;
		this->populatii = nullptr;
	}
	Rezervatie(const int id1, const char* denumireNoua, int nrSpecii1) : id(id1){
		contor++;
		if (denumireNoua != nullptr) {
			this->denumire = new char[strlen(denumireNoua) + 1];
			strcpy(this->denumire, denumireNoua);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->suprafata = 0;
		this->nrSpecii = (nrSpecii1 > 0) ? nrSpecii1 : 0;
		this->populatii = (this->nrSpecii > 0) ? new int[this->nrSpecii] : nullptr;
		if (this->populatii != nullptr)
			for (int i = 0; i < this->nrSpecii; i++)
				this->populatii[i] = 0;
	}
	Rezervatie(const Rezervatie& r) : id(contor++) {
		if (r.denumire != nullptr) {
			this->denumire = new char[strlen(r.denumire) + 1];
			strcpy(this->denumire, r.denumire);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->suprafata = r.suprafata;
		this->nrSpecii = (r.nrSpecii > 0 && r.populatii != nullptr) ? r.nrSpecii : 0;
		this->populatii = (this->nrSpecii > 0) ? new int[this->nrSpecii] : nullptr;
		if (this->populatii != nullptr)
			for (int i = 0; i < this->nrSpecii; i++)
				this->populatii[i] = r.populatii[i];
	}
	~Rezervatie() {
		delete[] this->denumire;
		delete[] this->populatii;
	}
	const float getSuprafata() const {
		return this->suprafata;
	}
	void setSuprafata(float valoare) {
		if (valoare > 0)
			this->suprafata = valoare;
		else
			throw invalid_argument("Suprafata invalida");
	}
	Rezervatie& operator=(const Rezervatie& r) {
		if (this != &r) {
			char* copieDenumire;
			if (r.denumire != nullptr) {
				copieDenumire = new char[strlen(r.denumire) + 1];
				strcpy(copieDenumire, r.denumire);
			}
			else {
				copieDenumire = new char[strlen("Necunoscuta") + 1];
				strcpy(copieDenumire, "Necunoscuta");
			}
			delete[] this->denumire;
			this->denumire = copieDenumire;
			this->suprafata = r.suprafata;
			this->nrSpecii = (r.nrSpecii > 0 && r.populatii != nullptr) ? r.nrSpecii : 0;
			int* copiePopulatii = (this->nrSpecii > 0) ? new int[this->nrSpecii] : nullptr;
			if (copiePopulatii != nullptr) {
				for (int i = 0; i < this->nrSpecii; i++)
					copiePopulatii[i] = r.populatii[i];
			}
			delete[] this->populatii;
			this->populatii = copiePopulatii;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Rezervatie& r) {
		out << r.id << endl;
		out << r.contor << endl;
		out << r.denumire << endl;
		out << r.suprafata << endl;
		out << r.nrSpecii << endl;
		if (r.populatii != nullptr)
			for (int i = 0; i < r.nrSpecii; i++)
				out << r.populatii[i] << endl;
		else
			out << "Vector gol" << endl;
		out << endl;
		return out;
	}
	int& operator[](int index) {
		if (index >= 0 && index < this->nrSpecii)
			return this->populatii[index];
		else
			throw out_of_range("Index invalid");
	}
	int calculeazaTotalExemplare() const {
		int suma = 0;
		if (this->populatii != nullptr && this->nrSpecii > 0)
			for (int i = 0; i < this->nrSpecii; i++)
				suma += this->populatii[i];
		return suma;
	}
	void scriereInFisierBinar(fstream& fisier) {
		if (fisier.is_open()) {
			int lungimeD = strlen(this->denumire);
			fisier.write((char*)&lungimeD, sizeof(int));
			for (int i = 0; i < lungimeD; i++)
				fisier.write((char*)&this->denumire[i], sizeof(char));
			fisier.write((char*)&this->suprafata, sizeof(float));
			fisier.write((char*)&this->nrSpecii, sizeof(int));
			for (int i = 0; i < this->nrSpecii; i++)
				fisier.write((char*)&this->populatii[i], sizeof(int));
		}
	}
	void citireDinFisierBinar(fstream& f) {
		if (f.is_open()) {
			int lungimeD;
			f.read((char*)&lungimeD, sizeof(int));
			if (!f || lungimeD < 0)
				return;
			char* denumireNoua = new char[lungimeD + 1];
			for (int i = 0; i < lungimeD; i++)
				f.read((char*)&denumireNoua[i], sizeof(char));
			if (!f) {
				delete[] denumireNoua;
				return;
			}
			denumireNoua[lungimeD] = '\0';
			float suprafataNoua;
			f.read((char*)&suprafataNoua, sizeof(float));
			int nrSpeciiNoi;
			f.read((char*)&nrSpeciiNoi, sizeof(int));
			if (!f || nrSpeciiNoi < 0) {
				delete[] denumireNoua;
				return;
			}
			int* populatiiNoi = (nrSpeciiNoi > 0) ? new int[nrSpeciiNoi] : nullptr;
			if (populatiiNoi != nullptr)
				for (int i = 0; i < nrSpeciiNoi; i++)
					f.read((char*)&populatiiNoi[i], sizeof(int));
			if (!f) {
				delete[] denumireNoua;
				delete[] populatiiNoi;
				return;
			}
			delete[] this->denumire;
			delete[] this->populatii;
			this->denumire = denumireNoua;
			this->suprafata = suprafataNoua;
			this->nrSpecii =  nrSpeciiNoi;
			this->populatii = populatiiNoi;
		}
	}
};

int Rezervatie::contor = 0;

int main() {
	Rezervatie r0;
	Rezervatie r1(1, "Rezervatia1", 3);
	Rezervatie r2(r0);
	cout << r0.getSuprafata();
	r0.setSuprafata(20);
	Rezervatie r3 = r1;
	cout << r1;
	r1[1] = 10;
	r1[0] = 20;
	cout << r1.calculeazaTotalExemplare();
	fstream fisier("rezervatii.bin", ios::binary | ios::out);
	if (fisier.is_open()) {
		r1.scriereInFisierBinar(fisier);
		fisier.close();
	}
	Rezervatie r4(99, "Rezervatie finala", 2);
	fstream fis("rezervatii.bin", ios::binary | ios::in);
	if (fis.is_open()) {
		r4.citireDinFisierBinar(fis);
		fis.close();
	}
	cout << r4;
}
