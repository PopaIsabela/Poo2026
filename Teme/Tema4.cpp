#include <iostream>
#include <string>
#include <vector>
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

    bool operator==(const Carte& c) const {
        return id == c.id;
    }

    bool operator<(const Carte& c) const {
        return pret < c.pret;
    }

    bool operator>(const Carte& c) const {
        return pret > c.pret;
    }

    Carte operator+(float suma) const {
        Carte copie(*this);
        copie.setPret(pret + suma);

        return copie;
    }

    Carte& operator+=(float suma) {
        setPret(pret + suma);

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const Carte& c) {

        out << "ID carte: " << c.id << endl;
        out << "Titlu: " << c.titlu << endl;
        out << "Autor: " << c.autor << endl;
        out << "An publicare: " << c.anPublicare << endl;
        out << "Pret: " << c.pret << " lei" << endl;

        if (c.disponibila)
            out << "Status: Disponibila" << endl;
        else
            out << "Status: Imprumutata" << endl;

        return out;
    }

    void afisare() const {
        cout << *this << endl;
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

    bool operator==(const Cititor& c) const {
        return nume == c.nume &&
            prenume == c.prenume;
    }

    bool operator>(const Cititor& c) const {
        return nrCartiImprumutate >
            c.nrCartiImprumutate;
    }

    Cititor& operator++() {
        nrCartiImprumutate++;

        return *this;
    }

    Cititor operator++(int) {
        Cititor copie(*this);
        nrCartiImprumutate++;

        return copie;
    }

    Cititor& operator--() {
        if (nrCartiImprumutate > 0)
            nrCartiImprumutate--;

        return *this;
    }

    friend ostream& operator<<(ostream& out,
        const Cititor& c) {

        out << "Nume: " << c.nume << endl;
        out << "Prenume: " << c.prenume << endl;
        out << "Varsta: " << c.varsta << endl;
        out << "Carti imprumutate: "
            << c.nrCartiImprumutate << endl;

        return out;
    }

    void afisare() const {
        cout << *this << endl;
    }

    static int getNrCititori() {
        return nrCititori;
    }
};

int Cititor::nrCititori = 0;

class Biblioteca {
private:
    string nume;
    vector<Carte> carti;
    vector<Cititor> cititori;
    vector<int> imprumuturi;

public:
    Biblioteca() {
        nume = "Biblioteca Centrala";
    }

    Biblioteca(string nume) {
        this->nume = nume;
    }

    string getNume() const {
        return nume;
    }

    void setNume(string nume) {
        if (!nume.empty())
            this->nume = nume;
    }

    void adaugaCarte(const Carte& c) {
        for (int i = 0; i < (int)carti.size(); i++) {
            if (carti[i] == c) {
                cout << "Cartea exista deja" << endl;
                return;
            }
        }

        if (!c.getDisponibila()) {
            cout << "Cartea trebuie sa fie disponibila" << endl;
            return;
        }

        carti.push_back(c);
        imprumuturi.push_back(-1);
    }

    void adaugaCititor(const Cititor& c) {
        for (int i = 0; i < (int)cititori.size(); i++) {
            if (cititori[i] == c) {
                cout << "Cititorul exista deja" << endl;
                return;
            }
        }

        Cititor copie(c);
        copie.setNrCartiImprumutate(0);
        cititori.push_back(copie);
    }

    void afisareCarti() const {
        cout << "Cartile bibliotecii:" << endl;

        for (int i = 0; i < (int)carti.size(); i++) {
            cout << carti[i] << endl;
        }
    }

    void afisareCititori() const {
        cout << "Cititorii bibliotecii:" << endl;

        for (int i = 0; i < (int)cititori.size(); i++) {
            cout << cititori[i] << endl;
        }
    }

    int getNrCarti() const {
        return (int)carti.size();
    }

    int getNrCititori() const {
        return (int)cititori.size();
    }

    int cautaPozitieCarte(int id) const {
        for (int i = 0; i < (int)carti.size(); i++) {
            if (carti[i].getId() == id)
                return i;
        }

        return -1;
    }

    int cautaPozitieCititor(string nume,
        string prenume) const {

        for (int i = 0; i < (int)cititori.size(); i++) {
            if (cititori[i].getNume() == nume &&
                cititori[i].getPrenume() == prenume)
                return i;
        }

        return -1;
    }

    void cautaCarte(string titlu) const {
        bool gasit = false;

        for (int i = 0; i < (int)carti.size(); i++) {
            if (carti[i].getTitlu() == titlu) {
                cout << carti[i] << endl;
                gasit = true;
            }
        }

        if (!gasit)
            cout << "Cartea nu a fost gasita" << endl;
    }

    void imprumutaCarte(int id, string nume,
        string prenume) {

        int pozCarte = cautaPozitieCarte(id);

        int pozCititor = cautaPozitieCititor(
            nume, prenume);

        if (pozCarte == -1 || pozCititor == -1) {
            cout << "Cartea sau cititorul nu exista" << endl;
            return;
        }

        if (!carti[pozCarte].getDisponibila()) {
            cout << "Cartea este deja imprumutata" << endl;
            return;
        }

        carti[pozCarte].setDisponibila(false);
        imprumuturi[pozCarte] = pozCititor;
        ++cititori[pozCititor];

        cout << "Cartea a fost imprumutata cu succes" << endl;
    }

    void returneazaCarte(int id, string nume,
        string prenume) {

        int pozCarte = cautaPozitieCarte(id);

        int pozCititor = cautaPozitieCititor(
            nume, prenume);

        if (pozCarte == -1 || pozCititor == -1) {
            cout << "Cartea sau cititorul nu exista" << endl;
            return;
        }

        if (carti[pozCarte].getDisponibila()) {
            cout << "Cartea nu este imprumutata" << endl;
            return;
        }

        if (imprumuturi[pozCarte] != pozCititor) {
            cout << "Cartea apartine altui imprumut" << endl;
            return;
        }

        carti[pozCarte].setDisponibila(true);
        imprumuturi[pozCarte] = -1;
        --cititori[pozCititor];

        cout << "Cartea a fost returnata cu succes" << endl;
    }

    void afisareImprumuturi() const {
        cout << "Lista imprumuturilor active:" << endl;

        bool exista = false;

        for (int i = 0; i < (int)carti.size(); i++) {
            if (imprumuturi[i] != -1) {
                int poz = imprumuturi[i];

                cout << carti[i].getTitlu() << " - "
                    << cititori[poz].getNume() << " "
                    << cititori[poz].getPrenume() << endl;

                exista = true;
            }
        }

        if (!exista)
            cout << "Nu exista imprumuturi active" << endl;

        cout << endl;
    }

    int calculeazaNrCartiDisponibile() const {
        int nr = 0;

        for (int i = 0; i < (int)carti.size(); i++) {
            if (carti[i].getDisponibila())
                nr++;
        }

        return nr;
    }

    int calculeazaNrCartiImprumutate() const {
        return getNrCarti() -
            calculeazaNrCartiDisponibile();
    }

    float calculeazaValoareTotala() const {
        float total = 0;

        for (int i = 0; i < (int)carti.size(); i++) {
            total += carti[i].getPret();
        }

        return total;
    }

    float calculeazaPretMediu() const {
        if (carti.empty())
            return 0;

        return calculeazaValoareTotala() /
            carti.size();
    }

    void afisareCeaMaiScumpaCarte() const {
        if (carti.empty()) {
            cout << "Nu exista carti" << endl;
            return;
        }

        int poz = 0;

        for (int i = 1; i < (int)carti.size(); i++) {
            if (carti[i] > carti[poz])
                poz = i;
        }

        cout << "Cea mai scumpa carte:" << endl;
        cout << carti[poz] << endl;
    }

    void afisareCelMaiActivCititor() const {
        if (cititori.empty()) {
            cout << "Nu exista cititori" << endl;
            return;
        }

        int poz = 0;

        for (int i = 1; i < (int)cititori.size(); i++) {
            if (cititori[i] > cititori[poz])
                poz = i;
        }

        cout << "Cititorul cu cele mai multe imprumuturi active:"
            << endl;

        cout << cititori[poz] << endl;
    }

    void afisareRaport() const {
        cout << "============================" << endl;
        cout << "RAPORT BIBLIOTECA" << endl;
        cout << "============================" << endl;

        cout << "Nume biblioteca: " << nume << endl;

        cout << "Numar total carti: "
            << getNrCarti() << endl;

        cout << "Numar cititori: "
            << getNrCititori() << endl;

        cout << "Carti disponibile: "
            << calculeazaNrCartiDisponibile() << endl;

        cout << "Carti imprumutate: "
            << calculeazaNrCartiImprumutate() << endl;

        cout << "Valoare totala carti: "
            << calculeazaValoareTotala()
            << " lei" << endl;

        cout << "Pret mediu carte: "
            << calculeazaPretMediu()
            << " lei" << endl;

        cout << "============================" << endl;
        cout << endl;
    }
};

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

    cout << "Titlul cartii: "
        << c1.getTitlu() << endl;

    cout << "Pretul cartii: "
        << c1.getPret() << " lei" << endl;

    cout << endl;

    cout << "Numar obiecte Carte: "
        << Carte::getNrCarti() << endl;

    cout << "Numar obiecte Cititor: "
        << Cititor::getNrCititori() << endl;

    cout << endl;
    cout << "Test operatori:" << endl;

    if (c3 == c5)
        cout << "Cartile au acelasi ID" << endl;

    if (c2 > c3)
        cout << "Cartea Ion este mai scumpa" << endl;

    if (c1 < c2)
        cout << "Enigma Otiliei este mai ieftina" << endl;

    Carte c7 = c3 + 10;
    c7 += 5;

    cout << "Carte dupa modificarea pretului:" << endl;
    cout << c7 << endl;

    ++cit2;
    cit2++;

    cout << "Cititor dupa incrementare:" << endl;
    cout << cit2 << endl;

    --cit2;

    cout << "Cititor dupa decrementare:" << endl;
    cout << cit2 << endl;

    cout << endl;
    cout << "Gestionarea bibliotecii" << endl;
    cout << endl;

    Biblioteca biblioteca("Biblioteca Centrala");

    c4.setDisponibila(true);

    biblioteca.adaugaCarte(c1);
    biblioteca.adaugaCarte(c2);
    biblioteca.adaugaCarte(c3);
    biblioteca.adaugaCarte(c4);

    Carte c8(5, "Baltagul", "Mihail Sadoveanu",
        1930, 30, true);

    Carte c9(6, "1984", "George Orwell",
        1949, 60, true);

    biblioteca.adaugaCarte(c8);
    biblioteca.adaugaCarte(c9);

    biblioteca.adaugaCititor(cit1);
    biblioteca.adaugaCititor(cit2);
    biblioteca.adaugaCititor(cit3);

    biblioteca.afisareCarti();
    biblioteca.afisareCititori();

    cout << "Raport initial:" << endl;
    biblioteca.afisareRaport();

    cout << "Cautare carte dupa titlu:" << endl;
    biblioteca.cautaCarte("Morometii");

    cout << "Test imprumuturi:" << endl;

    biblioteca.imprumutaCarte(2, "Popescu", "Maria");
    biblioteca.imprumutaCarte(3, "Ionescu", "Andrei");
    biblioteca.imprumutaCarte(5, "Popescu", "Maria");
    biblioteca.imprumutaCarte(6, "Marinescu", "Ana");

    cout << endl;

    biblioteca.afisareImprumuturi();
    biblioteca.afisareCititori();

    cout << "Raport dupa imprumuturi:" << endl;
    biblioteca.afisareRaport();

    cout << "Test imprumut carte indisponibila:" << endl;

    biblioteca.imprumutaCarte(2, "Marinescu", "Ana");

    cout << endl;
    cout << "Test returnare carte:" << endl;

    biblioteca.returneazaCarte(3, "Ionescu", "Andrei");

    cout << endl;
    cout << "Test returnare de catre alt cititor:" << endl;

    biblioteca.returneazaCarte(2, "Marinescu", "Ana");

    cout << endl;

    biblioteca.afisareImprumuturi();
    biblioteca.afisareCarti();
    biblioteca.afisareCititori();

    biblioteca.afisareCeaMaiScumpaCarte();
    biblioteca.afisareCelMaiActivCititor();

    cout << "Raport final:" << endl;
    biblioteca.afisareRaport();

    return 0;
}