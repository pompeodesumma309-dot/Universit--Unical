# LEZIONE 15
**I CONTAINER STL**

>sequence containers:

- array built-in -> accesso diretto
- vector -> accesso diretto
- list -> senza accesso diretto
- forward_list -> senza accesso diretto

>adaptors:
- stack LIFO (last in first out)
- queue LIFO (first in first out)
- priority_queue

>associative containers:
- set
- map
- unordered_set
- unordered_map

Come possiamo andare a immaginare le liste:
- perdo l'accesso diretto, solo accesso sequenziale
- accesso al generico elemento costa O(n)
- inserire/cancellare un elemento in un dato punto costa O(1)


Quando usare vector e quando list (forward_list):
- vector quando mi serve accesso diretto e non devo fare inserimenti/cancellazioni "in mezzo"
- conviene list quando il numero di elementi aumenta e diminuisce spesso nell'utilizzo (la lista occupa lo spazio strettamente necessario - modulo lo spacio aggiuntivo richiesto dai puntatori)

```cpp
template <class T>
struct Nodo{
    T vinfo;
    Nodo<T> * next;
    Nodo(const T& _v) : vinfo(_v) {next=nullptr;}
}

template <class T>
class my_list{
    Nodo<T> * testa;
public:
    ......

}
```

```cpp
template <class T>
class Stack{
private:
    vector<T> s;
public:
    Stack();
    void push(const T& v){v.push_back(v);}
    T top () const {return s.back(); //return s[s.size()-1];}
    void pop(){s.pop_back();}
    bool empty() const {return s.size()==0;}
    int size() const {return s.size();}
}
```

ESEMPIO:  
Leggere un'espressione matematica (con parentesi tonde) e determinare se l'espressione è ben parantesizzata (ogni parentesi aperta ha una parentesi chiusa nel posto giusto). Stampare anche le posizioni in cui ciascuna coppia di parentesi si apre/chiude.
--> (x+2) * (y/(y+1))






