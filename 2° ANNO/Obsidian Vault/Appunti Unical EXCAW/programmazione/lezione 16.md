# 1. Il problema: cercare un elemento in un insieme

----
Il problema di base è: **dato un insieme/collezione di elementi, voglio trovare un certo elemento** -- per esempio data una matricola, trovare i dati dello studente,

Ci sono due ricerche classiche:
- **Ricerca lineare**: costo O(n), nessun prerequisito.
- **Ricerca binaria**: costo O(log n), ma richiede che i valori siano ordinati e che ci sia accesso diretto.
### Cosa significa O(n), O(log n), O(1)
Queste sono notazioni asintotiche: descrivono **come cresce il costo al crescere di n**, dove n è il numero di elementi.
- O(1): costo **costante**, non dipende da n. Esempio: accedere a array[5].
- O(n): costo **lineare**, nel caso peggiore guardo tutti gli n elementi. Esempio: ricerca lineare.
- O(log n): costo **logaritmico**, cresce molto lentamente. Esempio: ricerca binaria.


### Ricerca lineare
Scorro gli elementi uno per uno finché non trovo quello cercato. Nel caso peggiore guardo tutti gli n elementi, quindi costo O(n). Non serve che i dati siano ordinati.

### Ricerca binaria
Funziona solo se l'array è **ordinato** e posso accedere direttamente alla cella centrale. Confronto l'elemento cercato con quello centrale:
- se è uguale, l'ho trovato;
- se è più piccolo, scarto tutta la metà di destra;
- se è più grande, scarto tutta la metà di sinistra.

Ogni passo dimezza l'intervallo. Quindi dopo circa log_2 n passi ho finito.

Il prerequisito "accesso diretto" significa che posso fare array[centro] in tempo costante. Se avessi una lista concatenata, non potrei "saltare" al centro in O(1).

# 2. Ricerca per chiave e accesso diretto
Una **collezione di coppie** <chiave, valore> significa: ogni elemento ha una **chiave** e un **valore**. La chiave identifica l'elemento; il valore è ciò che voglio recuperare.

Esempio: chiave = matricola, valore = tutti i dati dello studente.

Le chiavi sono **uniche**: a una certa chiave corrisponde al massimo un valore. Non è detto che tutti i valori siano diversi; è la chiave che non si ripete.


### Idea dell'accesso diretto
Se la chiave è già un numero intero piccolo, posso usarla direttamente come **indice in un array**:

tabella[matricola]

Questo è **accesso diretto**: una sola operazione per arrivare alla cella. Costo O(1).
Il requisito è avere una struttura dati costruita apposta: un array indicizzato dalla chiave.


### Svantaggi dell'accesso diretto puro

1. **La chiave deve essere un numero intero**, e non troppo grande.
2. **Lo spazio è proporzionale all'intervallo dei valori possibili**, non al numero effettivo di elementi.

Esempio degli appunti: matricole da 0 a 999999, ma solo 5000 studenti. L’array avrebbe un milione di celle, quasi tutte vuote. Spreco enorme di memoria.

Quindi l’accesso diretto è velocissimo, ma spesso spreca spazio.

# 3. Il caso del codice fiscale: serve una funzione hash

Il codice fiscale indentifica uno studente. ma non è un numero. Quindi non posso fare:

tabella[codice_fiscale]

L'idea è convertirlo in un numero con una **funzione di hash**.

### Cosa è una funzione hash
Una funzione hash prende una chiave e restituisce un numero interno non negativo:

Cioè: dato un CF, una matricola, una stringa, ecc., produce un numero che usarò come indice.

### Due strategia estreme

1. **Conversione completa**
   Combino tutte le informazioni, per esempio interpretando il CF come un numero in una certa base. Ogni CF diverso produce un numero diverso.
   - **Vantaggio**: nessuna collisione, valori tutti diversi.
   - **Svantaggio**: il numero è enorme; servirebbe una tabella gigantesca.

 1. **ASCII pesato per posizione**

Produco numeri più piccoli.

- **Vantaggio**: meno spazio.
    
- **Svantaggio**: possono esserci **collisioni**, cioè chiavi diverse che producono lo stesso indice.
    

Una **collisione** è esattamente questo: due chiavi distinte k1≠k2k1​=k2​ danno lo stesso valore hash fh(k1)=fh(k2)fh​(k1​)=fh​(k2​).

## Tabelle hash e `std::unordered_map`

Le **tabelle hash** sono strutture dati per implementare **container associativi**: contenitori in cui accedo tramite una coppia ⟨chiave,valore⟩. A ogni valore è associata una chiave.


### Funzione hash: perfetta e non perfetta

Data una funzione hash fhfh​, con due chiavi distinte k1≠k2k1​=k2​:

- **Funzione hash perfetta**: fh(k1)≠fh(k2)fh​(k1​)=fh​(k2​) sempre. Nessuna collisione. Ricerca e inserimento in O(1)O(1) garantito.
    
- **Funzione hash non perfetta**: può capitare fh(k1)=fh(k2)fh​(k1​)=fh​(k2​). Allora c’è collisione e serve una strategia di risoluzione.


### Chaining: liste di collisione

Con il **chaining**, ogni cella/bucket della tabella contiene una **lista collegata**.

- Se più chiavi producono lo stesso indice ii, finiscono tutte nella lista del bucket ii.
    
- La lista può essere:
    
    - **vuota**: lunghezza 00;
        
    - **massima**: lunghezza nn, se tutti gli nn elementi collidono sullo stesso bucket.
        

Per cercare una chiave: calcolo l’indice, vado al bucket, scorro la lista.



### Spiegazione chaining
Immaginiamo una tabella come **un array di cassette** (bucket). Ogni cassetta non contiene un solo elemento, ma una **lista concatenata**. Quando due chiavi diverse finiscono nella stessa cassetta, non si "pestano i piedi": si mettono entrambe nella lista di quella casetta.

#### Inserimento
Per inserire una chiave _k_:
1. calcolo l'indice i = h(k) mod m;
2. vado al bucket i;
3. inserisco la coppia <k, v> **in testa** alla lista di quel bucket (con push_front).

L'inserimento in testa costa O(1): non devo scorrere la lista, aggiungo subito davanti.

#### Ricerca
Per cercare una chiave _k_:
1. calcolo l'indice i = h(k) mod m;
2. vado al bucket i;
3. **scorro la lista** di quel bucket confrontando le chiavi finché non trovo k (successo) o finisco la lista (insuccesso).


#### Perché il caso peggiore è O(n)
Se tutte le n chiavi finiscono nello stesso bucket, quel bucket ha una lista di n elementi. Cercare l'ultimo elemento (o cercare una chiave assente) significa scorrere tutti gli n elementi: O(n). 


#### Perché in media è O(1)
Se la funzione hash destribuisce bene le chiavi, gli elementi si spargono uniformemente tra gli m bucket. La lunghezza media di una lista é:
				fc = n / m

### Fattore di carico e costi medi
Cosa è fc
fc = n / m -> numero di elementi effettivi inseriti nella tabella/ numero di bucket

è un **numero puro**, senza unità: è un rapporto. Misura **quanto è piena la tabella**.


#### Cosa rappresenta concretamente
fc è la **lunghezza media delle liste di collisione** (con il chaining), nell'ipotesi che la funzione hash distribuisca uniformemente le chiavi tra i bucket.




### Cos'è un bucket
Bucket è semplicemente una cella dell'array che costituisce la tabella hash. è un sinonimo di cella, posizione.

**Bucket = una posizione dell'array della tabella hash.**

#### Perché si chiama bucket e non "cella"
Perché in una tabella hash ogni cella non contiene un solo elemento, ma **un contenitore di elementi**: una lista. L'immagine è quella di un secchio in cui si "buttano" tutti gli elementi che finiscono in quella posizione. Da qui "bucket".

#### L'immagine concreta
Immagina la tabella hash come un **armadietto con m cassetti numerati da 0 a m-1**.
- Ogni cassetto è un bucket.
- **Il numero del cassetto** è l'indice del bucket.
- Dentro ogni cassetto c'è una lista (una catena) di elementi.

#### Esempio con m = 5 bucket

bucket 0: [ ]                       ← cassetto 0, lista vuota
bucket 1: [ ]                       ← cassetto 1, lista vuota
bucket 2: [17] → [22] → [7] → [12]  ← cassetto 2, lista con 4 elementi
bucket 3: [3]                       ← cassetto 3, lista con 1 elemento
bucket 4: [ ]                       ← cassetto 4, lista vuota


#### Bucket e indice: due cose da non confondere
- **indice del bucket** = il numero della cella, da 0 a m-1. Nel chaining è il risultato di h(chiave) mod m.
- **contenuto del bucket** = la liste di elementi che hanno quell'indice.

### La regola: ogni chiave ha al massimo un valore
Questo resta vero **sempre**, anche con il chaining:
- una chiave k identifica **al massimo un valore**. Non puoi avere due elementi con la stessa chiave e valori diversi.

#### Il chaining: più elementi nello stesso bucket, ma con chiavi diverse
Nel chaining, un bucket può contenere più **elementi**, ma quegli elementi hanno **chiavi diverse** che, per caso, producono lo stesso indice hash.

Riprendi l'esempio:

```text

bucket 2: [17] → [22] → [7] → [12]
```

Qui ci sono **4 elementi** nello stesso bucket, ma le chiavi sono **4 chiavi distinte**: 17, 22, 7, 12. Ognuna ha il suo valore. Nessuna chiave è ripetuta. Sono finite tutte nello stesso bucket perché:

17 mod 5=22 mod 5=7 mod 5=12 mod 5=2

Cioè: **chiavi diverse → stesso indice → stessa lista**. Questo è il chaining. La lista contiene elementi con chiavi diverse, non lo stesso elemento ripetuto.


### Il modulo m
#### Cosa è il modulo (operazione)
Il **modulo** (o "resto") è il resto della divisione intera. Si scrive % in C++ e mod in matematica.

a mod m = resto della divisione di a per m

#### Perché serve nella tabella hash
La funzione hash h(chiave) produce un numero **potenzialmente enorme**. Per esempio, con la conversione ASCII pesata, un codice fiscale può produrre numeri nell'ordine di milioni o miliardi. Ma la tabella ha solo m bucket, cioè m celle, con indici valida da 0 a m-1.

**Non posso usare un numero enorme come indice**: la tabella non ha cosi tante celle. Devo **ridurlo** a un indice valido. Il modulo fa esattamente questo:

indice = h(chiave) mod m

Questa è la garanzia che mi serve: qualunque sia il numero prodotto dalla hash, il modulo lo "schiaccia" nell'intervallo degli indici validi della tabella.

#### Perché m primo aiuta
Se m ha fattori comuni con la struttura delle chiavi, alcune celle si riempiono più di altre.
Esempio: se m = 10 e le chiavi sono tutti numeri pari, allora k mod 10 sarà sempre pari (0,2,4,6,8): i bucket dispari restano vuoti quelli pari si riempiono il doppio.
Distribuzione sbilanciata.


# Parte 2

### Esercizio archivio di studenti
#### L'indice
Un **indice** è una struttura dati **ausiliaria** che associa una chiave (matricola, CF) alla **posizione** dell'elemento nell'archivio. Non contiene lo studente: contiene solo un numero la posizione.

```text
archivio:  [0] Studente A   [1] Studente B   [2] Studente C   ...
indice_matricola:  "12345" → 0
                   "67890" → 1
                   "11111" → 2
```

Per trovare lo studente con matricola "67890":
1. cerco "67890" nell'indice -> ottengo 1;
2. vado in archivio[1] -> trovo lo studente.

Il passo 1 costa O(1) medio se l'indice e una tabella hash. Il passo 2 è accesso diretto a un vector, O(1). Quindi la ricerca è O(1) medio, invece di O(n).

### Due indici, due chiavi
```cpp
map<int, int> indice_matricola;              // matricola → posizione
unordered_map<string, int> indice_cf;        // CF → posizione
```

- indice_matricola usa map (albero bilanciato, chiavi ordinate, ricerca O(log n)).
- indice_cf usa unordered_map (tabella hash, nessun ordine, ricerca O(1)).


```cpp
indice_matricola[archivio[i].matricola] = i;
```

Questa riga fa due cosa insieme:
- **Se la chiave non esiste**, operator[] la **crea** con valore di default (0 per int) e restituisce un riferimento a quel valore. Poi l'assegnazione = 1 lo imposta a i.
- **Se la chiave esiste già**, operator[] restituisce un riferimento al valore esistente e lo sovrascrive con i.


```cpp
if (indice_matricola.find(m) != indice_matricola.end())
```

- **find(m)** restituisce un **iteratore** all'elemento con chiave m, se esiste; altrimenti restituisce end().
- **end()** è un iteratore speciale che indica "oltre l'ultimo elemento": non punto a un elemento valido.
- Quindi il confronto **!= end()** significa "non ho trovato la chiave".

Questo è il modo**corretto** di cercare una chiave in una mappa senza creare chiavi per sbaglio.


```cpp
for (auto it = indice_matricola.begin(); it != indice_matricola.end(); ++it);
```

Scorre tutti gli elementi della mappa:
- begin() è l'iteratore al primo elemento;
- end() è "oltre l'ultimo";
- ++it passa al successivo; 
- it -> first è la chiave, it -> second è il valore. 

Per **map**, l'ordine di scorrimento è **crescente per chiave** (perché è un albero bilanciato).
Per **unordered_map**, l'ordine è **arbitrario** (dipende della hash).


#### map vs unordered_map in questo esempio
- **indice_matricola** è map<int, int>: chiavi ordinate, ricerca O(log n), scorrimento in ordine.
- **indice_cf** è **unorderd_map<string, int>**: nessun ordine, ricerca O(1) medio, scorrimento arbitrario.

Per un indice, **unordered_map** è di solito la scelta migliore per la velocità. Map si usa se ti serve scorrere le chiavi in ordine (es. "stampa tutte le matricole in ordine crescente").


### Indicizzare con qualunque tipo: l'idea delle matrici "con chiavi"

##### Il problema
Una **matrice** è una tabella a due dimensioni. In C++ si rappresenta con:

```cpp
vector<vector<int>> mat;
```

- **mat** è un vector di vector.
- **mat[i]** è la riga i: un vector int.
- **mat[i]-[j]** è l'elemento alla riga i, colonna j.

Gli indici i e j sono **interi** da 0 a rows-1 e o a cols-1.

#### L'idea: indici che non sono interi
Gli appunti si chiedono: **e se volessi usare stringhe come indici?** Per esempio, una matrice delle distanze tra città:

```cpp
distanze["cosenza"]["roma"]   // vorrei scrivere questo
```

Qui gli "indici" non sono numeri, ma nomi di città. Non posso usare vector<vector<int'>>, perché il vector si indicizza con interi.

#### La soluzione: una mappa con chiave composta
Uso una **unordered_map** la cui **chiave** è una **coppia** (città di partenza, città di arrivo) e il **valore** è la distanza:

```cpp
unordered_map<pair<string, string>, int> distanze;
distanze[{"cosenza", "roma"}] = 500;
```

Questo funzione concettualmente, ma c'è un problema tecnico: unordered_map ha bisogno di una **funzione hash** per il tipo di chiave. Per pair<string, string> non esiste una **hash** standard. Quindi dobbiamo **fornirla noi**. E' esattamente quello che fa la **SparseMatrix**.

#### Matrice sparse con tabella hash
##### Cos'è una matrice sparsa
Una **matrice sparsa** è una matrice in cui **la maggior parte delle celle è zero** ( o un valore "di default"). Solo poche celle hanno valori significativi.

Esempio: una matrice 1000x1000 (un milione di celle) in cui solo 500 celle hanno valori diversi da zero. Se la memorizzi come vector<vector<int'>>, occupi un milione di interi anche se 999.500 sono zeri inutili. Spreco enorme.

#### Soluzione 1: vector di liste

```cpp
vector<list<pair<int, Tipoval>>> 
```

L'idea: per ogni riga, una liste di coppie (colonna, valore), solo per le colonne non nulle. Le colonne a zero non compaiono.


#### Soluzione 2: tabella hash con chiave (riga, colonna)
Uso una **unordered_map** con chiave **pair<int, int>** (riga, colonna) e valore il contenuto della cella. Solo le celle non nulle sulla mappa.

```cpp
unordered_map<pair<int,int>, T, PairHash> m;
```
 
- chiave: (r, c);
- Valore: il contenuto della cella
- Se una cella non è nella mappa, il suo valore è zero (default).

Questo è il senso della **SparseMatrix**.


#### Spiegazione del programma SparseMatrix

```cpp
struct PairHash {
    int operator()(const pair<int, int> &p) {
        return p.first + 31 * p.second;
    }
};
```

Questo è un functor: una struct che definisce **operator()**, cioè si comporta come una funzione. **PairHash ph; ph({2,3}) restituisce 2 + 31 x 3 = 95**

Serve perchè **unordered_map** ha bisogno di una funzione hash per la chiave. Per pair<int, int> non c'è una hash standard, quindi gliela forniamo noi come terzo parametro del template:

```cpp
unordered_map<pair<int,int>, T, PairHash> m;
//            chiave,        valore, hash
```

La formula di prima è una combinazione lineare dei due interi. Il 31 è un numero primo dispari scelto per "mescolare" bene i valori. Non è una hash perfetta (due coppie diverse possono dare lo stesso risultato), ma distribuisce ragionevolmente.


