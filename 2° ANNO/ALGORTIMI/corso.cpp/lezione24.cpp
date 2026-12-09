## Kernel, esercizio:
Dato un grafo orientato G = <V, E> con n nodi, determinare se G ha un Kernel cioè un sottinsieme W di V tale che:
- nessuna coppia di nodi in W è collegata da un arco
- per ogni nodo v in V-W, esiste un nodo w in W per cui (w,v) è un arco in E

sol -> vector di nodi -> min_val=0, max_val=g.n()-1

```cpp
struct TSol{
    Grafo g;
    vector<int> W;
}

bool canAdd(int x, const TSol& bt){
    if(find(bt.W.begin(), bt.W.end(), x) !=bt.W.end()) return false;

    for(int i=0; i<bt.W.size(); ++i){
        if(bt.g(bt.W[i], x) || bt.g(x, bt.W[i])) return false;
    }

    return true;
}

bool isComplete(const TSol& bt){
    for(int i=0; i<bt.g.n(); ++i){

        if(find(bt.W.begin(), bt.W.end(), i) == bt.W.end()){

            if(!esisteArco(bt, i)){
                return false;
            }
        }
    }
    return true; 
}

//esiste arco restituisce true se esiste almeno un arco in W verso i
bool esisteArco(const TSol& bt, int i){
    for(int j=0; j<bt.W.size(); ++j){
        if(bt.g(bt.W[j], i)) return true;
    }
    return false;
}
```
### COME RISOLVERE UN PROBLEMA CON LA BRUTE FORCE
classe che genera un vector di bool con tutte le combinazioni true/false

```cpp
class Combinazioni{
    vector<bool> v;

public:
    Combinazioni(int n) : v(n,false){}
    vector<bool> first (){v.assign(v.size(), false); return v;}

    vector<bool> next (){
        if(v[0] == false){
            v[0] = true;
        } 
        else{
            v[0] = false;
            int i;
            for(i=1; i<v.size() && v[i]; ++i){
                v[i] = false;
            }
            if(i<v.size()){
                v[i] = true;
            }
        }
        return v;
    }

    bool last(){
        if(find(v.begin(), v.end(), false) !=v.end()) return false;

        return true;
    }
}
```

### Esercizio: The n-queen puzzle
Come faremo la risoluzione:
- add -> push_back
- remove -> pop_back
- next -> x++
- isComplete -> sol.size() == n

```cpp
struct TSol{
    int n;
    vector<int> sol; //indici di colonna
}

bool canAdd(int x, const TSol& bt){
    int currRow = bt.size();
    int currCol = x;

    for(int precRow=0; precRow < currRow; ++precRow){
        int precCol = bt.sol[precRow];

        //controlla zone di attacco
        if (precCol==currCol || (currRow-precRow) == abs(currCol-precCol)) return false;
    }

    return true;
}
```

### ESERCIZIO DA FARE A CASA: SUBSET-SUM
Dato un insieme di numeri interi positivi S=(x1,...,xn), determinare se esiste un sottoinsieme di S, chiamato R, tale che la somma dei numeri in S è esattamente pari a k.



### ESERCIZIO IN CLASSE
```cpp

```