# Backtracking

Il **backtracking** è una tecnica estremamente utile nella programmazione che cerca di migliorare l'approccio del *brute force* (forza bruta). Invece di generare tutte le possibili soluzioni e verificarle a posteriori, costruisce la soluzione un passo alla volta, scartando (facendo *backtrack*, ovvero tornando indietro) le strade che non portano a una soluzione valida.

## Esempio pratico: n-Colorabilità di una mappa

L'obiettivo è colorare una mappa di `n` colori evitando che due nazioni confinanti abbiano lo stesso colore.

**Sottocaso in analisi:** 3-colorabilità (Rosso, Verde, Blu).

### Soluzione con Brute-Force
Rappresentazione visiva della mappa (o delle adiacenze):

|   |   |
| :---: | :---: |
| **R** | **1** |
| **2** | **6** |
| **3** | **5** |
|   **4**   | |

**Passaggi dell'esplorazione (Brute-Force):**
1. Nazione `1` -> assegno **R**.
2. Nazione `2` -> prova **R** (NO, confina con 1), usa **V**.
3. Nazione `3` -> prova **R** (SI, va bene).
4. Nazione `4` -> prova **R** (NO, confina), usa **V**.
5. Nazione `5` -> prova **R** (NO), prova **V** (NO), usa **B**.
6. Nazione `6` -> prova **R** (NO), prova **V** (NO), prova **B** (NO).

**Backtracking:**
Dato che la nazione 6 non ha colori validi, l'algoritmo capisce che c'è un errore a monte e torna indietro sui suoi passi (*backtrack*).
*   Torna alla Nazione `4` -> prova il colore successivo (**B**).
*   Nazione `5` -> prova **B** (NO), prova **V** (SI).
*   Nazione `6` -> prova **R** (NO), prova **V** (NO), prova **B** (SI, soluzione trovata!).

---

## Ingredienti per un algoritmo di Backtracking

Per scrivere un algoritmo di backtracking ripetibile ed efficiente, bisogna rispondere a queste domande:

### 1. Come rappresento il problema?
Si può usare una matrice di bool o un grafo (orientato/non orientato).
*   **Grafo non orientato `G`**: dove `G(i,j) = true` se la nazione `i` e la nazione `j` confinano; `false` altrimenti.

### 2. Come rappresento la soluzione?
Possibili strutture: vettori, liste, grafi.
*   **Scelta ottimale**: `vector<colore>`
*   Definiamo il tipo: `enum colore = {R=0, V=1, B=2};`
*   `col[i]` indica il colore assegnato alla nazione `i`.

*Rappresentazioni scartate:*
*   `vector<char>` -> **Non va bene**, poco tipizzato e soggetto a errori.
*   `vector<pair<int, char>>` -> **Non va bene**, ridondante (l'indice del vettore rappresenta già la nazione).

### 3. Dominio delle soluzioni (tentativi)
Definisci `MIN_VAL` e `MAX_VAL` in modo che i tentativi della soluzione siano nell'intervallo `[MIN_VAL, MAX_VAL]`.
*   `MIN_VAL = 0` (R)
*   `MAX_VAL = 2` (B)

### 4. Regole di validità della sottosoluzione
Il colore della **nazione** che sto provando (`x`) è in confine con una nazione già colorata con lo stesso colore?
*   *Regola*: Per ogni nazione già colorata, verifica se confina con la nazione `n` corrente. Se confina, il suo colore deve essere diverso da `x`.

### 5. Regola per la soluzione completa
*   Se `col` ha un numero di elementi colorati pari a `G.n()` (il numero totale di nazioni nel grafo), allora la soluzione è completa.

---

## Schema risolutivo (Pseudocodice)

```cpp
bool solve(sol) {
    x = MIN_VAL;
    while(x <= MAX_VAL) {
        if (can_add(x, sol)) {
            add(x, sol); // Aggiungi x alla soluzione
            
            if (isComplete(sol)) return true;
            else if (solve(sol)) return true; // Ricorsione
            
            remove(x, sol); // Se il cammino non è buono, rimuovi (BACKTRACK)
        }
        x = next(x); // Passa al prossimo tentativo
    } 
    return false;
}
```

## Alternative alla rappresentazione della soluzione e problemi:
- vector<"pair<"int, char">> dominio delle sottosol, diventa dominio basato su coppie: <0, R>, <0, V>, <0,B>, <1, R>...<k,B>

## **Codice**:  
struct di supporto per contenere tutto quello che ci serve enum colore = {R=0, V=1, ,B=2};

```cpp
struct Tsol{
    Grafo g; //l'input
    vector<colore> col;
    Tsol(const Grafo& _g) : g(_g) {}
}

bool canAdd(int x, Tsol& sol){
    int n = sol.g.n(); // tutte le nazioni
    int n_colorate = sol.col.size();

    for(int i=0; i<n_colorate; ++i){
        if(sol.g(i, n_colorate) && sol.col[i] == x) return false;
    }

    return true;
}

bool isComplete(Tsol& sol){
    return sol.col.size() == sol.g.n();
}

//attualizziamo la funzione solve:
bool solve(Tsol& btproblem){
    int x=0;

    while(x <= 2){
        if(canAdd(x, btproblem)){
            btproblem.col.push_back(x); //add(x, btproblem);

            if(isComplete(btproblem)) return true;
            else if(solve(btproblem)) return true;
            btproblem.col.pop_back(); // remove(x, sol);

            x++; // x = next(x)
        }

        else x++;
    }
    return false;
}
```

### **Altro esempio: k-Clique**   
Cricca di cardinalità k.  
Dato un grafo orientato G = <V,E> con n nodi, e dato un intero k (k <= n) determinare se G contiene una cricca di cardinalità k.
W è una cricca di cardinalità k.

Come rappresentiamo W?
```cpp
vector<int> W // dove W[i] un nodo in W
// MIN_VAL = 0, MAX_VAL = G.n()-1

vector<bool> W // dove W[i] = true significa il nodo i è in W
// MIN_VAL = false, MIN_MAX = true
```

### Codice:
```cpp
struct Tsol{
    Grafo g; //l'input
    vector<colore> W;
    int k;
    Tsol(const Grafo& _g, int _k) : g(_g), k(_k) {}
}

bool solve(Tsol& btproblem, int starting_node){
    int x = starting_node; //int x=0; -> la usiamo per non fare il controllo su canAdd (primo if)

    while(x <= brproblem.G.n()){
        if(canAdd(x, btproblem)){
            btproblem.W.push_back(x); //add(x, btproblem);

            if(isComplete(btproblem)) return true;
            else if(solve(btproblem)) return true;
            btproblem.W.pop_back(); // remove(x, sol);

            x++; // x = next(x)
        }

        else x++;
    }
    return false;
}

bool canAdd(int x, const TSol& btproblem){
    if(find(btproblem.W.begin(), btproblem.W.end(), x) != btproblem.W.end()) return false;

    for(int i=0; i<btproblem.W.size(); ++i){
        if(!btproblem.G(btproblem.W[i], x)) return false;
    }

    return true;
}

bool isComplete(const TSol& btproblem){
    return btproblem.W.size() == btproblem.k;
}
```

```cpp
struct TSol{
    TipoInput input;
    TipoSoluzione sol;
    TipoSoluzione bestSol;
    bool solved;
}

void solveOpt(TSol& bt){
    x = MIN_VAL;
    while(x <= MAX_VAL){
        if(canAdd(x, bt)){
            add(x, bt);
            if(isComplete(bt)){
                if(!bt.solved){
                    bt.bestSol = bt.sol;
                    bt.solved = true;
                }
                else{
                    if (bt.sol < bt.bestSol){
                        bt.bestSol = bt.sol;
                    }
                }
            }
            else solveOpt(bt);
            remove(x, bt);
            x = next(x);
        
        }else x = next(x);
    }
}
```



