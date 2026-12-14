#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <stdexcept>
using namespace std;

class Hotel {
private: 
	const int id;
	static int contor;
	char* denumire;
	string oras;
	int nrCamere;
	float* preturiCamere;
public:
	Hotel() : id(contor++) {
		this->denumire = new char[strlen("Hotel Magic") + 1];
		strcpy(this->denumire, "Hotel Magic");
		this->oras = "Sibiu";
		this->nrCamere = 3;
		this->preturiCamere = new float[3];
		this->preturiCamere[0] = 350;
		this->preturiCamere[1] = 400;
		this->preturiCamere[2] = 500;
	}
	Hotel(const int id1, const char* denumire1, const string& oras1, int nrCamere1) : id(id1) {
		contor++;
		if (denumire1 != nullptr) {
			this->denumire = new char[strlen(denumire1) + 1];
			strcpy(this->denumire, denumire1);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->oras = oras1;
		this->nrCamere = (nrCamere1 > 0) ? nrCamere1 : 0;
		this->preturiCamere = (this->nrCamere > 0) ? new float[this->nrCamere] : nullptr;
		if (this->preturiCamere != nullptr)
			for (int i = 0; i < this->nrCamere; i++)
				this->preturiCamere[i] = 0;
	}
	Hotel(const Hotel& hotel) : id(hotel.id) {
		if (hotel.denumire != nullptr) {
			this->denumire = new char[strlen(hotel.denumire) + 1];
			strcpy(this->denumire, hotel.denumire);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->oras = hotel.oras;
		this->nrCamere = (hotel.nrCamere > 0 && hotel.preturiCamere) ? hotel.nrCamere : 0;
		this->preturiCamere = (this->nrCamere > 0) ? new float[this->nrCamere] : nullptr;
		if (this->preturiCamere != nullptr)
			for (int i = 0; i < this->nrCamere; i++)
				this->preturiCamere[i] = hotel.preturiCamere[i];
	}
	~Hotel() {
		delete[] this->denumire;
		delete[] this->preturiCamere;
	}
	int getNrCamere() const {
		return this->nrCamere;
	}
	string getOras() const {
		return this->oras;
	}
	void setOras(const string& valoare) {
		if (valoare != "")
			this->oras = valoare;
		else
			throw invalid_argument("Sirul primit ca parametru este gol");
	}
	Hotel& operator=(const Hotel& hotel) {
		if (this != &hotel) {
			char* copieD;
			if (hotel.denumire != nullptr) {
				copieD = new char[strlen(hotel.denumire) + 1];
				strcpy(copieD, hotel.denumire);
			}
			else {
				copieD = new char[strlen("Necunoscuta") + 1];
				strcpy(copieD, "Necunoscuta");
			}
			delete[] this->denumire;
			this->denumire = copieD;
			this->oras = hotel.oras;
			this->nrCamere = (hotel.nrCamere > 0 && hotel.preturiCamere != nullptr) ? hotel.nrCamere : 0;
			float* copieP = (this->nrCamere > 0) ? new float[this->nrCamere] : nullptr;
			if (copieP != nullptr)
				for (int i = 0; i < this->nrCamere; i++)
					copieP[i] = hotel.preturiCamere[i];
			delete[] this->preturiCamere;
			this->preturiCamere = copieP;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& out, const Hotel& hotel) {
		out << hotel.id << endl;
		out << hotel.denumire << endl;
		out << hotel.oras << endl;
		out << hotel.nrCamere << endl;
		if (hotel.preturiCamere != nullptr)
			for (int i = 0; i < hotel.nrCamere; i++)
				out << hotel.preturiCamere[i] << endl;
		else
			out << "Vectorul este gol" << endl;
		out << endl;
		return out;
	}
	int operator()(float numar) const {
		int nr = 0;
		if (numar > 0 && this->nrCamere > 0 && this->preturiCamere != nullptr)
			for (int i = 0; i < this->nrCamere; i++)
				if (this->preturiCamere[i] <= numar)
					nr++;
		return nr;
	}
	float calculeazaPretMediu() const {
		float media = 0;
		if (this->nrCamere > 0 && this->preturiCamere != nullptr)
			for (int i = 0; i < this->nrCamere; i++)
				media += this->preturiCamere[i];
		if (this->nrCamere > 0)
			return media / this->nrCamere;
		else
			return 0;
	}
	void modificaPretCamera(int index, float pret) {
		if (index >= 0 && index < this->nrCamere && this->nrCamere > 0 && this->preturiCamere != nullptr && pret >= 0)
			this->preturiCamere[index] = pret;
		else
			throw invalid_argument("Index sau pret invalid");
	}
	void scriereInFisierBinar(fstream& fisier) {
		if (fisier.is_open()) {
			int lungimeD = strlen(this->denumire);
			fisier.write((char*)&lungimeD, sizeof(int));
			for (int i = 0; i < lungimeD; i++)
				fisier.write((char*)&this->denumire[i], sizeof(char));
			int lungimeS = this->oras.size();
			fisier.write((char*)&lungimeS, sizeof(int));
			for (int i = 0; i < lungimeS; i++)
				fisier.write((char*)&this->oras[i], sizeof(char));
			fisier.write((char*)&this->nrCamere, sizeof(int));
			for (int i = 0; i < this->nrCamere; i++)
				fisier.write((char*)&this->preturiCamere[i], sizeof(float));
		}
	}
	void citireDinFisierBinar(fstream& fisier) {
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
			int lungimeS;
			fisier.read((char*)&lungimeS, sizeof(int));
			if (!fisier || lungimeS < 0) {
				delete[] copieD;
				return;
			}
			string copieS;
			copieS.resize(lungimeS);
			for (int i = 0; i < lungimeS; i++)
				fisier.read((char*)&copieS[i], sizeof(char));
			if (!fisier) {
				delete[]copieD;
				return;
			}
			int numar;
			fisier.read((char*)&numar, sizeof(int));
			if (!fisier || numar < 0) {
				delete[] copieD;
				return;
			}
			float* copieP = (numar > 0) ? new float[numar] : nullptr;
			if (copieP != nullptr)
			  for (int i = 0; i < numar; i++)
				fisier.read((char*)&copieP[i], sizeof(float));
			if (!fisier) {
				delete[] copieD;
				delete[] copieP;
				return;
			}
			delete[] this->denumire;
			delete[] this->preturiCamere;
			this->denumire = copieD;
			this->oras = copieS;
			this->nrCamere = numar;
			this->preturiCamere = copieP;
		}
	}
};

int Hotel::contor = 0;

int main() {
	Hotel h1;
	Hotel h2(101, "Grand Hotel", "Bucuresti", 3);
	Hotel h3(102, "Royal Inn", "Brasov", 4);
	Hotel h4(103, "Mountain View", "Sibiu", 2);
	Hotel h5(h4);
	cout << h4.getNrCamere() << endl;
	cout << h4.getOras() << endl;
	h4.setOras("Pitesti");
	cout << h4 << endl;
	Hotel h6 = h4;
	cout << h6 << endl;
	cout << h1(300) << endl;
	cout << h1.calculeazaPretMediu() << endl;
	h6.modificaPretCamera(0, 230);
	cout << h6 << endl;
	fstream fisier("Hotel.bin", ios::binary | ios::out);
	if (fisier.is_open()) {
		h1.scriereInFisierBinar(fisier);
		fisier.close();
	}
	fstream fis("Hotel.bin", ios::binary | ios::in);
	if (fis.is_open()) {
		h6.citireDinFisierBinar(fis);
		fis.close();
	}
	cout << h6 << endl;
	try {
		h1.modificaPretCamera(10, 500);
	}
	catch (invalid_argument& eroare) {
		cout << "Eroare: " << eroare.what() << endl;
	}
	try {
		h1.setOras("");
	}
	catch (invalid_argument& eroare){
		cout << "Eroare: " << eroare.what() << endl;
	} 
	return 0;
}
