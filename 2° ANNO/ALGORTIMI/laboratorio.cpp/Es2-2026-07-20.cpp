#include <iostream>
#include <string>
#include <vector>
using namespace std;


class TicTacToe{
    private:
    vector<vector<char>> mat;

    public:
    TicTacToe (): player1(), player2(){}

    bool play(char player, unsigned r, unsigned c);
    bool controllo_adiacenti(unsigned r, unsigned c);

};

bool TicTacToe::play(char player, unsigned r, unsigned c){
    for(r = 0; r<mat.size(); ++r){
        for(c = 0; c<mat.size(); ++c){
            bool libera = true;

        }
    }

}


bool controllo_adiacenti(unsigned r, unsigned c){
    vector<vector<pair<int, pair<unsigned, unsigned>>>> valori;

    for (unsigned dr = -1; dr<=1; ++dr){
        for(unsigned dc = -1; dc <= 1; ++dc){

            bool libera = true;
            unsigned nr = r + dr;
            unsigned nc = c + dc;

            if (dr == 0 && dc == 0){
                continue;
            }

            if (nr >=0 && nc >=0 && nr<=3 && nc <= 3){
                if (mat[nr][nc] == 'X'){
                    valori[nr][nc].first = 'X';
                    valori[nr][nc].second.second = nr, nc;
                    return libera = false;
                }

                else if(mat[nr][nc] == 'O'){
                    valori[nr][nc].first = 'O';
                    valori[nr][nc].second.second = nr, nc;
                    return libera = false;
                }
                
            }

            

        }

    }
    return libera;
}