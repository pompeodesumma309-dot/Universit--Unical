#include <iostream>
#include <string>
#include <vector>
using namespace std;

class automobile{
    string marca;
    string modello;
    float accelerazione;
    float velocita_massima;
    int numero_posti;

    public:
    automobile(string _marca, string _modello, float _accelerazione, float _velocita_massima, int _numero_posti, vector<int> _v) : 
    marca(_marca), modello(_modello), accelerazione(_accelerazione), velocita_massima(_velocita_massima), numero_posti(_numero_posti){}

    automobile(const automobile& param){
        marca = param.marca;
        modello = param.modello;
        accelerazione = param.accelerazione;
        velocita_massima = param.velocita_massima;
        numero_posti = param.numero_posti;
    }


    float get_accelerazione(){
        return accelerazione;
    }

    float get_velocita_massima(){
        return velocita_massima;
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
    return *this > macchina;
}

bool automobile::operator>=(const automobile& macchina) const{
    if(velocita_massima > macchina.velocita_massima){
        return true;
    }

    else if(velocita_massima == macchina.velocita_massima && accelerazione >= macchina.accelerazione){
        return true;
    }

    return false;
}

bool automobile::operator>=(const automobile& macchina) const{
    return (*this > macchina) || (*this ==macchina);
}



bool automobile::operator<=(const automobile& macchina) const{
    return (*this < macchina) || (*this == macchina);
}


bool automobile::operator<=(const automobile& macchina) const{
    if(velocita_massima < macchina.velocita_massima){
        return true;
    }

    else if(velocita_massima == macchina.velocita_massima && accelerazione <= macchina.accelerazione){
        return true;
    }

    return false;
}

class Gara{
    vector<automobile> automobili;
    float lunghezza;

    public:
    Gara(float _lunghezza) : lunghezza(_lunghezza){}

    void aggiungiAuto(const automobile& m);
    void ordineArrivo();


};

void Gara::aggiungiAuto(const automobile& m){
        automobili.push_back(m);
}


void Gara::ordineArrivo(){
    vector<pair<float, string>> temp;
    for(int i=0; i<automobili.size(); ++i){
        float T_max = ;
    }

}