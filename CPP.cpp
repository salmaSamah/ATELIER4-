// EXERCICE 1
1. Classe de base : Ressource
#include <iostream>
#include <string>
using namespace std;

class Ressource {
protected:
    int id;
    string titre;
    string auteur;
    int annee;

public:
    Ressource(int i, string t, string a, int an) : id(i), titre(t), auteur(a), annee(an) {}

    virtual void afficherInfos() const {
        cout << "ID: " << id << ", Titre: " << titre 
             << ", Auteur: " << auteur << ", Annee: " << annee << endl;
    }

    virtual void telecharger() const {
        cout << "Telechargement generique de la ressource..." << endl;
    }

    int getId() const { return id; }
    string getTitre() const { return titre; }
    string getAuteur() const { return auteur; }
    int getAnnee() const { return annee; }

  
    bool operator==(const Ressource& r) const {
        return this->id == r.id;
    }

    virtual ~Ressource() {}
};

2. Classes dérivées : Livre, Magazine, Video 

class Livre : public Ressource, public Telechargeable {
    int nbPages;

public:
    Livre(int i, string t, string a, int an, int n)
        : Ressource(i, t, a, an), nbPages(n) {}

    void afficherInfos() const override {
        cout << "[Livre] ";
        Ressource::afficherInfos();
        cout << "Nombre de pages: " << nbPages << endl;
    }

    void telecharger() const override {
        cout << "Telechargement du livre '" << titre << "' en format PDF..." << endl;
    }
};

class Magazine : public Ressource, public Telechargeable {
    int numero;

public:
    Magazine(int i, string t, string a, int an, int num)
        : Ressource(i, t, a, an), numero(num) {}

    void afficherInfos() const override {
        cout << "[Magazine] ";
        Ressource::afficherInfos();
        cout << "Numero: " << numero << endl;
    }

    void telecharger() const override {
        cout << "Telechargement du magazine '" << titre << "' en format ePub..." << endl;
    }
};

class Video : public Ressource, public Telechargeable {
    int duree;

public:
    Video(int i, string t, string a, int an, int d)
        : Ressource(i, t, a, an), duree(d) {}

    void afficherInfos() const override {
        cout << "[Video] ";
        Ressource::afficherInfos();
        cout << "Duree: " << duree << " minutes" << endl;
    }

    void telecharger() const override {
        cout << "Telechargement de la video '" << titre << "' en format MP4..." << endl;
    }
};

3. Classe Telechargeable

class Telechargeable {
public:
    virtual void telecharger() const {
        cout << "Telechargement via interface Telechargeable..." << endl;
    }

    void afficherMessage() const {
        cout << "Cette ressource est disponible en telechargement." << endl;
    }

    virtual ~Telechargeable() {}
};

4. Classe Mediatheque

class Mediatheque {
    vector<Ressource*> ressources;

public:
    void ajouterRessource(Ressource* r) {
        ressources.push_back(r);
    }

    void afficherRessources() const {
        cout << "\n--- Liste des ressources ---\n";
        for (auto r : ressources)
            r->afficherInfos();
    }

    void rechercher(const string& titre) const {
        cout << "\nRecherche par titre : " << titre << endl;
        for (auto r : ressources)
            if (r->getTitre() == titre)
                r->afficherInfos();
    }

    void rechercher(int annee) const {
        cout << "\nRecherche par annee : " << annee << endl;
        for (auto r : ressources)
            if (r->getAnnee() == annee)
                r->afficherInfos();
    }

    void rechercher(const string& auteur, int annee) const {
        cout << "\nRecherche par auteur et annee : " << auteur << " / " << annee << endl;
        for (auto r : ressources)
            if (r->getAuteur() == auteur && r->getAnnee() == annee)
                r->afficherInfos();
    }

    ~Mediatheque() {
        for (auto r : ressources)
            delete r;
    }
};

5. Fonction main()

int main() {
    Mediatheque m;

    Livre* l1 = new Livre(1, "C++ Moderne", "Bjarne Stroustrup", 2015, 950);
    Magazine* m1 = new Magazine(2, "Science & Vie", "Redaction S&V", 2022, 330);
    Video* v1 = new Video(3, "Apprendre UML", "OpenClassrooms", 2020, 45);

  
    m.ajouterRessource(l1);
    m.ajouterRessource(m1);
    m.ajouterRessource(v1);

    m.afficherRessources();

   
    cout << "\n--- Test telechargement ---\n";
    l1->Telechargeable::afficherMessage();
    l1->telecharger(); 

   
    m.rechercher("Science & Vie");
    m.rechercher(2020);
    m.rechercher("Bjarne Stroustrup", 2015);

  
    cout << "\n--- Test operateur == ---\n";
    cout << ((*l1 == *m1) ? "Egaux" : "Differents") << endl;

    return 0;
}
