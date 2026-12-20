#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

class Animal {
protected:
	char* nume;
	int varsta;
public:
	Animal(const char* numeNou, int varstaNoua) {
		if (numeNou != nullptr) {
			this->nume = new char[strlen(numeNou) + 1];
			strcpy(this->nume, numeNou);
		}
		else {
			this->nume = new char[strlen("Nume necunoscut") + 1];
			strcpy(this->nume, "Nume necunoscut");
		}
		this->varsta = (varstaNoua > 0) ? varstaNoua : 0;
	}
	virtual ~Animal() {
		delete[] this->nume;
	}
	Animal(const Animal& animal) {
		if (animal.nume != nullptr) {
			this->nume = new char[strlen(animal.nume) + 1];
			strcpy(this->nume, animal.nume);
		}
		else {
			this->nume = new char[strlen("Nume necunoscut") + 1];
			strcpy(this->nume, "Nume necunoscut");
		}
		this->varsta = (animal.varsta > 0) ? animal.varsta : 0;
	}
	Animal& operator=(const Animal& animal) {
		if (this != &animal) {
			char* copieNume;
			if (animal.nume != nullptr) {
				copieNume = new char[strlen(animal.nume) + 1];
				strcpy(copieNume, animal.nume);
			}
			else {
				copieNume = new char[strlen("Nume necunoscut") + 1];
				strcpy(copieNume, "Nume necunoscut");
			}
			delete[] this->nume;
			this->nume = copieNume;
			this->varsta = (animal.varsta > 0) ? animal.varsta : 0;
		}
		return *this;
	}
	virtual void scoateSunet() = 0;
	virtual void afisare() = 0;
};

class Pisica : public Animal {
protected:
	string rasa;
public:
	Pisica(const string& rasa1, const char* nume, int varsta) : Animal(nume, varsta) {
		this->rasa = (rasa1 != "") ? rasa1 : "Rasa necunoscuta";
	}
	~Pisica() {

	}
	void scoateSunet() override{
		cout << "Miau Miau" << endl;
	}
	void afisare() override{
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->rasa << endl;
	}
};

class Caine : public Animal {
protected:
	float greutate;
public:
	Caine(float greutate1, const char* nume, int varsta) : Animal(nume, varsta) {
		this->greutate = (greutate1 > 0) ? greutate1 : 0;
	}
	~Caine() {

	}
	void scoateSunet() override {
		cout << "Ham ham" << endl;
	}
	void afisare() override {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->greutate << endl;
	}
};

class AnimalDeCompanie : public Animal {
protected:
	string proprietar;
public:
	AnimalDeCompanie(const string& p, const char* nume, int varsta) : Animal(nume, varsta) {
		this->proprietar = (p != "") ? p : "Proprietar necunoscut";
	}
	void afisare() override {
		cout << this->nume << endl;
		cout << this->varsta << endl;
		cout << this->proprietar << endl;
	}
};

int main() {
	Pisica p("Semaleza", "Mimi", 3);
	Caine c(4, "Azorel", 3);
	Animal** vectorAnimale = new Animal * [2];
	vectorAnimale[0] = &p;
	vectorAnimale[1] = &c;
	for (int i = 0; i < 2; i++) {
		vectorAnimale[i]->afisare();
		vectorAnimale[i]->scoateSunet();
	}
	for (int i = 0; i < 2; i++)
		delete vectorAnimale[i];
	delete[] vectorAnimale;
}
