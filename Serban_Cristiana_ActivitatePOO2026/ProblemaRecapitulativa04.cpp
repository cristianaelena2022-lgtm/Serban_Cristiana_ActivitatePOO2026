
#include <iostream>
#include <fstream>
#include <cstring>
#include <stdexcept>
using namespace std;
class Angajat {
private:
    char* nume;
    float salariu;
    int vechime;
    int cod;
public:
    Angajat() {
        nume = new char[1];
        nume[0] = '\0';
        salariu = 0;
        vechime = 0;
        cod = 0;
    }
    Angajat(const char* n, float s, int v, int c) {
        if (s < 0)
            throw invalid_argument("Salariu negativ");
        nume = new char[strlen(n) + 1];
        strcpy(nume, n);
        salariu = s;
        vechime = v;
        cod = c;
    }
    Angajat(const Angajat& a) {
        nume = new char[strlen(a.nume) + 1];
        strcpy(nume, a.nume);
        salariu = a.salariu;
        vechime = a.vechime;
        cod = a.cod;
    }
    ~Angajat() {
        delete[] nume;
    }
    Angajat& operator=(const Angajat& a) {
        if (this != &a) {
            delete[] nume;
            nume = new char[strlen(a.nume) + 1];
            strcpy(nume, a.nume);
            salariu = a.salariu;
            vechime = a.vechime;
            cod = a.cod;
        }
        return *this;
    }
    void setSalariu(float s) {
        if (s < 0)
            throw invalid_argument("Salariu negativ");
        salariu = s;
    }
    friend ostream& operator<<(ostream& out, const Angajat& a) {
        out << "Nume: " << a.nume
            << "\nSalariu: " << a.salariu
            << "\nVechime: " << a.vechime
            << "\nCod: " << a.cod << endl;
        return out;
    }
    friend istream& operator>>(istream& in, Angajat& a) {
        char buffer[100];
        float s;
        int v, c;
        in >> ws;
        in.getline(buffer, 100);
        in >> s >> v >> c;
        if (!in)
            throw runtime_error("Citire invalida");
        if (s < 0)
            throw invalid_argument("Salariu negativ");
        delete[] a.nume;
        a.nume = new char[strlen(buffer) + 1];
        strcpy(a.nume, buffer);
        a.salariu = s;
        a.vechime = v;
        a.cod = c;
        return in;
    }
    void scriereText(const char* fisier) const {
        ofstream fout(fisier, ios::app);
        if (!fout)
            throw runtime_error("Fisierul nu poate fi deschis");
        fout << nume << '\n' << salariu << '\n'
             << vechime << '\n' << cod << '\n';
        if (!fout)
            throw runtime_error("Eroare la scriere");
        fout.close();
    }
    void citireText(const char* fisier) {
        ifstream fin(fisier);
        if (!fin)
            throw runtime_error("Fisierul nu poate fi deschis");
        char buffer[100];
        float s;
        int v, c;
        fin.getline(buffer, 100);
        fin >> s >> v >> c;
        if (!fin)
            throw runtime_error("Eroare la citire");
        if (s < 0)
            throw invalid_argument("Salariu negativ");
        delete[] nume;
        nume = new char[strlen(buffer) + 1];
        strcpy(nume, buffer);
        salariu = s;
        vechime = v;
        cod = c;
        fin.close();
    }
    void scriereBinar(const char* fisier) const {
        ofstream fout(fisier, ios::binary | ios::app);
        if (!fout)
            throw runtime_error("Fisierul nu poate fi deschis");
        int lungime = strlen(nume) + 1;
        fout.write((char*)&lungime, sizeof(lungime));
        fout.write(nume, lungime);
        fout.write((char*)&salariu, sizeof(salariu));
        fout.write((char*)&vechime, sizeof(vechime));
        fout.write((char*)&cod, sizeof(cod));
        if (!fout)
            throw runtime_error("Eroare la scriere binara");
        fout.close();
    }
    void citireBinar(const char* fisier) {
        ifstream fin(fisier, ios::binary);
        if (!fin)
            throw runtime_error("Fisierul nu poate fi deschis");
        int lungime;
        fin.read((char*)&lungime, sizeof(lungime));
        if (!fin || lungime <= 0 || lungime > 10000)
            throw runtime_error("Lungime invalida");
        char* buffer = new char[lungime];
        fin.read(buffer, lungime);
        float s;
        int v, c;
        fin.read((char*)&s, sizeof(s));
        fin.read((char*)&v, sizeof(v));
        fin.read((char*)&c, sizeof(c));
        if (!fin || s < 0) {
            delete[] buffer;
            throw runtime_error("Date binare invalide");
        }
        delete[] nume;
        nume = buffer;
        salariu = s;
        vechime = v;
        cod = c;
        fin.close();
    }
};
int main() {
    try {
        Angajat a1("Andrei", 5000, 3, 101);
        Angajat a2("Maria", 6500, 5, 102);
        ofstream fout("angajati.txt");
        if (!fout)
            throw runtime_error("Eroare deschidere fisier text");
        fout << a1 << a2;
        fout.close();
        a1.scriereText("date.txt");
        a2.scriereText("date.txt");
        Angajat a3;
        a3.citireText("date.txt");
        cout << a3;
        a1.scriereBinar("angajati.bin");
        a2.scriereBinar("angajati.bin");
        a3.citireBinar("angajati.bin");
        cout << a3;
        fstream f("angajati.bin", ios::in | ios::out | ios::binary);
        if (!f)
            throw runtime_error("Eroare deschidere fisier binar");
        f.seekg(0, ios::end);
        cout << "Pozitie finala citire: " << f.tellg() << endl;
        f.seekp(0, ios::end);
        cout << "Pozitie finala scriere: " << f.tellp() << endl;
        f.close();
        a3.setSalariu(-100);
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }
    return 0;
}
