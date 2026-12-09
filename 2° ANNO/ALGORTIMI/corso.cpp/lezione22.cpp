# Appunti — Brute Force e Programmazione Dinamica

## Brute Force

Consiste nel costruire **tutti i sottoinsiemi** possibili degli oggetti.

È una strategia **esaustiva**:

- si enumerano tutte le soluzioni candidate;
- si sceglie quella migliore.

---

## Programmazione Dinamica (DP)

Va intesa come una **pianificazione** della soluzione:

- non si risolve lo stesso problema più volte;
- si organizzano i calcoli in modo efficiente.

### Differenza con Divide et Impera

| Approccio | Strategia | Sotto-problemi risolti |
|---|---|---|
| **Divide et Impera** | **Top-down** | Solo quelli effettivamente necessari |
| **Programmazione Dinamica** | **Bottom-up** | **Tutti** i sotto-problemi |

Nella **Programmazione Dinamica**:

- si parte dalle **sotto-soluzioni più piccole**;
- queste vengono usate come base per costruire **soluzioni più grandi**;
- tutti i sotto-problemi vengono risolti.

### Quando si usa la Programmazione Dinamica

Si utilizza quando **tutti i sotto-problemi sono necessari** per costruire la soluzione finale.

- tutte sotto-soluzioni utili.
- problemi sconponibili.
- molto utile in problemi di ottimizzazione -> composizione delle sottosoluzioni 
  - ottimo globale dipende dagli ottimi delle sotto-soluzioni e non da subottimi 

### Caso estremo / situazione tipica

La soluzione dello **stesso sotto-problema può essere utile più volte**.

In questi casi la DP evita di ricalcolare più volte la stessa cosa, memorizzando i risultati già ottenuti tramite:

- **memoizzazione**;
- **tabulazione**.



**ESEMPIO:**
MOLTIPLICAZIONE DI n MATRICI  
Abbiamo n matrici da calcolare: M1xM2xM3...xMix....Mn

Andiamo a moltiplicare la prima riga della prima matrice x la prima colonna della seconda matrice.

è rilevante l'ordine -> parentesizzazione

**Un possibile ordinamento:**
- M₁ × (M₂ × (M₃ × M₄))
- (M₁ × M₂) × (M₃ × M₄)

SOTTO-PROBLEMA: calcolo del costo minimo 
- $M_{on}$ 
- $M_{ij}$ -> costo min per moltiplicazione 

Andiamo a scrivere il codice:
```cpp
int minProdottoMatrici(const vector<int>& r, int n){
    vector<vector<int>> m(n, vector<int>(n));

    for(int v=1; v<n-1; v++){
        for(int i=0; i<n-v; ++i){
            
            int j = i+v;
            int k=i;
            m[i][j] = m[i][k] + m[k+1][j] + r[i] * r[k+1] * r[j+1];

            for (int k = i+1; k<j; k++){
                int mTemp = m[i][k] + m[k+1][j] + r[i] * r[k+1] * r[j+1];
                m[i][j] = min(mTemp, m[i][j]);

            }
        }
    }
    return m[0][n-1];
}
```

### PROBLEMA DI KNAPSACK 0-1 CON PROGRAMMAZIONE DINAMICA
Dati n oggetti {O1,...,On} ed una capacità massima W

definiamo con S(i, w) (con 1 <= i <= n) il sottoproblema in cui il ladro piò scegliere gli oggetti nell'insieme {o1,...,0i} avendo una capacità residua pari a w con i<=w<=W ( W è un input del problema)

Soluzione al problema originario: S(n,W)

**Casi banali**:
- Quando non ho oggetti -> S(0,w) ; S(i,0) non posso scegliere oggetti

**Casi generali**: i, w>0
- wi > w -> oi non può essere inserito, risolvi S(i-1, w)
- wi <= w -
   - scelgo di prendere Oi e risolvo S(i-1, w-wi)
   - scelgo di lasciare Oi e risolvo S(i-1, w)    
   -> **scelgo la soluzione con valore massimo**

v(i,w) indica il valore ottimo del sottoproblema {O1,...,Oi} con w residuo

**Casi banali**:
- i=0 oppure w=0 v(i,0) = v(0,w) = 0;

**Casi non banali**:
- v(i,w) > 0 -> la soluzione è v(i-1, w)
- se invece ho spazio -> max{ v(i-1, w), v(i-1, w-$w_i$) + $v_i$ }
```cpp
int knapsack(const vector<int>& C, const vector<int>& V, int CMax){
    int i,w, n=V.size();
    vector<vector<int>> K(n+1, vector<int> (CMax+1));

    for(i=0; i<=n; i++){
        for(w=0; w<=CMax; ++w){

            if(i==0 || w==0) K[i][w] = 0; // casi banali

            else if (C[i-1] <= w){
                K[i][w] = max(K[i-1][w], K[i-1][w-C[i-1]] + V[i-1]);
            }
            else K[i][w] = k[i-1][w];
        }
    }
    return K[n][CMax];
}

```

