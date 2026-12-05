#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
using namespace std;

class Agent {
private:
	char* nume;
	int misiuniFinalizate;
	int nivel;
public:
	Agent(const char* denumire, int misiuni, int numar) {
		if (denumire != nullptr) {
			this->nume = new char[strlen(denumire) + 1];
			strcpy(this->nume, denumire);
		}
		else {
			this->nume = new char[strlen("Necunoscut") + 1];
			strcpy(this->nume, "Necunoscut");
		}
		this->misiuniFinalizate = (misiuni > 0) ? misiuni : 0;
		this->nivel = (numar > 0) ? numar : 0;
	}
	Agent(const Agent& ag) {
		this->nume = new char[strlen(ag.nume) + 1];
		strcpy(this->nume, ag.nume);
		this->misiuniFinalizate = (ag.misiuniFinalizate > 0) ? ag.misiuniFinalizate : 0;
		this->nivel = (ag.nivel > 0) ? ag.nivel : 0;
	}
	Agent& operator=(const Agent& ag) {
		if (this != &ag) {
			char* copieNume = new char[strlen(ag.nume) + 1];
			strcpy(copieNume, ag.nume);
			delete[] this->nume;
			this->nume = copieNume;
			this->misiuniFinalizate = (ag.misiuniFinalizate > 0) ? ag.misiuniFinalizate : 0;
			this->nivel = (ag.nivel > 0) ? ag.nivel : 0;
		}
		return *this;
	}
	virtual ~Agent() {
		delete[] this->nume;
	}
	virtual void afisare() const {
		cout << "Numele agentului: " << this->nume << endl;
		cout << "Misiuni finalizate: " << this->misiuniFinalizate << endl;
		cout << "Nivel: " << this->nivel << endl;
	}
	friend ostream& operator<<(ostream& out, const Agent& a) {
		out << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
		out << "Numele agentului: " << a.nume << endl;
		out << "Misiuni finalizate: " << a.misiuniFinalizate << endl;
		out << "Nivel: " << a.nivel << endl;
		out << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << endl;
		out << endl;
		return out;
	}
};

int main() {
	Agent a1("Gogu", 10, 2);
	Agent a2("Gigel", 11, 3);
	Agent a3("Popescu", 6, 1);
	ofstream creare("agenti.txt");
	creare << a1 << a2 << a3;
	creare.close();
	ifstream fisier("agenti.txt");
	if (!fisier.is_open())
		cout << "Fisierul nu s-a deschis! :(" << endl;
	else
		cout << "Fisierul a fost deschis cu succes! :)" << endl;
	if (fisier.good())
		cout << "Fisierul a fost deschis cu succes si fara probleme!" << endl;
	else
		cout << "A fost intampinata o eroare la deschiderea fisierului!" << endl;
	cout << endl;
	string variabila;
	while (getline(fisier, variabila))
		cout << variabila << endl;

}
