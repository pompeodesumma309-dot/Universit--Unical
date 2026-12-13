# Che cosa sono gli STL container
STL è una libreria standard di C++ che fornisce strutture dati già pronte (chiamata **container**) e algoritmi per usarle.

Un **container** è un "contenitore": un oggetto che contiene una collezione di altri oggetti. Esempi: un array, una lista, una mappa chiave-colore

I container STL si dividono in 3 grandi famiglie:
1. **Sequence containers** -> contengono elementi in una sequenza, cioè un ordine preciso.
2. **Container adaptors** -> non sono container "completi", ma adattatori: usano un container sottostante e offrono un'interfaccia limitata/specializzata.
3. **Associative containers** -> organizzano gli elementi in base a una chiave, non solo per posizione.


# **Sequence containers** 
- array -> accesso diretto
- vector -> accesso diretto
- list -> senza accesso diretto
- forward_list -> senza accesso diretto


### Cosa significa "accesso diretto"?
Significa che posso ottenere l'elemento in posizione i **in tempo costante** , cioè O(1), senza scorrere tutti gli elementi precedenti. In pratica, con array e vector, il computer sa calcolare subito dove si trova l'elemento i: è come se avesse l'indirizzo di base.

Esempio:
```cpp
vector<int> v = {10,20,30,40};
cout<<v[2]; // 30, accesso diretto
```


### Cosa significa "senza accesso diretto"?
Significa che per arrivare all'elemento i devo **partire dall'inizio e scorrere** i nodi uno per uno. Questo costa O(n) nel caso generico. E' il caso di **list** e **forward_list** .


### array built-in
è l'array "classico" del C++:

```cpp
int a[5];
```

Ha dimensione fissa, decisa in compilazione. L'accesso a[i] è diretto O(1). Non può crescere o diminuire.


### Vector
è un array dinamico: può crescere e diminuire durante l'esecuzione. Mantiene gli elementi **contigui in memoria** , quindi l'accesso v[i] è diretto O(1). Quando cresce oltre la capacità, può riallocare un blocco più grande e copiare gli elementi.


### List
È una **lista doppiamente concatenata**: ogni elemento è un nodo che contiene il valore e due puntatori, uno al nodo precedente e uno al successivo. Non è contigua in memoria. Per questo l'accesso all'i-esimo elemento costa O(n): devo seguire i puntatori.


### Forward_list
È una lista **singolarmente concatenata** : ogni nodo ha solo il puntatore al successivo. È più leggere di list, ma posso andare solo avanti.


# Container adaptors

- stack -> LIFO
- queue -> FIFO
- priority_queue

Un **adaptor** è un adattatore: prende un container già esistente (spesso vector o list) e ne espone solo alcune operazioni, con una logica particolare. 

### Stack (pila)
Logica LIFO: l'ultimo elemento inserito è il primo a uscire. Immagina una pila di piatti: metti in cima, togli dalla cima.

Operazioni tipiche:
- push(x) -> aggiunge in cima
- top() -> legge l'elemento in cima
- pop() -> rimuove l'elemento in cima
- empty() -> dice se è vuota
- size() -> numero di elementi

### Queue (coda)
Logica FIFO: il primo elemento inserito è il primo a uscire. Immaginiamo la fila al supermercato.

Operazioni tipiche:
- push(x) -> aggiunge in fondo
- front() -> legge il primo elemento 
- pop()  -> rimuove il primo elemento 
- empty(), size()


### priority_queue
Non è né LIFO né FIFO: estrae sempre l'elemento con **priorità più alta** (di default il massimo). È implementata tipicamente con un heap.


### 4. Associative containers
Gli appunti elencano:
- set
- map
- unordered_set
- unordered_map
Sono contaiener che organizzano gli elementi in base a una **chiave.** 

#### Set 
Insieme di elementi **unici** , ordinati secondo un criterio (di default <). Non permette duplicati.
Esempio:
```cpp
set<int> s = {1,2,3}
```
Contiene 1,2,3 in ordine.

### Map
Mappa **chiave** -> **valore**. Le chiavi sono uniche e ordinate.
Esempio:
```cpp
map<string, int> età; età["Anna"] = 23;
```

### unordered_set e unordered_map
Come **set** e **map**, ma usano una **hash table:** non mantengono l'ordine, ma in media l'accesso/inserimento è O(1). Nei **set/map** ordinati le operazioni costano O(log n).

### Liste: accesso e complessità
**Accesso sequenziale**
In una lista concatenata i nodi non sono uno accanto all'altro in memoria. Ogni nodo contiene il valore e un puntatore al nodo successivo. Quindi per raggiungere il nodo i devo partire dalla testa e fari i passi. Costo O(n).

**Inserimento/cancellazione in un dato punto costa o(1)**
Questo è vero **se ho già il puntatore al punto** dove inserire/cancellare. Perchè? Perchè devo solo cambiare alcuni puntatori, non spostare tutti gli elementi.

**Differenza con vector**
In un vector, gli elementi sono contigui. Se inserisco o cancello in mezzo, devo spostare tutti gli elementi successivi per mantenere la continuità. Costo O(n). Inserimento in fondo (push_back) è O(1) ammortizzato, ma può causare riallocazione.

### Quando usare vector e quando list
**Usiamo vector quando:**
- se ci serve accedere spesso a elementi per indice (v[i]);
- facciamo molti push_back();
- facciamo pochi inserimenti/cancellazioni in mezzo;
- vogliamo memoria contigua e migliore località di cache.

**Usiamo list se:**
- facciamo molti inserimenti/cancellazioni in punti noti;
- la dimensione cambia continuamente;
- non ti serve accesso diretto;


### Codice del nodo e della lista
```cpp
template <class T>
struct Nodo{
    T vinfo;
    Nodo<T> * next;
    Nodo(const T& _v) : vinfo(_v) {next=nullptr;}
};


template <class T>
class my_list{
    Nodo<T> * testa;
public:
    ......
};
```

**Spiegazione di cos'è un nodo in una lista**
Un nodo è un elemento della lista. Ma non è un elemento "semplice" come in un array: è una scatola che contiene due cose:
1. il **valore** che voglio memorizzare (es. un numero, una stringa);
2. **un collegamento** al nodo successivo della lista.
In altre parole: un nodo è come una **casella di una catena**.

**SPIEGAZIONE PROGRAMMA SOPRA**
```cpp 
T vinfo;
```
questo è il **dato** del nodo. Si chiama vinfo. Il suo tipo è T, cioè il tipo generico scelto.

```cpp 
Nodo<T> * next;
``` 
**Questo è il collegamento al nodo successivo**.
Se next vale nullptr, significa che sono arrivato alla fine della lista.


```cpp
Nodo(const T& _v) : vinfo(_v) {next=nullptr;} 
```
questo è il costruttore: la funzione che viene chiamata quando creo un nuovo nodo.
Prende un valore "_v" e :
- mette "_v" dentro vinfo;
- imposta next a nullptr, perchè un nodo appena creato non è ancora collegato a nessuno.


```cpp
Nodo<T> * testa;
```
testa è il puntatore al primo nodo della lista. Se la lista è vuota, testa == nullptr.
Da testa si può raggiungere tutta la lista seguendo i next.



### Codice dello stack
```cpp
template <class T>
class Stack{
private:
    vector<T> s;
public:
    Stack();
    void push(const T& v){s.push_back(v);}
    T top () const {return s.back(); //return s[s.size()-1];}, restituisce l'ultimo elemento
    void pop(){s.pop_back();} // rimuove l'ultimo elemento del vector
    bool empty() const {return s.size()==0;}
    int size() const {return s.size();}
};
```

