
#include <iostream>
using namespace std;
class Camera {
protected:
    int numarCamera;
    float pretPeNoapte;
    float suprafata;
    static int contor;
    int id;
public:
    Camera(int nr, float pret, float sup)
        : numarCamera(nr), pretPeNoapte(pret),
          suprafata(sup), id(++contor) {}
    Camera(const Camera& c)
        : numarCamera(c.numarCamera), pretPeNoapte(c.pretPeNoapte),
          suprafata(c.suprafata), id(++contor) {}
    virtual ~Camera() {}
    virtual float calculPret(int nrNopti) const = 0;
    virtual void afisare() const {
        cout << "ID: " << id << "\nCamera: " << numarCamera
             << "\nPret/noapte: " << pretPeNoapte
             << "\nSuprafata: " << suprafata << endl;
    }
    friend ostream& operator<<(ostream& out, const Camera& c) {
        c.afisare();
        return out;
    }
};
int Camera::contor = 0;
class CameraStandard : public Camera {
private:
    int nrPaturi;
public:
    CameraStandard(int nr, float pret, float sup, int paturi)
        : Camera(nr, pret, sup), nrPaturi(paturi) {}
    float calculPret(int nrNopti) const override {
        return pretPeNoapte * nrNopti;
    }
    void afisare() const override {
        Camera::afisare();
        cout << "Paturi: " << nrPaturi << endl;
    }
};
class CameraPremium : public Camera {
private:
    bool accesSpa;
public:
    CameraPremium(int nr, float pret, float sup, bool spa)
        : Camera(nr, pret, sup), accesSpa(spa) {}
    float calculPret(int nrNopti) const override {
        return (pretPeNoapte + (accesSpa ? 100 : 0)) * nrNopti;
    }
    void afisare() const override {
        Camera::afisare();
        cout << "Acces spa: " << accesSpa << endl;
    }
};
class CameraApartament : public Camera {
private:
    int nrCamere;
public:
    CameraApartament(int nr, float pret, float sup, int camere)
        : Camera(nr, pret, sup), nrCamere(camere) {}
    float calculPret(int nrNopti) const override {
        return pretPeNoapte * nrNopti;
    }
    void afisare() const override {
        Camera::afisare();
        cout << "Numar camere: " << nrCamere << endl;
    }
};
float venitTotal(Camera** camere, int nr, int nopti) {
    float suma = 0;
    for (int i = 0; i < nr; i++)
        suma += camere[i]->calculPret(nopti);
    return suma;
}
int main() {
    Camera* camere[3];
    camere[0] = new CameraStandard(101, 200, 25, 2);
    camere[1] = new CameraPremium(202, 350, 40, true);
    camere[2] = new CameraApartament(303, 500, 70, 3);
    for (int i = 0; i < 3; i++) {
        cout << *camere[i];
        cout << "Pret pentru 3 nopti: "
             << camere[i]->calculPret(3) << endl;
    }
    Camera* c = camere[1];
    CameraPremium* cp = dynamic_cast<CameraPremium*>(c);
    if (cp != nullptr)
        cp->afisare();
    cout << "Venit total: " << venitTotal(camere, 3, 5) << endl;
    for (int i = 0; i < 3; i++)
        delete camere[i];
    return 0;
}
