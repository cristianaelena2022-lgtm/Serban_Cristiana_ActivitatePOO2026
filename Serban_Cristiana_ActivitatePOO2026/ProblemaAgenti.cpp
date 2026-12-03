#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
using namespace std;

class Agent {
private:
	char* numeCod;
	int misiuniFinalizate;
	const int id;
	static int generatorID;
public:
	Agent(const char* nume, int misiuni) : id(generatorID++) {
		if (nume != nullptr) {
			this->numeCod = new char[strlen(nume) + 1];
			strcpy(this->numeCod, nume);
		}
		else {
			this->numeCod = new char[strlen("Necunoscut") + 1];
			strcpy(this->numeCod, "Necunoscut");
		}
		this->misiuniFinalizate = (misiuni > 0) ? misiuni : 0;
	}
	Agent(const Agent& ag) : id(generatorID++) {
		this->numeCod = new char[strlen(ag.numeCod) + 1];
		strcpy(this->numeCod, ag.numeCod);
		this->misiuniFinalizate = (ag.misiuniFinalizate > 0) ? ag.misiuniFinalizate : 0;
	}
	Agent& operator=(const Agent& ag) {
		if (this != &ag) {
			char* copieNume = new char[strlen(ag.numeCod) + 1];
			strcpy(copieNume, ag.numeCod);
			delete[] this->numeCod;
			this->numeCod = copieNume;
			this->misiuniFinalizate = (ag.misiuniFinalizate > 0) ? ag.misiuniFinalizate : 0;
		}
		return *this;
	}
	const int getID() const {
		return this->id;
	}
	virtual ~Agent() {
		delete[] this->numeCod;
	}
	virtual float calculeazaEficienta() const = 0;
	virtual void afisare() const {
		cout << "Numele agentului este: " << this->numeCod << endl;
		cout << "Id-ul agentului este: " << this->id << endl;
		cout << "Misiuni reusite: " << this->misiuniFinalizate << endl;
 	}
};

int Agent::generatorID = 0;

class AgentTeren : public Agent {
private:
	float rataSuccesului;
	int nivelCombat;
public:
	AgentTeren(const char* nume, int misiuni, float rata, int nivel) : Agent(nume, misiuni) {
		this->rataSuccesului = (rata >= 0 && rata <= 1) ? rata : 0;
		this->nivelCombat = (nivel > 0) ? nivel : 0;
	}
	AgentTeren(const AgentTeren& at) : Agent(at) {
		this->rataSuccesului = at.rataSuccesului;
		this->nivelCombat = at.nivelCombat;
	}
	AgentTeren& operator=(const AgentTeren& at) {
		if (this != &at) {
			Agent::operator=(at);
			this->rataSuccesului = (at.rataSuccesului >= 0 && at.rataSuccesului <= 1) ? at.rataSuccesului : 0;
			this->nivelCombat = (at.nivelCombat > 0) ? at.nivelCombat : 0;
		}
		return *this;
	}
	float calculeazaEficienta() const override {
		return this->rataSuccesului * 100 + this->nivelCombat * 3;
	}
	void afisare() const override {
		Agent::afisare();
		cout << "Rata succesului este: " << this->rataSuccesului << endl;
		cout << "Nivel combat: " << this->nivelCombat << endl;
		cout << "Eficienta: " << this->calculeazaEficienta() << endl;
	}
};

class AgentCyber : public Agent {
private:
	int vulnerabilitatiDescoperite;
	float vitezaAnaliza;
public:
	AgentCyber(const char* nume, int misiuni, int vulnerabilitati, float viteza) : Agent(nume, misiuni) {
		this->vulnerabilitatiDescoperite = (vulnerabilitati > 0) ? vulnerabilitati : 0;
		this->vitezaAnaliza = (viteza > 0) ? viteza : 0;
	}
	AgentCyber(const AgentCyber& ac) : Agent(ac) {
		this->vulnerabilitatiDescoperite = ac.vulnerabilitatiDescoperite;
		this->vitezaAnaliza = ac.vitezaAnaliza;
	}
	AgentCyber& operator=(const AgentCyber& ac) {
		if (this != &ac) {
			Agent::operator=(ac);
			this->vulnerabilitatiDescoperite = (ac.vulnerabilitatiDescoperite > 0) ? ac.vulnerabilitatiDescoperite : 0;
			this->vitezaAnaliza = (ac.vitezaAnaliza > 0) ? ac.vitezaAnaliza : 0;
		}
		return *this;
	}
	float calculeazaEficienta() const override {
		return this->vulnerabilitatiDescoperite * 4 + this->vitezaAnaliza * 10;
	}
	void afisare() const override {
		Agent::afisare();
		cout << "Vulnerabilitatiile gasite sunt: " << this->vulnerabilitatiDescoperite << endl;
		cout << "Viteza de analiza este: " << this->vitezaAnaliza << endl;
		cout << "Eficienta: " << this->calculeazaEficienta() << endl;
	}
};

class Echipa {
private:
	char* denumire;
	Agent** agenti;
	int nrAgenti;
public:
	Echipa(const char* nume, Agent** ag, int numar) {
		if (nume != nullptr) {
			this->denumire = new char[strlen(nume) + 1];
			strcpy(this->denumire, nume);
		}
		else {
			this->denumire = new char[strlen("Necunoscuta") + 1];
			strcpy(this->denumire, "Necunoscuta");
		}
		this->nrAgenti = (numar > 0 && ag != nullptr) ? numar : 0;
		this->agenti = (this->nrAgenti > 0) ? new Agent * [this->nrAgenti] : nullptr;
		for (int i = 0; i < this->nrAgenti; i++)
			this->agenti[i] = ag[i];
	}
	Echipa(const Echipa& e) {
		this->denumire = new char[strlen(e.denumire) + 1];
		strcpy(this->denumire, e.denumire);
		this->nrAgenti = (e.nrAgenti > 0 && e.agenti != nullptr) ? e.nrAgenti : 0;
		this->agenti = (this->nrAgenti > 0) ? new Agent * [this->nrAgenti] : nullptr;
		for (int i = 0; i < this->nrAgenti; i++)
			this->agenti[i] = e.agenti[i];
	}
	Echipa& operator=(const Echipa& e) {
		if (this != &e) {
			char* copieDenumire = new char[strlen(e.denumire) + 1];
			strcpy(copieDenumire, e.denumire);
			delete[] this->denumire;
			this->denumire = copieDenumire;
			Agent** copieAgenti = (e.nrAgenti > 0 && e.agenti != nullptr)? new Agent * [e.nrAgenti] : nullptr;
			for (int i = 0; i < e.nrAgenti; i++)
				copieAgenti[i] = e.agenti[i];
			delete[] this->agenti;
			this->agenti = copieAgenti;
			this->nrAgenti = (e.nrAgenti > 0 && e.agenti != nullptr) ? e.nrAgenti : 0;
		}
		return *this;
	}
	~Echipa() {
		delete[] this->denumire;
		delete[] this->agenti;
 	}
	float calculeazaEficientaTotala() const {
		float suma = 0;
		if(this->agenti != nullptr)
		   for (int i = 0; i < this->nrAgenti; i++)
			   if(this->agenti[i] != nullptr)
			       suma += this->agenti[i]->calculeazaEficienta();
		return suma;
	}
	void afisare() const {
		cout << "Denumire: " << this->denumire << endl;
		cout << "Nr. agenti: " << this->nrAgenti << endl;
		for (int i = 0; i < this->nrAgenti; i++)
			this->agenti[i]->afisare();
	}
};

class Misiune {
private:
	char* titlu;
	Agent* agent;
	Echipa echipa;
	float dificultate;
	static int misiuniCreate;
public:
	Misiune(const char* nume, Agent* ag, const Echipa& echip, float dif) : echipa(echip) {
		if (nume != nullptr) {
			this->titlu = new char[strlen(nume) + 1];
			strcpy(this->titlu, nume);
		}
		else {
			this->titlu = new char[strlen("Necunoscut") + 1];
			strcpy(this->titlu, "Necunoscut");
		}
		this->agent = (ag != nullptr) ? ag : nullptr;
		this->dificultate = (dif > 0) ? dif : 0;
		misiuniCreate++;
	}
	Misiune(const Misiune& m) : echipa(m.echipa) {
		this->titlu = new char[strlen(m.titlu) + 1];
		strcpy(this->titlu, m.titlu);
		this->agent = (m.agent != nullptr) ? m.agent : nullptr;
		this->dificultate = (m.dificultate > 0) ? m.dificultate : 0;
		misiuniCreate++;
	}
	Misiune& operator=(const Misiune& m) {
		if (this != &m) {
			char* copieTitlu = new char[strlen(m.titlu) + 1];
			strcpy(copieTitlu, m.titlu);
			delete[] this->titlu;
			this->titlu = copieTitlu;
			this->echipa = m.echipa;
			this->agent = (m.agent != nullptr) ? m.agent : nullptr;
			this->dificultate = (m.dificultate > 0) ? m.dificultate : 0;
		}
		return *this;
	}
	~Misiune() {
		delete[] this->titlu;
	}
	static int getMisiuniCreate() {
		return misiuniCreate;
	}
	void executaMisiune() const {
		if (this->agent != nullptr)
			if (this->agent->calculeazaEficienta() >= this->dificultate)
				cout << "Misiunea a fost executata cu succes! :)" << endl;
			else
				cout << "Misiunea a esuat! :(" << endl;
		else
			cout << "Nu exista un agent disponibil pentru misiune! :(" << endl;
	}
	void afisare() const {
		cout << "Titlul misiunii este: " << this->titlu << endl;
		cout << "Agentul responsabil este: " << endl;
		if (this->agent != nullptr)
			this->agent->afisare();
		else
			cout << "Nu exista agent responsabil!" << endl;
		cout << "Echipa este: " << endl;
		this->echipa.afisare();
		cout << "Dificultatea misiunii: " << this->dificultate << endl;
		cout << "Numarul de misiuni: " << getMisiuniCreate() << endl;
 	}
};

int Misiune::misiuniCreate = 0;


int main() {
	Agent* agenti[4];
	agenti[0] = new AgentTeren("Ghost", 12, 0.85f, 9);
	agenti[1] = new AgentTeren("Shadow", 15, 0.7f, 8);
	agenti[2] = new AgentCyber("Zero", 20, 15, 8.5f);
	agenti[3] = new AgentCyber("Cipher", 18, 12, 9.0f);
	cout << "===== TEST POLIMORFISM =====" << endl;
	for (int i = 0; i < 4; i++) {
		agenti[i]->afisare();
		cout << "------------------" << endl;
	}
	Echipa e1("Phantom", agenti, 4);
	cout << "\n===== ECHIPA INITIALA =====" << endl;
	e1.afisare();
	cout << "Eficienta totala: " << e1.calculeazaEficientaTotala() << endl;
	cout << "\n===== CONSTRUCTOR DE COPIERE ECHIPA =====" << endl;
	Echipa e2(e1);
	e2.afisare();
	Agent* altiAgenti[2];
	altiAgenti[0] = new AgentCyber("Byte", 10, 20, 7.5f);
	altiAgenti[1] = new AgentTeren("Raven", 14, 0.9f, 10);
	Echipa e3("Spectre", altiAgenti, 2);
	cout << "\n===== ECHIPA INITIALA PENTRU ATRIBUIRE =====" << endl;
	e3.afisare();
	cout << "\n===== OPERATOR DE ATRIBUIRE ECHIPA =====" << endl;
	e3 = e1;
	e3.afisare();
    cout << "\n===== CREARE MISIUNE =====" << endl;
	{
		Misiune m1("Operatiunea Eclipse", agenti[2], e1, 100);
		m1.afisare();
		m1.executaMisiune();
		cout << "\n===== CONSTRUCTOR DE COPIERE MISIUNE =====" << endl;
		Misiune m2(m1);
		m2.afisare();
		cout << "\n===== OPERATOR DE ATRIBUIRE MISIUNE =====" << endl;
		Misiune m3("Operatiunea Phantom", agenti[0], e2, 150);
		m3 = m1;
		m3.afisare();
		cout << "\nNumar total de misiuni create: " << Misiune::getMisiuniCreate() << endl;
	}
	cout << "\nNumar de misiuni create dupa iesirea din bloc: " << Misiune::getMisiuniCreate() << endl;
	delete agenti[0];
	delete agenti[1];
	delete agenti[2];
	delete agenti[3];
	delete altiAgenti[0];
	delete altiAgenti[1];
	return 0;
}
