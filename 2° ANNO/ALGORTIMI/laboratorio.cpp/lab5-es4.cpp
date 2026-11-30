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


    automobile& operator=(const automobile& param);
    bool operator>(const automobile& macchina);
    bool operator==(const automobile& macchina);
};

automobile& automobile::operator=(const automobile& param){
    marca = param.marca;
    modello = param.modello;
    accelerazione = param.accelerazione;
    velocita_massima = param.velocita_massima;
    numero_posti = param.numero_posti;
    return *this;
}

bool automobile::operator>(const automobile& macchina){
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

bool automobile::operator==(const automobile& macchina){
    if(accelerazione == macchina.accelerazione && velocita_massima == macchina.velocita_massima){
        return true;
    }
    

    return false;
}
