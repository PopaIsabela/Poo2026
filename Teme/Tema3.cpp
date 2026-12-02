#include <iostream>
#include <string>
using namespace std;

class Destinatie {
private:
    string tara;
    string oras;
    int nrZile;
    float pret;
    static int nrDestinatii;
    const int id;

public:
    Destinatie() : tara("Romania"), oras("Brasov"),
        nrZile(3), pret(800), id(1) {
        nrDestinatii++;
    }

    Destinatie(string tara, string oras)
        : tara(tara), oras(oras),
        nrZile(5), pret(1500), id(2) {
        nrDestinatii++;
    }

    Destinatie(string tara, string oras, int zile,
        float pret, int idDestinatie)
        : tara(tara), oras(oras), nrZile(zile),
        pret(pret), id(idDestinatie) {
        nrDestinatii++;
    }

    void afisare() const {
        cout << "ID destinatie: " << id << endl;
        cout << "Tara: " << tara << endl;
        cout << "Oras: " << oras << endl;
        cout << "Numar zile: " << nrZile << endl;
        cout << "Pret: " << pret << " lei" << endl;
        cout << endl;
    }

    string getTara() const {
        return tara;
    }

    string getOras() const {
        return oras;
    }

    int getNrZile() const {
        return nrZile;
    }

    float getPret() const {
        return pret;
    }

    static void afisareNrDestinatii() {
        cout << "Numar destinatii: " << nrDestinatii << endl;
    }
};

int Destinatie::nrDestinatii = 0;

class Turist {
private:
    string nume;
    string prenume;
    int varsta;
    string telefon;
    float buget;
    static int nrTuristi;

public:
    Turist() {
        nume = "Necunoscut";
        prenume = "Necunoscut";
        varsta = 18;
        telefon = "-";
        buget = 2000;
        nrTuristi++;
    }

    Turist(string nume, string prenume) {
        this->nume = nume;
        this->prenume = prenume;
        varsta = 25;
        telefon = "-";
        buget = 3000;
        nrTuristi++;
    }

    Turist(string nume, string prenume, int varsta,
        string telefon, float buget) {
        this->nume = nume;
        this->prenume = prenume;
        this->varsta = varsta;
        this->telefon = telefon;
        this->buget = buget;
        nrTuristi++;
    }

    void afisare() const {
        cout << "Nume: " << nume << endl;
        cout << "Prenume: " << prenume << endl;
        cout << "Varsta: " << varsta << endl;
        cout << "Telefon: " << telefon << endl;
        cout << "Buget: " << buget << " lei" << endl;
        cout << endl;
    }

    string getNume() const {
        return nume;
    }

    string getPrenume() const {
        return prenume;
    }

    static void afisareNrTuristi() {
        cout << "Numar turisti: " << nrTuristi << endl;
    }
};

int Turist::nrTuristi = 0;

class Rezervare {
private:
    int idRezervare;
    string numeTurist;
    string destinatie;
    int nrPersoane;
    int nrZile;
    float pretTotal;
    static int nrRezervari;

public:
    Rezervare() {
        idRezervare = 1;
        numeTurist = "Necunoscut";
        destinatie = "Necunoscuta";
        nrPersoane = 1;
        nrZile = 1;
        pretTotal = 0;
        nrRezervari++;
    }

    Rezervare(int id, const Turist& turist,
        const Destinatie& d, int persoane) {

        idRezervare = id;
        numeTurist = turist.getNume() + " " + turist.getPrenume();
        destinatie = d.getOras() + ", " + d.getTara();
        nrPersoane = persoane;
        nrZile = d.getNrZile();
        pretTotal = d.getPret() * persoane;
        nrRezervari++;
    }

    void afisare() const {
        cout << "ID rezervare: " << idRezervare << endl;
        cout << "Turist: " << numeTurist << endl;
        cout << "Destinatie: " << destinatie << endl;
        cout << "Numar persoane: " << nrPersoane << endl;
        cout << "Numar zile: " << nrZile << endl;
        cout << "Pret total: " << pretTotal << " lei" << endl;
        cout << endl;
    }

    static void afisareNrRezervari() {
        cout << "Numar rezervari: " << nrRezervari << endl;
    }
};

int Rezervare::nrRezervari = 0;

int main() {
    cout << "Agentie de turism" << endl << endl;

    Destinatie d1;
    Destinatie d2("Italia", "Roma");
    Destinatie d3("Thailanda", "Bangkok", 7, 4500, 3);
    Destinatie d4("Japonia", "Tokyo", 10, 7500, 4);

    cout << "Lista destinatii:" << endl;

    d1.afisare();
    d2.afisare();
    d3.afisare();
    d4.afisare();

    Destinatie::afisareNrDestinatii();

    Turist t1;
    Turist t2("Popescu", "Maria");
    Turist t3("Ionescu", "Andrei", 28,
        "0712345678", 6000);
    Turist t4("Dumitrescu", "Ana", 26,
        "0723456789", 8000);

    cout << endl << "Lista turisti:" << endl;

    t1.afisare();
    t2.afisare();
    t3.afisare();
    t4.afisare();

    Turist::afisareNrTuristi();

    cout << endl << "Lista rezervari:" << endl;

    Rezervare r1;
    Rezervare r2(2, t3, d3, 2);
    Rezervare r3(3, t4, d4, 2);
    Rezervare r4(4, t2, d2, 1);

    r1.afisare();
    r2.afisare();
    r3.afisare();
    r4.afisare();

    Rezervare::afisareNrRezervari();

    return 0;
}