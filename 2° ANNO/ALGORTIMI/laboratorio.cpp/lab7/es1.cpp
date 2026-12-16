#include <iostream>
#include <list>
using namespace std;

class SequenzaList{
    list<unsigned> m_seq;

    public:
    SequenzaList(unsigned dim) : m_seq(dim){}

    unsigned size() const;
    SequenzaList estrai_finestra(unsigned i, unsigned j) const;
    void  inverti_finestra(unsigned i, unsigned j);
};

unsigned SequenzaList::size() const{
    return m_seq.size();
}

SequenzaList SequenzaList::estrai_finestra(unsigned i, unsigned j) const{
    SequenzaList risultato(0);
    
    if (i >= m_seq.size() || i>j) return risultato;

    auto it = m_seq.begin();

    for (unsigned k = 0; k<i; ++k){
        it++;
    }

    for(unsigned z=0; z<(j-i+1); ++z){
        risultato.m_seq.push_back(*it);
        it++;
    }

    return risultato;
}

void  SequenzaList::inverti_finestra(unsigned i, unsigned j){

    if (i >= m_seq.size() || j >= m_seq.size() || i >= j) {
        return; 
    }

    auto it1 = m_seq.begin();
    auto it2 = it1;

    for(unsigned k=0; k<i; ++k){
        ++it1;
    }

    for(unsigned z=0; z<j-i; ++z){
        ++it2;
    }

    for(unsigned z=0; z<(j-i+1)/2; ++z){
        unsigned temp= *it1;

        *it1 = *it2;
        *it2 = temp;

        ++it1;
        --it2;
    }
}
