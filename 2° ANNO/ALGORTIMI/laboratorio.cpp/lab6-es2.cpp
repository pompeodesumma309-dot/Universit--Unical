#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Persona {
    protected:
    string cf;

    public:
    Persona(const string& _cf) {
        cf = _cf;
    }

    string get_cf() const {
        return cf;
    }

    bool operator==(const Persona& pers) const {
        if(pers.get_cf() == cf){
            return true;
        }

        return false;
    }

    virtual float quantopagoamensa() const{
        return 7.0;
    }
};

class Studente : public Persona{
    private:
    int fascia_reddito;
    int anno_iscrizione;

    public:
    Studente(string _cf, int _fascia_reddito, int _anno_iscrizione) : Persona(_cf), fascia_reddito(_fascia_reddito), anno_iscrizione(_anno_iscrizione){}

    int get_fascia_reddito() const{
        return fascia_reddito;
    }

    int get_anno_iscrizione()const{
        return anno_iscrizione;
    }

    float quantopagoamensa() const override{
        float costo = 0.0;

        if (anno_iscrizione == 4){
            return 6.0;
        }

        switch (fascia_reddito)
        {
        case 0: return costo;
        case 1: return costo = fascia_reddito * 1.5;
        case 2: return costo = fascia_reddito* 1.5;
        case 3: return costo = fascia_reddito * 1.5;
        
        default: return 6.0; 
        }

        
    }




};

class Docente : public Persona{
    private:
    string settore;
    int anni_servizio;

    public:
    Docente (string _cf, string _settore, int _anni_servizio) : settore(_settore), anni_servizio(_anni_servizio), Persona(_cf){}

    string get_settore() const{
        return settore;
    }

    int get_anni_servizio() const{
        return anni_servizio;
    }


    float quantopagoamensa() const override{
        if(anni_servizio<=10){
            return 6.0;
        }

        else if(anni_servizio>10 && anni_servizio<=20){
            return 5.0;
        }

        else if(anni_servizio>20 && anni_servizio<=30){
            return 4.0;
        }

        else{
            return 1.5;
        }
    }   

};


class CassaDellaMensa{
    private:
    float incasso ;

    public:
    CassaDellaMensa() : incasso(0.0){}


    float get_incasso() const{
        return incasso;
    }


    void incasso_tot(const Persona& pers){
        incasso += pers.quantopagoamensa();
    }

};


int main(){
    CassaDellaMensa cassa;

    vector<Persona*> pers;

    pers.push_back(new Studente("CF1", 1,1));
    pers.push_back(new Studente("CF2", 0,4));
    pers.push_back(new Docente("CF3", "Informatica", 15));

    pers.push_back(new Persona("CF4"));

    for(int i=0; i<pers.size(); ++i){
        cassa.incasso_tot(*pers[i]);

        cout<<"Ha pagato: "<<pers[i]->quantopagoamensa()<<" euro"<<endl;
    }

    for (int i=0; i<pers.size(); ++i){
        delete pers[i];
    }

    cout<<cassa.get_incasso()<<endl;

    return 0;
}