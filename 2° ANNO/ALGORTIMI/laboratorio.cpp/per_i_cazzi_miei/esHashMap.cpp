//Esercizio 1: Data una sequenza di parole (lette da input o passate come vector<string>), stampa:
// 1. per ogni parola distinta, la sua frequenza;
// 2. le k parole più frequenti, in ordine di frequenza decrescente; a parità di frequenza, in ordine alfabetico crescente

#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <utility>
using namespace std;


void stampaFrequenza(const vector<string>& parole, int k){
    unordered_map<string ,int> freq;

    for(const string& parola : parole){
        freq[parola]++;
    }

    for (const auto& [parola, conteggio] : freq){
        cout << parola << " " << conteggio << endl;
    }


    vector<pair<string, int>> v(freq.begin(), freq.end());
    sort(v.begin(), v.end(), [](const auto& a, const auto& b){
        if(a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    for(size_t i=0; i<k && i<v.size();++i ){
        cout<<v[i].first << " " << v[i].second <<endl;
    }


}



int main(){
 


    vector<string> parole = {"ciao", "bastardi", "maledetti", "bastardi"};
    stampaFrequenza(parole, 2);
    return 0;
}