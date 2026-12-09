#include <iostream>
#include <vector>
using namespace std;

class VettoreRedistribuito : public vector<unsigned>{
    unsigned acc;

    public:
    
    VettoreRedistribuito() : vector<unsigned>(), acc(32){} 

    unsigned get_acc() const{
        return acc;
    }

    unsigned get_size() const{
        return vector<unsigned>::size();
    }
    
    void inserisci_valori(unsigned num){

        if(num > 0 && num%2==0){
            while(num%2==0 && num > 0){
                acc+= num / 2;
                num /=2;

            }
            vector<unsigned>::push_back(num);
        }
        

        else if(num%2!=0 && acc>=2){
            acc-=2;
            num+=2;
            vector<unsigned>::push_back(num);
        }

        else {
            if(num == 0){
                vector<unsigned>::push_back(acc);
                acc = 0;
            }
        }
    }

    unsigned ritrova(int i);


};

unsigned VettoreRedistribuito::ritrova(int i){
    if (i >=0 && i<vector<unsigned>::size()){
        unsigned temp = vector<unsigned>::at(i);
        vector<unsigned>::at(i) = acc;
        acc = temp;
    }

    return acc;
}