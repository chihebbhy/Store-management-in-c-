#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

class Produit
{
private:
    int ProduitId;
    vector<char> ProduitNom;
    vector<char> ProduitCategorie;
    float ProduitPrix;
    int ProduitQuantite;
public:
    Produit():
        ProduitId(0),
        ProduitPrix(0),
        ProduitQuantite(0)
    {}
    Produit(int Id,const vector<char>& Nom,const vector<char>& Categorie,float Prix,int Quantite):
        ProduitId(Id),
        ProduitNom(Nom),
        ProduitCategorie(Categorie),
        ProduitPrix(Prix),
        ProduitQuantite(Quantite)
    {}
    void VendreProduit(const int quantite)
    {
        if(this->ProduitQuantite >= quantite)
            this->ProduitQuantite -= quantite;
    }
    void ReapprovisionnerProduit(const int quantite)
    {
        this->ProduitQuantite += quantite;
    }
    int getId() const
    {
        return this->ProduitId;
    }
    vector<char> getNom() const
    {
        return this->ProduitNom;
    }
    vector<char> getCategorie() const
    {
        return this->ProduitCategorie;
    }
    float getPrix() const
    {
        return this->ProduitPrix;
    }
    int getQuantite() const
    {
        return this->ProduitQuantite;
    }

    void afficher() const
    {
        cout << "Id: " << ProduitId << endl;
        cout << "Nom: ";
        for(char c : ProduitNom)cout<<c;
        cout << endl;
        cout << "Categorie: ";
        for(char c : ProduitCategorie)cout<<c;
        cout << endl;
        cout << "Prix: " << ProduitPrix << endl;
        cout << "Quantite: " << ProduitQuantite << endl;
    }
};

// -------------------------------- FONCTEURS ------------------------------------------

class ChercherParId
{
private:
    int id;
public:
    ChercherParId(const int i): id(i) {}
    bool operator()(const Produit& p) const
    {
        return p.getId() == id;
    }
};
class ChercherParCategorie
{
private:
    vector<char> categorie;
public:
    ChercherParCategorie(const vector<char>& i) : categorie(i) {}
    bool operator()(const Produit& p) const
    {
        return p.getCategorie() == categorie;
    }
};

class TrierParNom
{
public:
    bool operator()(const Produit& p1, const Produit& p2) const
    {
        return p1.getNom() < p2.getNom() ;
    }
};

class TrierParPrix
{
public:
    bool operator()(const Produit& p1, const Produit& p2) const
    {
        return p1.getPrix() < p2.getPrix() ;
    }
};

// fonction pour lire un ligne
vector<char> LireLigneChaine()
{
    vector<char> result;
    char c;
    while ((c = cin.get()) != '\n')
    {
        if(c != '|')
            result.push_back(c);
    }
    return result;
}
int main()
{
    vector<Produit> ProduitsVector;
    map<int,Produit> ProduitsMap;
    set<vector<char>> ProduitsSet;

    FILE* f = fopen("produits.txt","r");
    if(f)
    {
        int id,quantite;
        float prix;
        vector<char> nom,categorie;
        char temp;
        while(!feof(f))
        {
            nom.clear();
            categorie.clear();
            fscanf(f,"%d|",&id); // id|
            while( (temp = fgetc(f)) != '|' && temp != EOF)
            {
                nom.push_back(temp); // id|nom|
            }
            while( (temp = fgetc(f)) != '|' && temp != EOF)
            {
                categorie.push_back(temp); // id|nom|categorie|
            }
            fscanf(f,"%f|",&prix); // id|nom|categorie|prix|
            fscanf(f,"%d\n",&quantite); // id|nom|categorie|prix|quantite
            Produit p(id,nom,categorie,prix,quantite);
            ProduitsVector.push_back(p);
            ProduitsMap.insert({id,p});
            ProduitsSet.insert(categorie);
        }
    }
    int choix = -1;
    while(choix!=0)
    {
        cout << "---------------Gestion d'un magasin---------------\n";
        cout << "0)  Quitter\n";
        cout << "1)  Ajouter un produit\n";
        cout << "2)  Supprimer un produit\n";
        cout << "3)  Afficher tous les produits\n";
        cout << "4)  Recherche un produit par identifiant\n";
        cout << "5)  Trier les produits par nom\n";
        cout << "6)  Trier les produits par prix\n";
        cout << "7)  Afficher les produits disponibles\n";
        cout << "8)  Vendre un produit\n";
        cout << "9)  Reapprovisionner un produit\n";
        cout << "10) Sauvegarder les donnees dans un fichier texte\n";
        cout << endl << "Choix : ";
        cin >> choix;
        while(choix <0 || choix > 10 )
        {
            cout << "Choix invalide! Veuillez reessayer: ";
            cin >> choix;
        }
        switch(choix)
        {
        case 1:
        {

            int id;
            vector<char> nom;
            vector<char> categorie;
            float prix;
            int quantite;

            // Id
            cout << "Id: ";
            cin >> id;
            cin.ignore();
            while(id<0)
            {
                cout<< "Id positive: ";
                cin >> id;
                cin.ignore();
            }

            // Nom
            cout << "Nom: ";
            nom = LireLigneChaine();
            while(nom.size() == 0)
            {
                cout << "Nom non vide: ";
                nom = LireLigneChaine();
            }
            // Categorie
            cout << "Categorie: ";
            categorie = LireLigneChaine();
            while(categorie.size() == 0 )
            {
                cout << "Categorie non vide: ";
                categorie = LireLigneChaine();
            }
            // Prix
            cout << "Prix: ";
            cin >> prix;
            cin.ignore();
            while(prix<0)
            {
                cout << "Prix positive: ";
                cin >> prix;
                cin.ignore();
            }
            // Quantite
            cout << "Quantite: ";
            cin >> quantite;
            cin.ignore();
            while(quantite<0)
            {
                cout<< "Quantite positive: ";
                cin >> quantite;
                cin.ignore();
            }
            Produit p(id,nom,categorie,prix,quantite);
            ProduitsVector.push_back(p);
            ProduitsMap.insert({id,p});
            ProduitsSet.insert(categorie);
        }
        break;
        case 2:
        {
            int toDelete;
            cout << "Identifiant a supprimer: ";
            cin >> toDelete;

            // tester l'existence
            auto p = ProduitsMap.find(toDelete);
            if( p == ProduitsMap.end())
            {
                cout << "L'element n'existe pas " << endl;
                break;
            }
            vector<char> CategorieSupprimer = p->second.getCategorie();

            // supprimer de vector
            ProduitsVector.erase(
                remove_if(ProduitsVector.begin(), // remove_if edour mn begin() lel end() w testi bl ChercherParId w ken true edezz lelement lelekhr w felekhr treturni indice t3 awl w7d t7at mlkhr
                          ProduitsVector.end(),
                          ChercherParId{toDelete}
                         ),
                ProduitsVector.end());

            // supprimer de map
            ProduitsMap.erase(toDelete); // 7atta ken mafamech mouch mochkol

            // on verifie si la categorie existe encore dans vector
            auto i = find_if( // type vector<Produit>::iterator
                         ProduitsVector.begin(),
                         ProduitsVector.end(),
                         ChercherParCategorie{CategorieSupprimer});

            if( i == ProduitsVector.end())
            {
                // supprimer de set
                ProduitsSet.erase(CategorieSupprimer);
            }
        }
        break;
        case 3:
        {
            for(const Produit& p : ProduitsVector)
            {
                cout << "--Produit:" << endl;
                p.afficher();
            }
            break;
        }
        case 4:
        {
            int id;
            cout << "Id a rechercher: ";
            cin >> id ;
            auto p = ProduitsMap.find(id);
            if( p == ProduitsMap.end())
            {
                cout << "Element n'existe pas "<<endl;
            }
            else
            {
                p->second.afficher();
            }
        }
        break;
        case 5:
        {
            sort(ProduitsVector.begin(), ProduitsVector.end(), TrierParNom());
            cout << "Produit trier par nom: \n";
            for(const Produit& p : ProduitsVector)
            {
                cout << "--Produit:" << endl;
                p.afficher();
            }
        }
        break;
        case 6:
        {
            sort(ProduitsVector.begin(), ProduitsVector.end(), TrierParPrix());
            cout << "Produit trier par prix: \n";
            for(const Produit& p : ProduitsVector)
            {
                cout << "--Produit:" << endl;
                p.afficher();
            }
        }
        break;
        case 7:
        {
            for(const Produit& p: ProduitsVector)
            {
                if(p.getQuantite() > 0)
                {
                    cout << "--Produit: " << endl;
                    p.afficher();
                }
            }
        }
        break;
        case 8:
        {
            int idToSell,QuantityToSell;
            cout << "Donner le id du produit a vendre: ";
            cin >> idToSell;
            cout << "Donner la quantite a vendre: ";
            cin >> QuantityToSell;
            auto p = ProduitsMap.find(idToSell);
            if(p == ProduitsMap.end())
            {
                cout << "Produit n'existe pas " << endl;
                break;
            }
            if(p->second.getQuantite() < QuantityToSell)
            {
                cout << "Il y a " << p->second.getQuantite() << "a vendre ( moins que " << QuantityToSell << ")\n";
                break;
            }
            p->second.VendreProduit(QuantityToSell); // vendre fl map
            for(Produit& prod : ProduitsVector)  // vendre fl vector
            {
                if(prod.getId() == idToSell)
                {
                    prod.VendreProduit(QuantityToSell);
                    break;
                }
            }

        }
        break;
        case 9:
        {
            int idToAdd,QuantityToAdd;
            cout << "Donner le id du produit a reapprovisionner: ";
            cin >> idToAdd;
            cout << "Donner la quantite a reapprovisionner: ";
            cin >> QuantityToAdd;
            auto p = ProduitsMap.find(idToAdd);
            if(p == ProduitsMap.end())
            {
                cout << "Produit n'existe pas " << endl;
                break;
            }
            p->second.ReapprovisionnerProduit(QuantityToAdd); // vendre fl map
            for(Produit& prod : ProduitsVector)  // vendre fl vector
            {
                if(prod.getId() == idToAdd)
                {
                    prod.ReapprovisionnerProduit(QuantityToAdd);
                    break;
                }
            }

        }
        break;
        case 10:
        {
            FILE* f = fopen("produits.txt","w");
            if(!f)
            {
                cout << "Error with file! ";
                break;
            }
            // forme d'un produit dans le fichier : id|nom|categorie|prix|quantite
            for(Produit& p : ProduitsVector)
            {
                fprintf(f,"%d|",p.getId());
                for(char c : p.getNom())
                    fputc(c,f);
                fputc('|',f);
                for(char c : p.getCategorie())
                    fputc(c,f);
                fputc('|',f);
                fprintf(f,"%f|%d\n",p.getPrix(),p.getQuantite());
            }
            fclose(f);
            cout << "Sauvegarde terminee" << endl;
        }
        break;
        case 0:
            return 0;

        }
    }
    return 0;
}
