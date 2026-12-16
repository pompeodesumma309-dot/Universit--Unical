#include <iostream>
#include <vector>
#include <list>
using namespace std;

class Paziente{
    public:
    unsigned id;
    unsigned eta;
    string codice;

    Paziente(unsigned _id, unsigned _eta, const string& _codice){
        id = _id;
        eta = _eta;

        if(_codice == "ROSSO"){
            codice = 1;
        }

        else if (_codice == "GIALLO"){
            codice = 2;
        }

        else if(_codice == "VERDE"){
            codice = 3;
        }
    }



    bool operator<(const Paziente& other){
        if (codice != other.codice){
            return codice > other.codice;
        }

        else if(eta != other.eta){
            return eta < other.eta;
        }

        return false;
    }

    bool operator==(const Paziente& other){
        return id == other.id;
    }
};


class CodaProntoSoccorso{
    private:
    list <Paziente* >queue;
    
    public:

    bool arrivo(Paziente* p){
        auto it = queue.begin();
        while(it != queue.end()){
            if((*it)->.getId() == (*p).getId()){
                return false;
            }
            it++;
        }

        it = queue.begin();
        while(it != queue.end()){
            if(*(*it) < *p){
                queue.insert(it, p);
                return true;
            }
            it++;
        }

        queue.insert(it,p);
    }

    Paziente* visitaProssimo(){

        if(queue.empty()) return nullptr;

        Paziente* tmp = queue.back();

        if (tmp != nullptr){
            queue.pop_back();
        }

        return tmp;
    }

    Pa
};


class CodaProntoSoccorso{
    vector<Paziente> sala_attesa;

    public:

    bool arrivo(Paziente* p){
        
        for(int i=0; i<sala_attesa.size(); ++i){

            if(p->id == sala_attesa[i].id){
                return false;
            }
        }    

        for(int i=0; i<sala_attesa.size(); ++i){

            if(p->codice == "ROSSO" && sala_attesa[i].codice != "ROSSO"){
                sala_attesa.push_back(*p);
            }

            else if(p->codice == "GIALLO" && sala_attesa[i].codice != "GIALLO"){
                sala_attesa.push_back(*p);
            }

            else if(p->codice == "VERDE" && sala_attesa[i].codice != "VERDE"){
                sala_attesa.push_back(*p);
            }

            else if (p->codice == sala_attesa[i].codice){

            }


        }
    }

};