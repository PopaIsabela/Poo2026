#include <iostream>
#include <string>
using namespace std;

class Carte {
private:
    const int id;
    string titlu;
    string autor;
    int anPublicare;
    float pret;
    bool disponibila;
    static int nrCarti;

public:
    Carte() : id(1) {
        titlu = "Necunoscut";
        autor = "Necunoscut";
        anPublicare = 2020;
        pret = 50;
        disponibila = true;
        nrCarti++;
    }

    Carte(int id, string titlu, string autor)
        : id(id) {
        this->titlu = titlu;
        this->autor = autor;
        anPublicare = 2020;
        pret = 50;
        disponibila = true;
        nrCarti++;
    }

    Carte(int id, string titlu, string autor,
        int anPublicare, float pret, bool disponibila)
        : id(id) {
        this->titlu = titlu;
        this->autor = autor;
        this->anPublicare = anPublicare;
        this->pret = pret;
        this->disponibila = disponibila;
        nrCarti++;
    }

    Carte(const Carte& c) : id(c.id) {
        titlu = c.titlu;
        autor = c.autor;
        anPublicare = c.anPublicare;
        pret = c.pret;
        disponibila = c.disponibila;
        nrCarti++;
    }

    ~Carte() {
        nrCarti--;
    }

    Carte& operator=(const Carte& c) {
        if (this != &c) {
            titlu = c.titlu;
            autor = c.autor;
            anPublicare = c.anPublicare;
            pret = c.pret;
            disponibila = c.disponibila;
        }

        return *this;
    }

    int getId() const {
        return id;
    }

    string getTitlu() const {
        return titlu;
    }

    string getAutor() const {
        return autor;
    }

    int getAnPublicare() const {
        return anPublicare;
    }

    float getPret() const {
        return pret;
    }

    bool getDisponibila() const {
        return disponibila;
    }

    void setTitlu(string titlu) {
        if (!titlu.empty())
            this->titlu = titlu;
    }

    void setAutor(string autor) {
        if (!autor.empty())
            this->autor = autor;
    }

    void setAnPublicare(int an) {
        if (an > 0)
            anPublicare = an;
    }

    void setPret(float pret) {
        if (pret >= 0)
            this->pret = pret;
    }

    void setDisponibila(bool disponibila) {
        this->disponibila = disponibila;
    }

    void afisare() const {
        cout << "ID carte: " << id << endl;
        cout << "Titlu: " << titlu << endl;
        cout << "Autor: " << autor << endl;
        cout << "An publicare: " << anPublicare << endl;
        cout << "Pret: " << pret << " lei" << endl;

        if (disponibila)
            cout << "Status: Disponibila" << endl;
        else
            cout << "Status: Imprumutata" << endl;

        cout << endl;
    }

    static int getNrCarti() {
        return nrCarti;
    }
};

int Carte::nrCarti = 0;

class Cititor {
private:
    string nume;
    string prenume;
    int varsta;
    int nrCartiImprumutate;
    static int nrCititori;

public:
    Cititor() {
        nume = "Necunoscut";
        prenume = "Necunoscut";
        varsta = 18;
        nrCartiImprumutate = 0;
        nrCititori++;
    }

    Cititor(string nume, string prenume) {
        this->nume = nume;
        this->prenume = prenume;
        varsta = 20;
        nrCartiImprumutate = 0;
        nrCititori++;
    }

    Cititor(string nume, string prenume,
        int varsta, int nrCarti) {
        this->nume = nume;
        this->prenume = prenume;
        this->varsta = varsta;
        nrCartiImprumutate = nrCarti;
        nrCititori++;
    }

    Cititor(const Cititor& c) {
        nume = c.nume;
        prenume = c.prenume;
        varsta = c.varsta;
        nrCartiImprumutate = c.nrCartiImprumutate;
        nrCititori++;
    }

    ~Cititor() {
        nrCititori--;
    }

    Cititor& operator=(const Cititor& c) {
        if (this != &c) {
            nume = c.nume;
            prenume = c.prenume;
            varsta = c.varsta;
            nrCartiImprumutate = c.nrCartiImprumutate;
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

    int getNrCartiImprumutate() const {
        return nrCartiImprumutate;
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

    void setNrCartiImprumutate(int nr) {
        if (nr >= 0)
            nrCartiImprumutate = nr;
    }

    void afisare() const {
        cout << "Nume: " << nume << endl;
        cout << "Prenume: " << prenume << endl;
        cout << "Varsta: " << varsta << endl;
        cout << "Carti imprumutate: "
            << nrCartiImprumutate << endl;
        cout << endl;
    }

    static int getNrCititori() {
        return nrCititori;
    }
};

int Cititor::nrCititori = 0;

int main() {
    cout << "Sistem de gestionare a bibliotecii" << endl;
    cout << endl;

    Carte c1;

    Carte c2(2, "Ion", "Liviu Rebreanu");

    Carte c3(3, "Morometii", "Marin Preda",
        1955, 45, true);

    Carte c4(4, "Micul Print", "Antoine de Saint-Exupery",
        1943, 35, false);

    cout << "Lista cartilor:" << endl;

    c1.afisare();
    c2.afisare();
    c3.afisare();
    c4.afisare();

    Cititor cit1;

    Cititor cit2("Popescu", "Maria");

    Cititor cit3("Ionescu", "Andrei", 25, 2);

    cout << "Lista cititorilor:" << endl;

    cit1.afisare();
    cit2.afisare();
    cit3.afisare();

    cout << "Test constructori de copiere:" << endl;

    Carte c5 = c3;
    Cititor cit4 = cit3;

    c5.afisare();
    cit4.afisare();

    cout << "Test operator de atribuire:" << endl;

    Carte c6;
    c6 = c4;

    Cititor cit5;
    cit5 = cit2;

    c6.afisare();
    cit5.afisare();

    cout << "Test getteri si setteri:" << endl;

    c1.setTitlu("Enigma Otiliei");
    c1.setAutor("George Calinescu");
    c1.setAnPublicare(1938);
    c1.setPret(40);
    c1.setDisponibila(true);

    c1.afisare();

    cit1.setNume("Marinescu");
    cit1.setPrenume("Ana");
    cit1.setVarsta(23);
    cit1.setNrCartiImprumutate(1);

    cit1.afisare();

    cout << "Titlul cartii: " << c1.getTitlu() << endl;
    cout << "Pretul cartii: " << c1.getPret() << " lei" << endl;

    cout << endl;
    cout << "Numar obiecte Carte: "
        << Carte::getNrCarti() << endl;

    cout << "Numar obiecte Cititor: "
        << Cititor::getNrCititori() << endl;

    return 0;
}