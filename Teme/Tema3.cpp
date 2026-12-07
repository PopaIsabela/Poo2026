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

    Destinatie(const Destinatie& d)
        : tara(d.tara), oras(d.oras),
        nrZile(d.nrZile), pret(d.pret), id(d.id) {
        nrDestinatii++;
    }

    ~Destinatie() {
        nrDestinatii--;
    }

    Destinatie& operator=(const Destinatie& d) {
        if (this != &d) {
            tara = d.tara;
            oras = d.oras;
            nrZile = d.nrZile;
            pret = d.pret;
        }
        return *this;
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

    int getId() const {
        return id;
    }

    void setTara(string tara) {
        if (!tara.empty())
            this->tara = tara;
    }

    void setOras(string oras) {
        if (!oras.empty())
            this->oras = oras;
    }

    void setNrZile(int zile) {
        if (zile > 0)
            nrZile = zile;
    }

    void setPret(float pret) {
        if (pret >= 0)
            this->pret = pret;
    }

    float calculeazaPretPeZi() const {
        if (nrZile > 0)
            return pret / nrZile;
        return 0;
    }

    float calculeazaPretRedus(float reducere) const {
        if (reducere >= 0 && reducere <= 100)
            return pret - pret * reducere / 100;
        return pret;
    }

    void afisare() const {
        cout << "ID destinatie: " << id << endl;
        cout << "Tara: " << tara << endl;
        cout << "Oras: " << oras << endl;
        cout << "Numar zile: " << nrZile << endl;
        cout << "Pret: " << pret << " lei" << endl;
        cout << endl;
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

    Turist(const Turist& t) {
        nume = t.nume;
        prenume = t.prenume;
        varsta = t.varsta;
        telefon = t.telefon;
        buget = t.buget;
        nrTuristi++;
    }

    ~Turist() {
        nrTuristi--;
    }

    Turist& operator=(const Turist& t) {
        if (this != &t) {
            nume = t.nume;
            prenume = t.prenume;
            varsta = t.varsta;
            telefon = t.telefon;
            buget = t.buget;
        }
        return *this;
    }

    string getNume() const {
        return nume;
    }

    string getPrenume() const {
        return prenume;
    }

    int getVarsta() const {
        return varsta;
    }

    string getTelefon() const {
        return telefon;
    }

    float getBuget() const {
        return buget;
    }

    void setNume(string nume) {
        if (!nume.empty())
            this->nume = nume;
    }

    void setPrenume(string prenume) {
        if (!prenume.empty())
            this->prenume = prenume;
    }

    void setVarsta(int varsta) {
        if (varsta > 0 && varsta <= 120)
            this->varsta = varsta;
    }

    void setTelefon(string telefon) {
        if (!telefon.empty())
            this->telefon = telefon;
    }

    void setBuget(float buget) {
        if (buget >= 0)
            this->buget = buget;
    }

    bool verificaBuget(float pret) const {
        return pret >= 0 && buget >= pret;
    }

    void afisare() const {
        cout << "Nume: " << nume << endl;
        cout << "Prenume: " << prenume << endl;
        cout << "Varsta: " << varsta << endl;
        cout << "Telefon: " << telefon << endl;
        cout << "Buget: " << buget << " lei" << endl;
        cout << endl;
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
    float pretPersoana;
    static int nrRezervari;

public:
    Rezervare() {
        idRezervare = 1;
        numeTurist = "Necunoscut";
        destinatie = "Necunoscuta";
        nrPersoane = 1;
        nrZile = 1;
        pretPersoana = 0;
        pretTotal = 0;
        nrRezervari++;
    }

    Rezervare(int id, const Turist& turist,
        const Destinatie& d, int persoane) {

        idRezervare = id;
        numeTurist = turist.getNume() + " " + turist.getPrenume();
        destinatie = d.getOras() + ", " + d.getTara();

        if (persoane > 0)
            nrPersoane = persoane;
        else
            nrPersoane = 1;

        nrZile = d.getNrZile();
        pretPersoana = d.getPret();
        pretTotal = pretPersoana * nrPersoane;
        nrRezervari++;
    }

    Rezervare(const Rezervare& r) {
        idRezervare = r.idRezervare;
        numeTurist = r.numeTurist;
        destinatie = r.destinatie;
        nrPersoane = r.nrPersoane;
        nrZile = r.nrZile;
        pretPersoana = r.pretPersoana;
        pretTotal = r.pretTotal;
        nrRezervari++;
    }

    ~Rezervare() {
        nrRezervari--;
    }

    Rezervare& operator=(const Rezervare& r) {
        if (this != &r) {
            idRezervare = r.idRezervare;
            numeTurist = r.numeTurist;
            destinatie = r.destinatie;
            nrPersoane = r.nrPersoane;
            nrZile = r.nrZile;
            pretPersoana = r.pretPersoana;
            pretTotal = r.pretTotal;
        }
        return *this;
    }

    int getIdRezervare() const {
        return idRezervare;
    }

    string getNumeTurist() const {
        return numeTurist;
    }

    string getDestinatie() const {
        return destinatie;
    }

    int getNrPersoane() const {
        return nrPersoane;
    }

    int getNrZile() const {
        return nrZile;
    }

    float getPretTotal() const {
        return pretTotal;
    }

    float getPretPersoana() const {
        return pretPersoana;
    }

    void setIdRezervare(int id) {
        if (id > 0)
            idRezervare = id;
    }

    void setNumeTurist(string nume) {
        if (!nume.empty())
            numeTurist = nume;
    }

    void setDestinatie(const Destinatie& d) {
        destinatie = d.getOras() + ", " + d.getTara();
        nrZile = d.getNrZile();
        pretPersoana = d.getPret();
        pretTotal = pretPersoana * nrPersoane;
    }

    void setNrPersoane(int persoane) {
        if (persoane > 0) {
            nrPersoane = persoane;
            pretTotal = pretPersoana * nrPersoane;
        }
    }

    void setNrZile(int zile) {
        if (zile > 0)
            nrZile = zile;
    }

    void setPretPersoana(float pret) {
        if (pret >= 0) {
            pretPersoana = pret;
            pretTotal = pretPersoana * nrPersoane;
        }
    }

    float calculeazaPretTotal() const {
        return pretPersoana * nrPersoane;
    }

    float calculeazaPretRedus(float reducere) const {
        if (reducere >= 0 && reducere <= 100)
            return pretTotal - pretTotal * reducere / 100;
        return pretTotal;
    }

    float calculeazaAvans(float procent) const {
        if (procent >= 0 && procent <= 100)
            return pretTotal * procent / 100;
        return 0;
    }

    void afisare() const {
        cout << "ID rezervare: " << idRezervare << endl;
        cout << "Turist: " << numeTurist << endl;
        cout << "Destinatie: " << destinatie << endl;
        cout << "Numar persoane: " << nrPersoane << endl;
        cout << "Numar zile: " << nrZile << endl;
        cout << "Pret persoana: " << pretPersoana << " lei" << endl;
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

    Turist t1;
    Turist t2("Popescu", "Maria");
    Turist t3("Ionescu", "Andrei", 28,
        "0712345678", 6000);
    Turist t4("Dumitrescu", "Ana", 26,
        "0723456789", 8000);

    cout << "Lista turisti:" << endl;

    t1.afisare();
    t2.afisare();
    t3.afisare();
    t4.afisare();

    Rezervare r1;
    Rezervare r2(2, t3, d3, 2);
    Rezervare r3(3, t4, d4, 2);
    Rezervare r4(4, t2, d2, 1);

    cout << "Lista rezervari:" << endl;

    r1.afisare();
    r2.afisare();
    r3.afisare();
    r4.afisare();

    cout << "Test constructori de copiere:" << endl;

    Destinatie d5 = d3;
    Turist t5 = t3;
    Rezervare r5 = r2;

    d5.afisare();
    t5.afisare();
    r5.afisare();

    cout << "Test operator =" << endl;

    Destinatie d6;
    d6 = d4;
    d6.afisare();

    Turist t6;
    t6 = t4;
    t6.afisare();

    Rezervare r6;
    r6 = r3;
    r6.afisare();

    cout << "Test getteri si setteri:" << endl;

    d1.setTara("Grecia");
    d1.setOras("Atena");
    d1.setNrZile(5);
    d1.setPret(2000);

    d1.afisare();

    t1.setNume("Marinescu");
    t1.setPrenume("Ioana");
    t1.setVarsta(24);
    t1.setTelefon("0734567890");
    t1.setBuget(5000);

    t1.afisare();

    r2.setNrPersoane(3);
    r2.afisare();

    cout << "Pret pe zi pentru "
        << d3.getOras() << ": "
        << d3.calculeazaPretPeZi() << " lei" << endl;

    cout << "Pret destinatie cu reducere de 10%: "
        << d3.calculeazaPretRedus(10)
        << " lei" << endl;

    cout << "Pret total rezervare: "
        << r2.calculeazaPretTotal()
        << " lei" << endl;

    cout << "Pret rezervare cu reducere de 15%: "
        << r2.calculeazaPretRedus(15)
        << " lei" << endl;

    cout << "Avans de 30%: "
        << r2.calculeazaAvans(30)
        << " lei" << endl;

    cout << endl << "Verificare buget:" << endl;

    if (t3.verificaBuget(r2.getPretTotal()))
        cout << "Turistul are buget suficient" << endl;
    else
        cout << "Turistul nu are buget suficient" << endl;

    if (t2.verificaBuget(r4.getPretTotal()))
        cout << "Turistul are buget suficient" << endl;
    else
        cout << "Turistul nu are buget suficient" << endl;

    cout << endl;

    Destinatie::afisareNrDestinatii();
    Turist::afisareNrTuristi();
    Rezervare::afisareNrRezervari();

    return 0;
}