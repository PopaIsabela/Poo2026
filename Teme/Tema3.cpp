#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <cmath>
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

    virtual ~Destinatie() {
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

    virtual float calculeazaPretFinal() const {
        return pret;
    }

    virtual string getTip() const {
        return "Standard";
    }

    float calculeazaPretPeZi() const {
        if (nrZile > 0)
            return calculeazaPretFinal() / nrZile;

        return 0;
    }

    float calculeazaPretRedus(float reducere) const {
        float total = calculeazaPretFinal();

        if (reducere >= 0 && reducere <= 100)
            return total - total * reducere / 100;

        return total;
    }

    bool operator==(const Destinatie& d) const {
        return tara == d.tara && oras == d.oras;
    }

    bool operator<(const Destinatie& d) const {
        return calculeazaPretFinal() <
            d.calculeazaPretFinal();
    }

    bool operator>(const Destinatie& d) const {
        return calculeazaPretFinal() >
            d.calculeazaPretFinal();
    }

    Destinatie operator+(float suma) const {
        Destinatie copie(*this);
        copie.setPret(pret + suma);

        return copie;
    }

    Destinatie& operator+=(float suma) {
        setPret(pret + suma);

        return *this;
    }

    Destinatie& operator++() {
        nrZile++;

        return *this;
    }

    Destinatie operator++(int) {
        Destinatie copie(*this);
        nrZile++;

        return copie;
    }

    virtual void afisareDate(ostream& out) const {
        out << "ID destinatie: " << id << endl;
        out << "Tip destinatie: " << getTip() << endl;
        out << "Tara: " << tara << endl;
        out << "Oras: " << oras << endl;
        out << "Numar zile: " << nrZile << endl;
        out << "Pret de baza: " << pret << " lei" << endl;
    }

    friend ostream& operator<<(ostream& out,
        const Destinatie& d) {

        d.afisareDate(out);

        return out;
    }

    virtual void afisare() const {
        cout << *this << endl;
    }

    static void afisareNrDestinatii() {
        cout << "Numar obiecte destinatie: "
            << nrDestinatii << endl;
    }
};

int Destinatie::nrDestinatii = 0;

class DestinatiePremium : public Destinatie {
private:
    string hotel;
    int nrStele;
    float costServicii;

public:
    DestinatiePremium() : Destinatie() {
        hotel = "Hotel Premium";
        nrStele = 5;
        costServicii = 500;
    }

    DestinatiePremium(string tara, string oras,
        int zile, float pret, int id,
        string hotel, int stele, float cost)
        : Destinatie(tara, oras, zile, pret, id) {

        this->hotel = hotel;

        if (stele >= 1 && stele <= 5)
            nrStele = stele;
        else
            nrStele = 5;

        if (cost >= 0)
            costServicii = cost;
        else
            costServicii = 0;
    }

    DestinatiePremium(const DestinatiePremium& d)
        : Destinatie(d) {

        hotel = d.hotel;
        nrStele = d.nrStele;
        costServicii = d.costServicii;
    }

    ~DestinatiePremium() override {
    }

    DestinatiePremium& operator=(const DestinatiePremium& d) {
        if (this != &d) {
            Destinatie::operator=(d);
            hotel = d.hotel;
            nrStele = d.nrStele;
            costServicii = d.costServicii;
        }

        return *this;
    }

    string getHotel() const {
        return hotel;
    }

    int getNrStele() const {
        return nrStele;
    }

    float getCostServicii() const {
        return costServicii;
    }

    void setHotel(string hotel) {
        if (!hotel.empty())
            this->hotel = hotel;
    }

    void setNrStele(int stele) {
        if (stele >= 1 && stele <= 5)
            nrStele = stele;
    }

    void setCostServicii(float cost) {
        if (cost >= 0)
            costServicii = cost;
    }

    float calculeazaPretPremium() const {
        return getPret() + costServicii;
    }

    float calculeazaPretFinal() const override {
        return calculeazaPretPremium();
    }

    string getTip() const override {
        return "Premium";
    }

    float calculeazaPretPremiumRedus(float reducere) const {
        float total = calculeazaPretPremium();

        if (reducere >= 0 && reducere <= 100)
            return total - total * reducere / 100;

        return total;
    }

    void afisareDate(ostream& out) const override {
        Destinatie::afisareDate(out);

        out << "Hotel: " << hotel << endl;
        out << "Numar stele: " << nrStele << endl;
        out << "Cost servicii: "
            << costServicii << " lei" << endl;
        out << "Pret premium: "
            << calculeazaPretFinal() << " lei" << endl;
    }

    friend ostream& operator<<(ostream& out,
        const DestinatiePremium& d) {

        d.afisareDate(out);

        return out;
    }

    void afisare() const override {
        cout << *this << endl;
    }
};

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

    virtual ~Turist() {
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

    virtual string getTip() const {
        return "Standard";
    }

    virtual float calculeazaPretFinal(float pret) const {
        if (pret >= 0)
            return pret;

        return 0;
    }

    bool verificaBuget(float pret) const {
        return pret >= 0 && buget >= pret;
    }

    virtual bool verificaBugetFinal(float pret) const {
        return pret >= 0 &&
            verificaBuget(calculeazaPretFinal(pret));
    }

    bool operator==(const Turist& t) const {
        return nume == t.nume &&
            prenume == t.prenume &&
            telefon == t.telefon;
    }

    bool operator<(const Turist& t) const {
        return buget < t.buget;
    }

    bool operator>(const Turist& t) const {
        return buget > t.buget;
    }

    Turist operator+(float suma) const {
        Turist copie(*this);
        copie.setBuget(buget + suma);

        return copie;
    }

    Turist& operator+=(float suma) {
        setBuget(buget + suma);

        return *this;
    }

    virtual void afisareDate(ostream& out) const {
        out << "Tip turist: " << getTip() << endl;
        out << "Nume: " << nume << endl;
        out << "Prenume: " << prenume << endl;
        out << "Varsta: " << varsta << endl;
        out << "Telefon: " << telefon << endl;
        out << "Buget: " << buget << " lei" << endl;
    }

    friend ostream& operator<<(ostream& out,
        const Turist& t) {

        t.afisareDate(out);

        return out;
    }

    virtual void afisare() const {
        cout << *this << endl;
    }

    static void afisareNrTuristi() {
        cout << "Numar obiecte turist: "
            << nrTuristi << endl;
    }
};

int Turist::nrTuristi = 0;

class TuristVIP : public Turist {
private:
    float reducere;
    int puncteFidelitate;

public:
    TuristVIP() : Turist() {
        reducere = 10;
        puncteFidelitate = 100;
    }

    TuristVIP(string nume, string prenume,
        int varsta, string telefon, float buget,
        float reducere, int puncte)
        : Turist(nume, prenume, varsta, telefon, buget) {

        if (reducere >= 0 && reducere <= 100)
            this->reducere = reducere;
        else
            this->reducere = 0;

        if (puncte >= 0)
            puncteFidelitate = puncte;
        else
            puncteFidelitate = 0;
    }

    TuristVIP(const TuristVIP& t) : Turist(t) {
        reducere = t.reducere;
        puncteFidelitate = t.puncteFidelitate;
    }

    ~TuristVIP() override {
    }

    TuristVIP& operator=(const TuristVIP& t) {
        if (this != &t) {
            Turist::operator=(t);
            reducere = t.reducere;
            puncteFidelitate = t.puncteFidelitate;
        }

        return *this;
    }

    float getReducere() const {
        return reducere;
    }

    int getPuncteFidelitate() const {
        return puncteFidelitate;
    }

    void setReducere(float reducere) {
        if (reducere >= 0 && reducere <= 100)
            this->reducere = reducere;
    }

    void setPuncteFidelitate(int puncte) {
        if (puncte >= 0)
            puncteFidelitate = puncte;
    }

    void adaugaPuncte(int puncte) {
        if (puncte > 0)
            puncteFidelitate += puncte;
    }

    float calculeazaPretVIP(float pret) const {
        if (pret >= 0)
            return pret - pret * reducere / 100;

        return 0;
    }

    float calculeazaPretFinal(float pret) const override {
        return calculeazaPretVIP(pret);
    }

    string getTip() const override {
        return "VIP";
    }

    bool verificaBugetVIP(float pret) const {
        return pret >= 0 &&
            verificaBuget(calculeazaPretVIP(pret));
    }

    bool verificaBugetFinal(float pret) const override {
        return verificaBugetVIP(pret);
    }

    void afisareDate(ostream& out) const override {
        Turist::afisareDate(out);

        out << "Reducere VIP: "
            << reducere << "%" << endl;

        out << "Puncte fidelitate: "
            << puncteFidelitate << endl;
    }

    friend ostream& operator<<(ostream& out,
        const TuristVIP& t) {

        t.afisareDate(out);

        return out;
    }

    void afisare() const override {
        cout << *this << endl;
    }
};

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

        numeTurist = turist.getNume() + " " +
            turist.getPrenume();

        destinatie = d.getOras() + ", " + d.getTara();

        if (persoane > 0)
            nrPersoane = persoane;
        else
            nrPersoane = 1;

        nrZile = d.getNrZile();

        pretPersoana = turist.calculeazaPretFinal(
            d.calculeazaPretFinal());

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
        pretPersoana = d.calculeazaPretFinal();
        pretTotal = pretPersoana * nrPersoane;
    }

    void setDestinatie(const Destinatie& d,
        const Turist& t) {

        destinatie = d.getOras() + ", " + d.getTara();
        nrZile = d.getNrZile();

        pretPersoana = t.calculeazaPretFinal(
            d.calculeazaPretFinal());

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

    bool operator==(const Rezervare& r) const {
        return idRezervare == r.idRezervare;
    }

    bool operator<(const Rezervare& r) const {
        return pretTotal < r.pretTotal;
    }

    bool operator>(const Rezervare& r) const {
        return pretTotal > r.pretTotal;
    }

    Rezervare operator+(int persoane) const {
        Rezervare copie(*this);
        copie.setNrPersoane(nrPersoane + persoane);

        return copie;
    }

    Rezervare& operator+=(int persoane) {
        setNrPersoane(nrPersoane + persoane);

        return *this;
    }

    Rezervare& operator++() {
        setNrPersoane(nrPersoane + 1);

        return *this;
    }

    Rezervare operator++(int) {
        Rezervare copie(*this);
        setNrPersoane(nrPersoane + 1);

        return copie;
    }

    friend ostream& operator<<(ostream& out,
        const Rezervare& r) {

        out << "ID rezervare: "
            << r.idRezervare << endl;

        out << "Turist: "
            << r.numeTurist << endl;

        out << "Destinatie: "
            << r.destinatie << endl;

        out << "Numar persoane: "
            << r.nrPersoane << endl;

        out << "Numar zile: "
            << r.nrZile << endl;

        out << "Pret persoana: "
            << r.pretPersoana << " lei" << endl;

        out << "Pret total: "
            << r.pretTotal << " lei" << endl;

        return out;
    }

    void scriereText(ofstream& fisier) const {
        fisier << idRezervare << endl;
        fisier << numeTurist << endl;
        fisier << destinatie << endl;
        fisier << nrPersoane << endl;
        fisier << nrZile << endl;
        fisier << setprecision(9) << pretPersoana << endl;
    }

    bool citireText(ifstream& fisier) {
        if (!(fisier >> idRezervare))
            return false;

        getline(fisier >> ws, numeTurist);
        getline(fisier, destinatie);

        if (!(fisier >> nrPersoane >>
            nrZile >> pretPersoana))
            return false;

        if (idRezervare <= 0 || nrPersoane <= 0 ||
            nrZile <= 0 || pretPersoana < 0 ||
            !isfinite(pretPersoana))
            return false;

        pretTotal = pretPersoana * nrPersoane;

        return isfinite(pretTotal);
    }

    void scriereBinar(ofstream& fisier) const {
        fisier.write((const char*)&idRezervare,
            sizeof(idRezervare));

        int lungime = (int)numeTurist.size();

        fisier.write((const char*)&lungime,
            sizeof(lungime));

        fisier.write(numeTurist.c_str(), lungime);

        lungime = (int)destinatie.size();

        fisier.write((const char*)&lungime,
            sizeof(lungime));

        fisier.write(destinatie.c_str(), lungime);

        fisier.write((const char*)&nrPersoane,
            sizeof(nrPersoane));

        fisier.write((const char*)&nrZile,
            sizeof(nrZile));

        fisier.write((const char*)&pretPersoana,
            sizeof(pretPersoana));
    }

    bool citireBinar(ifstream& fisier) {
        int lungime = 0;

        fisier.read((char*)&idRezervare,
            sizeof(idRezervare));

        fisier.read((char*)&lungime,
            sizeof(lungime));

        if (!fisier || lungime <= 0 || lungime > 10000)
            return false;

        numeTurist.resize(lungime);

        fisier.read(&numeTurist[0], lungime);

        fisier.read((char*)&lungime,
            sizeof(lungime));

        if (!fisier || lungime <= 0 || lungime > 10000)
            return false;

        destinatie.resize(lungime);

        fisier.read(&destinatie[0], lungime);

        fisier.read((char*)&nrPersoane,
            sizeof(nrPersoane));

        fisier.read((char*)&nrZile,
            sizeof(nrZile));

        fisier.read((char*)&pretPersoana,
            sizeof(pretPersoana));

        if (!fisier || idRezervare <= 0 ||
            nrPersoane <= 0 || nrZile <= 0 ||
            pretPersoana < 0 || !isfinite(pretPersoana))
            return false;

        pretTotal = pretPersoana * nrPersoane;

        return isfinite(pretTotal);
    }

    void afisare() const {
        cout << *this << endl;
    }

    static void afisareNrRezervari() {
        cout << "Numar obiecte rezervare: "
            << nrRezervari << endl;
    }
};

int Rezervare::nrRezervari = 0;

class AgentieTurism {
private:
    string nume;
    vector<Destinatie> destinatii;
    vector<Turist> turisti;
    vector<Rezervare> rezervari;
    vector<DestinatiePremium> destinatiiPremium;
    vector<TuristVIP> turistiVIP;

public:
    AgentieTurism() {
        nume = "Travel Agency";
    }

    AgentieTurism(string nume) {
        this->nume = nume;
    }

    string getNume() const {
        return nume;
    }

    void setNume(string nume) {
        if (!nume.empty())
            this->nume = nume;
    }

    void adaugaDestinatie(const Destinatie& d) {
        destinatii.push_back(d);
    }

    void adaugaTurist(const Turist& t) {
        turisti.push_back(t);
    }

    void adaugaDestinatiePremium(const DestinatiePremium& d) {
        destinatiiPremium.push_back(d);
    }

    void adaugaTuristVIP(const TuristVIP& t) {
        turistiVIP.push_back(t);
    }

    void adaugaRezervare(const Rezervare& r) {
        for (int i = 0; i < (int)rezervari.size(); i++) {
            if (rezervari[i] == r) {
                cout << "Rezervarea exista deja" << endl;
                return;
            }
        }

        rezervari.push_back(r);
    }

    void afisareDestinatii() const {
        cout << "Destinatiile standard:" << endl;

        for (int i = 0; i < (int)destinatii.size(); i++) {
            cout << destinatii[i] << endl;
        }
    }

    void afisareTuristi() const {
        cout << "Turistii standard:" << endl;

        for (int i = 0; i < (int)turisti.size(); i++) {
            cout << turisti[i] << endl;
        }
    }

    void afisareDestinatiiPremium() const {
        cout << "Destinatii premium:" << endl;

        for (int i = 0;
            i < (int)destinatiiPremium.size(); i++) {

            cout << destinatiiPremium[i] << endl;
        }
    }

    void afisareTuristiVIP() const {
        cout << "Turisti VIP:" << endl;

        for (int i = 0; i < (int)turistiVIP.size(); i++) {
            cout << turistiVIP[i] << endl;
        }
    }

    void afisareRezervari() const {
        cout << "Rezervarile agentiei:" << endl;

        for (int i = 0; i < (int)rezervari.size(); i++) {
            cout << rezervari[i] << endl;
        }
    }

    int getNrDestinatii() const {
        return (int)destinatii.size();
    }

    int getNrTuristi() const {
        return (int)turisti.size();
    }

    int getNrRezervari() const {
        return (int)rezervari.size();
    }

    int getNrDestinatiiPremium() const {
        return (int)destinatiiPremium.size();
    }

    int getNrTuristiVIP() const {
        return (int)turistiVIP.size();
    }

    int getNrTotalDestinatii() const {
        return getNrDestinatii() +
            getNrDestinatiiPremium();
    }

    int getNrTotalTuristi() const {
        return getNrTuristi() + getNrTuristiVIP();
    }

    float calculeazaValoareTotala() const {
        float total = 0;

        for (int i = 0; i < (int)rezervari.size(); i++) {
            total += rezervari[i].getPretTotal();
        }

        return total;
    }

    float calculeazaValoareMedie() const {
        if (rezervari.empty())
            return 0;

        return calculeazaValoareTotala() /
            rezervari.size();
    }

    int calculeazaNrPersoane() const {
        int total = 0;

        for (int i = 0; i < (int)rezervari.size(); i++) {
            total += rezervari[i].getNrPersoane();
        }

        return total;
    }

    void cautaDestinatie(string tara) const {
        bool gasit = false;

        for (int i = 0; i < (int)destinatii.size(); i++) {
            if (destinatii[i].getTara() == tara) {
                cout << destinatii[i] << endl;
                gasit = true;
            }
        }

        for (int i = 0;
            i < (int)destinatiiPremium.size(); i++) {

            if (destinatiiPremium[i].getTara() == tara) {
                cout << destinatiiPremium[i] << endl;
                gasit = true;
            }
        }

        if (!gasit)
            cout << "Destinatia nu a fost gasita" << endl;
    }

    void cautaRezervare(int id) const {
        for (int i = 0; i < (int)rezervari.size(); i++) {
            if (rezervari[i].getIdRezervare() == id) {
                cout << rezervari[i] << endl;
                return;
            }
        }

        cout << "Rezervarea nu a fost gasita" << endl;
    }

    void stergeRezervare(int id) {
        for (int i = 0; i < (int)rezervari.size(); i++) {
            if (rezervari[i].getIdRezervare() == id) {

                rezervari.erase(rezervari.begin() + i);

                cout << "Rezervarea a fost stearsa" << endl;
                return;
            }
        }

        cout << "Rezervarea nu a fost gasita" << endl;
    }

    void modificaRezervare(int id, int persoane) {
        if (persoane <= 0) {
            cout << "Numar invalid de persoane" << endl;
            return;
        }

        for (int i = 0; i < (int)rezervari.size(); i++) {
            if (rezervari[i].getIdRezervare() == id) {

                rezervari[i].setNrPersoane(persoane);

                cout << "Rezervarea a fost modificata" << endl;
                return;
            }
        }

        cout << "Rezervarea nu a fost gasita" << endl;
    }

    void afisareCeaMaiScumpaRezervare() const {
        if (rezervari.empty()) {
            cout << "Nu exista rezervari" << endl;
            return;
        }

        int pozitie = 0;

        for (int i = 1; i < (int)rezervari.size(); i++) {
            if (rezervari[i] > rezervari[pozitie])
                pozitie = i;
        }

        cout << "Cea mai scumpa rezervare:" << endl;
        cout << rezervari[pozitie] << endl;
    }

    void sorteazaRezervariDupaPret() {
        for (int i = 0; i < (int)rezervari.size(); i++) {
            for (int j = i + 1;
                j < (int)rezervari.size(); j++) {

                if (rezervari[i] > rezervari[j]) {
                    Rezervare aux = rezervari[i];
                    rezervari[i] = rezervari[j];
                    rezervari[j] = aux;
                }
            }
        }
    }

    void afisareDestinatiiPolimorfism() const {
        vector<const Destinatie*> lista;

        for (int i = 0; i < (int)destinatii.size(); i++) {
            lista.push_back(&destinatii[i]);
        }

        for (int i = 0;
            i < (int)destinatiiPremium.size(); i++) {

            lista.push_back(&destinatiiPremium[i]);
        }

        cout << "Toate destinatiile agentiei:" << endl;

        for (int i = 0; i < (int)lista.size(); i++) {
            lista[i]->afisare();

            cout << "Pret final: "
                << lista[i]->calculeazaPretFinal()
                << " lei" << endl << endl;
        }
    }

    void afisareTuristiPolimorfism() const {
        vector<const Turist*> lista;

        for (int i = 0; i < (int)turisti.size(); i++) {
            lista.push_back(&turisti[i]);
        }

        for (int i = 0; i < (int)turistiVIP.size(); i++) {
            lista.push_back(&turistiVIP[i]);
        }

        cout << "Toti turistii agentiei:" << endl;

        for (int i = 0; i < (int)lista.size(); i++) {
            lista[i]->afisare();
        }
    }

    float calculeazaPretMediuDestinatii() const {
        vector<const Destinatie*> lista;

        for (int i = 0; i < (int)destinatii.size(); i++) {
            lista.push_back(&destinatii[i]);
        }

        for (int i = 0;
            i < (int)destinatiiPremium.size(); i++) {

            lista.push_back(&destinatiiPremium[i]);
        }

        if (lista.empty())
            return 0;

        float total = 0;

        for (int i = 0; i < (int)lista.size(); i++) {
            total += lista[i]->calculeazaPretFinal();
        }

        return total / lista.size();
    }

    float calculeazaProcentTuristiVIP() const {
        if (getNrTotalTuristi() == 0)
            return 0;

        return 100.0f * getNrTuristiVIP() /
            getNrTotalTuristi();
    }

    float calculeazaProcentDestinatiiPremium() const {
        if (getNrTotalDestinatii() == 0)
            return 0;

        return 100.0f * getNrDestinatiiPremium() /
            getNrTotalDestinatii();
    }

    bool salvareFisierText(string numeFisier) const {
        ofstream fisier(numeFisier);

        if (!fisier.is_open()) {
            cout << "Fisierul nu a putut fi deschis" << endl;
            return false;
        }

        fisier << rezervari.size() << endl;

        for (int i = 0; i < (int)rezervari.size(); i++) {
            rezervari[i].scriereText(fisier);
        }

        fisier.close();

        if (fisier) {
            cout << "Rezervarile au fost salvate in text" << endl;
            return true;
        }

        cout << "Eroare la salvarea fisierului text" << endl;

        return false;
    }

    bool citireFisierText(string numeFisier) {
        ifstream fisier(numeFisier);

        if (!fisier.is_open()) {
            cout << "Fisierul text nu exista" << endl;
            return false;
        }

        int nr;

        if (!(fisier >> nr) || nr < 0 || nr > 100000) {
            cout << "Fisier text invalid" << endl;
            return false;
        }

        vector<Rezervare> rezervariCitite;

        for (int i = 0; i < nr; i++) {
            Rezervare r;

            if (!r.citireText(fisier)) {
                cout << "Eroare la citirea rezervarii" << endl;
                return false;
            }

            rezervariCitite.push_back(r);
        }

        rezervari = rezervariCitite;

        fisier.close();

        cout << "Rezervarile au fost citite din text" << endl;

        return true;
    }

    bool salvareFisierBinar(string numeFisier) const {
        ofstream fisier(numeFisier, ios::binary);

        if (!fisier.is_open()) {
            cout << "Fisierul binar nu a putut fi deschis" << endl;
            return false;
        }

        int nr = (int)rezervari.size();

        fisier.write((const char*)&nr, sizeof(nr));

        for (int i = 0; i < (int)rezervari.size(); i++) {
            rezervari[i].scriereBinar(fisier);
        }

        fisier.close();

        if (fisier) {
            cout << "Rezervarile au fost salvate in binar" << endl;
            return true;
        }

        cout << "Eroare la salvarea fisierului binar" << endl;

        return false;
    }

    bool citireFisierBinar(string numeFisier) {
        ifstream fisier(numeFisier, ios::binary);

        if (!fisier.is_open()) {
            cout << "Fisierul binar nu exista" << endl;
            return false;
        }

        int nr = 0;

        fisier.read((char*)&nr, sizeof(nr));

        if (!fisier || nr < 0 || nr > 100000) {
            cout << "Fisier binar invalid" << endl;
            return false;
        }

        vector<Rezervare> rezervariCitite;

        for (int i = 0; i < nr; i++) {
            Rezervare r;

            if (!r.citireBinar(fisier)) {
                cout << "Eroare la citirea fisierului binar" << endl;
                return false;
            }

            rezervariCitite.push_back(r);
        }

        rezervari = rezervariCitite;

        fisier.close();

        cout << "Rezervarile au fost citite din binar" << endl;

        return true;
    }

    void scriereRaport(ostream& out) const {
        out << fixed << setprecision(2);

        out << "====================================" << endl;
        out << "RAPORT FINAL AGENTIE DE TURISM" << endl;
        out << "====================================" << endl;

        out << "Nume agentie: "
            << nume << endl;

        out << endl << "DESTINATII" << endl;

        out << "Destinatii standard: "
            << getNrDestinatii() << endl;

        out << "Destinatii premium: "
            << getNrDestinatiiPremium() << endl;

        out << "Total destinatii: "
            << getNrTotalDestinatii() << endl;

        out << "Procent destinatii premium: "
            << calculeazaProcentDestinatiiPremium()
            << "%" << endl;

        out << "Pret mediu destinatii: "
            << calculeazaPretMediuDestinatii()
            << " lei" << endl;

        out << endl << "TURISTI" << endl;

        out << "Turisti standard: "
            << getNrTuristi() << endl;

        out << "Turisti VIP: "
            << getNrTuristiVIP() << endl;

        out << "Total turisti: "
            << getNrTotalTuristi() << endl;

        out << "Procent turisti VIP: "
            << calculeazaProcentTuristiVIP()
            << "%" << endl;

        out << endl << "REZERVARI" << endl;

        out << "Numar rezervari: "
            << getNrRezervari() << endl;

        out << "Numar total persoane: "
            << calculeazaNrPersoane() << endl;

        out << "Valoare totala rezervari: "
            << calculeazaValoareTotala()
            << " lei" << endl;

        out << "Valoare medie rezervare: "
            << calculeazaValoareMedie()
            << " lei" << endl;

        out << "Avans total de 30%: "
            << calculeazaValoareTotala() * 0.30f
            << " lei" << endl;

        if (!rezervari.empty()) {
            int pozitie = 0;

            for (int i = 1;
                i < (int)rezervari.size(); i++) {

                if (rezervari[i] > rezervari[pozitie])
                    pozitie = i;
            }

            out << endl;
            out << "CEA MAI SCUMPA REZERVARE" << endl;
            out << rezervari[pozitie] << endl;
        }

        out << "====================================" << endl;
    }

    void afisareRaport() const {
        scriereRaport(cout);
    }

    void exportaRaport(string numeFisier) const {
        ofstream fisier(numeFisier);

        if (!fisier.is_open()) {
            cout << "Raportul nu a putut fi creat" << endl;
            return;
        }

        scriereRaport(fisier);

        fisier << endl << "LISTA DESTINATIILOR" << endl;

        for (int i = 0; i < (int)destinatii.size(); i++) {
            fisier << destinatii[i] << endl;
        }

        for (int i = 0;
            i < (int)destinatiiPremium.size(); i++) {

            fisier << destinatiiPremium[i] << endl;
        }

        fisier << endl << "LISTA TURISTILOR" << endl;

        for (int i = 0; i < (int)turisti.size(); i++) {
            fisier << turisti[i] << endl;
        }

        for (int i = 0; i < (int)turistiVIP.size(); i++) {
            fisier << turistiVIP[i] << endl;
        }

        fisier << endl << "LISTA REZERVARILOR" << endl;

        for (int i = 0; i < (int)rezervari.size(); i++) {
            fisier << rezervari[i] << endl;
        }

        fisier.close();

        if (fisier)
            cout << "Raportul final a fost exportat" << endl;
        else
            cout << "Eroare la exportarea raportului" << endl;
    }
};

int main() {
    cout << fixed << setprecision(2);

    cout << "====================================" << endl;
    cout << "AGENTIE DE TURISM - EXPLORE TRAVEL" << endl;
    cout << "====================================" << endl;
    cout << endl;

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
        << d3.calculeazaPretPeZi()
        << " lei" << endl;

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

    cout << endl << "Test operatori destinatii:" << endl;

    if (d3 == d5)
        cout << "Destinatiile sunt egale" << endl;

    if (d2 < d3)
        cout << "Roma este mai ieftina decat Bangkok" << endl;

    if (d4 > d3)
        cout << "Tokyo este mai scump decat Bangkok" << endl;

    Destinatie d7 = d3 + 500;
    d7 += 200;

    cout << d7 << endl;

    ++d7;
    d7++;

    cout << "Numar zile dupa modificare: "
        << d7.getNrZile() << endl;

    cout << endl << "Test operatori turisti:" << endl;

    if (t3 == t5)
        cout << "Turistii sunt egali" << endl;

    if (t2 < t3)
        cout << "Primul turist are buget mai mic" << endl;

    if (t4 > t3)
        cout << "Al doilea turist are buget mai mare" << endl;

    Turist t7 = t3 + 1000;
    t7 += 500;

    cout << t7 << endl;

    cout << endl << "Test operatori rezervari:" << endl;

    if (r2 == r5)
        cout << "Rezervarile au acelasi ID" << endl;

    if (r4 < r3)
        cout << "Prima rezervare este mai ieftina" << endl;

    if (r3 > r4)
        cout << "Rezervarea pentru Japonia este mai scumpa" << endl;

    Rezervare r7 = r4 + 2;
    r7.setIdRezervare(5);

    cout << r7 << endl;

    r7 += 1;

    cout << "Rezervare dupa adaugarea unei persoane:" << endl;
    cout << r7 << endl;

    ++r7;
    r7++;

    cout << "Rezervare dupa incrementare:" << endl;
    cout << r7 << endl;

    cout << "Numar final de persoane: "
        << r7.getNrPersoane() << endl;

    cout << "Pret final rezervare: "
        << r7.getPretTotal() << " lei" << endl;

    Destinatie::afisareNrDestinatii();
    Turist::afisareNrTuristi();
    Rezervare::afisareNrRezervari();

    cout << endl;
    cout << "Gestionarea agentiei de turism" << endl;
    cout << endl;

    AgentieTurism agentie("Explore Travel");

    agentie.adaugaDestinatie(d1);
    agentie.adaugaDestinatie(d2);
    agentie.adaugaDestinatie(d3);
    agentie.adaugaDestinatie(d4);

    agentie.adaugaTurist(t1);
    agentie.adaugaTurist(t2);
    agentie.adaugaTurist(t3);
    agentie.adaugaTurist(t4);

    agentie.adaugaRezervare(r2);
    agentie.adaugaRezervare(r3);
    agentie.adaugaRezervare(r4);
    agentie.adaugaRezervare(r7);

    agentie.afisareDestinatii();
    agentie.afisareTuristi();
    agentie.afisareRezervari();

    cout << "Raport initial:" << endl;
    agentie.afisareRaport();

    cout << "Cautare destinatie in Japonia:" << endl;
    agentie.cautaDestinatie("Japonia");

    cout << "Cautare rezervare cu ID 2:" << endl;
    agentie.cautaRezervare(2);

    cout << "Modificare rezervare:" << endl;
    agentie.modificaRezervare(2, 4);
    agentie.cautaRezervare(2);

    cout << "Stergere rezervare:" << endl;
    agentie.stergeRezervare(4);

    cout << "Rezervari sortate dupa pret:" << endl;
    agentie.sorteazaRezervariDupaPret();
    agentie.afisareRezervari();

    agentie.afisareCeaMaiScumpaRezervare();

    cout << "Raport dupa modificari:" << endl;
    agentie.afisareRaport();

    cout << endl;
    cout << "Test mostenire si clase derivate" << endl;
    cout << endl;

    DestinatiePremium dp1;

    DestinatiePremium dp2("Maldive", "Male",
        7, 12000, 10, "Ocean Resort", 5, 2000);

    DestinatiePremium dp3("Indonezia", "Bali",
        10, 8500, 11, "Tropical Resort", 5, 1500);

    dp1.afisare();
    dp2.afisare();
    dp3.afisare();

    cout << "Test copiere destinatie premium:" << endl;

    DestinatiePremium dp4 = dp2;
    dp4.afisare();

    cout << "Test operator = destinatie premium:" << endl;

    DestinatiePremium dp5;
    dp5 = dp3;
    dp5.afisare();

    dp3.setHotel("Bali Luxury Resort");
    dp3.setCostServicii(1800);

    cout << "Pret premium Maldive: "
        << dp2.calculeazaPretPremium()
        << " lei" << endl;

    cout << "Pret premium cu reducere de 10%: "
        << dp2.calculeazaPretPremiumRedus(10)
        << " lei" << endl;

    cout << endl;
    cout << "Test turisti VIP:" << endl;

    TuristVIP tv1;

    TuristVIP tv2("Popescu", "Alexandru",
        30, "0745678901", 30000, 15, 500);

    TuristVIP tv3("Stan", "Elena",
        27, "0756789012", 25000, 10, 300);

    tv1.afisare();
    tv2.afisare();
    tv3.afisare();

    cout << "Test copiere turist VIP:" << endl;

    TuristVIP tv4 = tv2;
    tv4.afisare();

    cout << "Test operator = turist VIP:" << endl;

    TuristVIP tv5;
    tv5 = tv3;
    tv5.afisare();

    tv2.adaugaPuncte(200);
    tv3.setReducere(12);

    cout << "Puncte fidelitate turist VIP: "
        << tv2.getPuncteFidelitate() << endl;

    cout << "Pret Maldive pentru turist VIP: "
        << tv2.calculeazaPretVIP(
            dp2.calculeazaPretPremium())
        << " lei" << endl;

    if (tv2.verificaBugetVIP(dp2.calculeazaPretPremium() * 2))
        cout << "Turistul VIP are buget suficient" << endl;
    else
        cout << "Turistul VIP nu are buget suficient" << endl;

    cout << endl;
    cout << "Rezervari premium:" << endl;

    Rezervare r8(6, tv2, dp2, 2);
    Rezervare r9(7, tv3, dp3, 2);

    r8.afisare();
    r9.afisare();

    agentie.adaugaDestinatiePremium(dp2);
    agentie.adaugaDestinatiePremium(dp3);

    agentie.adaugaTuristVIP(tv2);
    agentie.adaugaTuristVIP(tv3);

    agentie.adaugaRezervare(r8);
    agentie.adaugaRezervare(r9);

    agentie.afisareDestinatiiPremium();
    agentie.afisareTuristiVIP();

    cout << "Cautare destinatie premium:" << endl;
    agentie.cautaDestinatie("Maldive");

    cout << endl;
    cout << "====================================" << endl;
    cout << "TEST POLIMORFISM" << endl;
    cout << "====================================" << endl;
    cout << endl;

    Destinatie* pointerDestinatie1 = &d3;
    Destinatie* pointerDestinatie2 = &dp2;

    cout << "Destinatie standard prin pointer:" << endl;
    pointerDestinatie1->afisare();

    cout << "Pret final: "
        << pointerDestinatie1->calculeazaPretFinal()
        << " lei" << endl;

    cout << endl;
    cout << "Destinatie premium prin pointer:" << endl;

    pointerDestinatie2->afisare();

    cout << "Pret final: "
        << pointerDestinatie2->calculeazaPretFinal()
        << " lei" << endl;

    Turist* pointerTurist1 = &t3;
    Turist* pointerTurist2 = &tv2;

    cout << endl;
    cout << "Turist standard prin pointer:" << endl;
    pointerTurist1->afisare();

    cout << "Turist VIP prin pointer:" << endl;
    pointerTurist2->afisare();

    cout << "Pret standard pentru 10000 lei: "
        << pointerTurist1->calculeazaPretFinal(10000)
        << " lei" << endl;

    cout << "Pret VIP pentru 10000 lei: "
        << pointerTurist2->calculeazaPretFinal(10000)
        << " lei" << endl;

    cout << endl;
    cout << "Vector de pointeri catre destinatii:" << endl;

    vector<Destinatie*> listaDestinatii;

    listaDestinatii.push_back(&d1);
    listaDestinatii.push_back(&d2);
    listaDestinatii.push_back(&d3);
    listaDestinatii.push_back(&d4);
    listaDestinatii.push_back(&dp2);
    listaDestinatii.push_back(&dp3);

    for (int i = 0; i < (int)listaDestinatii.size(); i++) {

        cout << "Tip: "
            << listaDestinatii[i]->getTip() << endl;

        cout << "Destinatie: "
            << listaDestinatii[i]->getOras() << endl;

        cout << "Pret final: "
            << listaDestinatii[i]->calculeazaPretFinal()
            << " lei" << endl << endl;
    }

    cout << "Vector de pointeri catre turisti:" << endl;

    vector<Turist*> listaTuristi;

    listaTuristi.push_back(&t1);
    listaTuristi.push_back(&t2);
    listaTuristi.push_back(&t3);
    listaTuristi.push_back(&t4);
    listaTuristi.push_back(&tv2);
    listaTuristi.push_back(&tv3);

    for (int i = 0; i < (int)listaTuristi.size(); i++) {

        cout << "Tip turist: "
            << listaTuristi[i]->getTip() << endl;

        cout << "Nume: "
            << listaTuristi[i]->getNume() << " "
            << listaTuristi[i]->getPrenume() << endl;

        cout << "Pret pentru un pachet de 5000 lei: "
            << listaTuristi[i]->calculeazaPretFinal(5000)
            << " lei" << endl << endl;
    }

    cout << "Rezervare realizata prin polimorfism:" << endl;

    Rezervare r10(8, *pointerTurist2,
        *pointerDestinatie2, 2);

    r10.afisare();

    cout << "Turist standard cu destinatie premium:" << endl;

    Rezervare r11(9, t4, dp3, 1);
    r11.afisare();

    cout << "Turist VIP cu destinatie standard:" << endl;

    Rezervare r12(10, tv3, d4, 2);
    r12.afisare();

    agentie.adaugaRezervare(r10);
    agentie.adaugaRezervare(r11);
    agentie.adaugaRezervare(r12);

    cout << endl;
    cout << "Test destructor virtual:" << endl;

    Destinatie* destinatieDinamica =
        new DestinatiePremium("Franta", "Paris",
            5, 4000, 20, "Paris Resort", 5, 1000);

    destinatieDinamica->afisare();

    delete destinatieDinamica;
    destinatieDinamica = nullptr;

    Turist* turistDinamic =
        new TuristVIP("Georgescu", "Mihai",
            32, "0767890123", 15000, 20, 800);

    turistDinamic->afisare();

    delete turistDinamic;
    turistDinamic = nullptr;

    cout << endl;
    cout << "Afisare polimorfica agentie:" << endl;

    agentie.afisareDestinatiiPolimorfism();
    agentie.afisareTuristiPolimorfism();

    cout << endl;
    cout << "Lista finala a rezervarilor:" << endl;

    agentie.sorteazaRezervariDupaPret();
    agentie.afisareRezervari();

    cout << endl;
    cout << "Test fisiere text si binare:" << endl;

    bool salvatText =
        agentie.salvareFisierText("rezervari.txt");

    bool salvatBinar =
        agentie.salvareFisierBinar("rezervari.bin");

    AgentieTurism agentieText("Agentie Text");
    AgentieTurism agentieBinar("Agentie Binar");

    bool cititText = false;
    bool cititBinar = false;

    if (salvatText)
        cititText = agentieText.citireFisierText(
            "rezervari.txt");

    if (salvatBinar)
        cititBinar = agentieBinar.citireFisierBinar(
            "rezervari.bin");

    cout << endl;
    cout << "Rezervari citite din text:" << endl;

    agentieText.afisareRezervari();

    cout << "Valoare rezervari citite din text: "
        << agentieText.calculeazaValoareTotala()
        << " lei" << endl;

    cout << endl;
    cout << "Rezervari citite din binar:" << endl;

    agentieBinar.afisareRezervari();

    cout << "Valoare rezervari citite din binar: "
        << agentieBinar.calculeazaValoareTotala()
        << " lei" << endl;

    cout << endl;
    cout << "Verificare date salvate:" << endl;

    if (cititText && cititBinar &&
        agentie.getNrRezervari() ==
        agentieText.getNrRezervari() &&
        agentie.getNrRezervari() ==
        agentieBinar.getNrRezervari() &&
        fabs(agentie.calculeazaValoareTotala() -
            agentieText.calculeazaValoareTotala()) < 0.01f &&
        fabs(agentie.calculeazaValoareTotala() -
            agentieBinar.calculeazaValoareTotala()) < 0.01f) {

        cout << "Numarul si valoarea rezervarilor coincid" << endl;
    }
    else {
        cout << "Exista diferente sau erori la citire" << endl;
    }

    cout << endl;

    agentie.afisareRaport();

    agentie.exportaRaport("raport_agentie.txt");

    cout << endl;
    cout << "====================================" << endl;
    cout << "PROGRAM FINALIZAT" << endl;
    cout << "EXPLORE TRAVEL" << endl;
    cout << "====================================" << endl;

    return 0;
}