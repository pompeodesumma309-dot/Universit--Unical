#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <utility>
using namespace std;

class automobile{
    string marca;
    string modello;
    float accelerazione;
    float velocita_massima;
    int numero_posti;

    public:
    automobile(string _marca, string _modello, float _accelerazione, float _velocita_massima, int _numero_posti) : 
    marca(_marca), modello(_modello), accelerazione(_accelerazione), velocita_massima(_velocita_massima), numero_posti(_numero_posti){}

    automobile(const automobile& param){
        marca = param.marca;
        modello = param.modello;
        accelerazione = param.accelerazione;
        velocita_massima = param.velocita_massima;
        numero_posti = param.numero_posti;
    }


    float get_accelerazione() const{
        return accelerazione;
    }

    float get_velocita_massima() const{
        return velocita_massima;
    }

    string get_marca() const{
        return marca;
    }

    string get_modello() const{
        return modello;
    }

    automobile& operator=(const automobile& param);
    bool operator>(const automobile& macchina)const;
    bool operator<(const automobile& macchina) const;
    bool operator==(const automobile& macchina)const;
    bool operator!=(const automobile& macchina)const;
    bool operator>=(const automobile& macchina) const;
    bool operator<=(const automobile& macchina) const;
};

automobile& automobile::operator=(const automobile& param){
    marca = param.marca;
    modello = param.modello;
    accelerazione = param.accelerazione;
    velocita_massima = param.velocita_massima;
    numero_posti = param.numero_posti;
    return *this;
}

bool automobile::operator>(const automobile& macchina)const{
    if(macchina.velocita_massima < velocita_massima){
        return true;
    } 

    else if (macchina.velocita_massima == velocita_massima){
        if(macchina.accelerazione < accelerazione){
            return true;
        }
    }

    return false;
}

bool automobile::operator==(const automobile& macchina)const{
    if(accelerazione == macchina.accelerazione && velocita_massima == macchina.velocita_massima){
        return true;
    }
    return false;
}

bool automobile::operator!=(const automobile& macchina) const{
    return !(*this == macchina);
}

bool automobile::operator<(const automobile& macchina) const{
    if(macchina.velocita_massima > velocita_massima){
        return true;
    }

    if(macchina.velocita_massima == velocita_massima &&
       macchina.accelerazione > accelerazione){
        return true;
    }

    return false;
}


bool automobile::operator>= (const automobile& macchina) const{
    return (*this > macchina) || (*this == macchina);
}



bool automobile::operator<=(const automobile& macchina) const{
    return (*this < macchina) || (*this == macchina);
}



class Gara{
    vector<automobile> automobili;
    float lunghezza;

    public:
    Gara(float _lunghezza) : lunghezza(_lunghezza){}

    void aggiungiAuto(const automobile& m);
    void ordineArrivo() const;


};

void Gara::aggiungiAuto(const automobile& m){
        automobili.push_back(m);
}


void Gara::ordineArrivo() const{
    vector<pair<float, string>> temp;
    for(int i=0; i<automobili.size(); ++i){

        float T_max = automobili[i].get_velocita_massima() / automobili[i].get_accelerazione();
        float L_max = (automobili[i].get_velocita_massima()*automobili[i].get_velocita_massima())/(2*automobili[i].get_accelerazione());
        float T_tot = T_max + ((lunghezza - L_max) /automobili[i].get_velocita_massima());

        string nome = automobili[i].get_marca() + " "+ automobili[i].get_modello();

        temp.push_back({T_tot, nome});
    }
    sort(temp.begin(), temp.end());

    for(int j=0; j<temp.size(); ++j){
        cout<<"Il tempo e': "<<temp[j].first<<" il nome e marca dell'auto e': "<<temp[j].second<<endl;

    }

}

int main() {
    // 1. Creiamo alcune automobili usando il tuo costruttore
    // (marca, modello, accelerazione, velocita_massima, numero_posti)
    automobile auto1("Ferrari", "F40", 15.0, 320.0, 2);  // Molto veloce, accelera tanto
    automobile auto2("Fiat", "Panda", 5.0, 150.0, 5);    // Lenta, accelera poco
    automobile auto3("Audi", "A4", 10.0, 250.0, 5);      // Via di mezzo

    // 2. Creiamo una gara lunga 1000 metri
    // (Assumo che il tuo costruttore di Gara prenda la lunghezza come float/double)
    Gara gran_premio(1000.0);

    // 3. Aggiungiamo le auto alla gara
    gran_premio.aggiungiAuto(auto1);
    gran_premio.aggiungiAuto(auto2);
    gran_premio.aggiungiAuto(auto3);

    // 4. Facciamo partire la gara e stampiamo i risultati
    cout << "--- ORDINE DI ARRIVO ---" << endl;
    gran_premio.ordineArrivo();

    return 0;
}