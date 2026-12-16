#include <iostream>
#include <vector>
#include <list>
#include <utility>
using namespace std;

class TabellaHash{
    vector<list<pair<unsigned, bool>>> T;

    public:
    TabellaHash(unsigned m) {
        T.resize(m);
    }

    unsigned hash(unsigned key) const{
        return key % T.size();
    }
        
    bool insert(unsigned k, bool v){
        unsigned indice = hash(k) % T.size();

        for(auto& elem : T[indice]){
            if (elem.first == k){
                elem.second = v;
                return false;
            }
              
        }

        T[indice].push_front({k,v});
        return true;
    }

    bool find(unsigned k, bool& out) const{
        unsigned indice = hash(k);

        for(const auto& elem : T[indice]){
            if(elem.first == k){
                out = elem.second;
                return true;
            }
        }
        return false;
    }



};
