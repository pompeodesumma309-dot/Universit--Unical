#include <iostream>
#include <string>
#include <algorithm>
#include <utility>
#include <vector>
using namespace std;

class Veicolo {
    protected:
    string targa;
    double prezzo;
    string marca;

    public:
    Veicolo(string t, double p, string m) {
        targa = t;
        prezzo = p;
        marca = m;
    }

    Veicolo(const Veicolo& v) {
        targa = v.targa;
        prezzo = v.prezzo;
        marca = v.marca;
    }

    string get_targa() const {
        return targa;
    }

    double get_prezzo() const {
        return prezzo;
    }

    string get_marca() const {
        return marca;
    }

    virtual double prezzo_finale() const = 0;
};

class Auto : public Veicolo{
    public:
    Auto(string t, double p, string m) : Veicolo(t, p, m) {}

    double prezzo_finale() const override{
        double sconto = (prezzo * 25) / 100;
        return prezzo - sconto;
    }



};


class Moto : public Veicolo{
    public:
    Moto(string t, double p, string m) : Veicolo(t, p, m) {}

    double prezzo_finale() const override{
        double sconto = (prezzo * 15) / 100;
        return prezzo - sconto;
    }


};


int main(){
    vector<Veicolo*> veicoli;

    string targa_input;
    double prezzo_input;
    string marca_input;
    int dim;
    int scelta;

    cout<<"Quanti veicoli vuoi inserire: "<<endl;
    cin>>dim;

    for (int i=0; i<dim; ++i){
        
        cout<<"Inserisci la targa del veicolo: "<<endl;
        cin>>targa_input;

        cout<<"Inserisci il prezzo del veicolo: "<<endl;
        cin>>prezzo_input;

        cout<<"Inserisci la marca del veicolo: "<<endl;
        cin>>marca_input;

        cout<<"Che tipo di veicolo e': "<<endl;
        cout<<"1 per Auto, 2 per Moto"<<endl;
        cin>>scelta;

        if(scelta ==1){
            veicoli.push_back(new Auto(targa_input, prezzo_input, marca_input));
        }

        else if(scelta ==2){
            veicoli.push_back(new Moto(targa_input, prezzo_input, marca_input));
        }
        
    }

    sort(veicoli.begin(), veicoli.end(), [](Veicolo* a, Veicolo* b){
        return a->prezzo_finale() < b-> prezzo_finale();
    });
    

    for(int i=0; i<veicoli.size(); ++i){
        cout<<"La targa del veicolo e': "<<veicoli[i]->get_targa()<<", il prezzo e': "<<veicoli[i]->prezzo_finale()<<", il modello e': "<<veicoli[i]->get_marca()<<endl;
    }


    for(int i=0; i<veicoli.size(); ++i){
        delete veicoli[i];
    }    


    return 0;
}