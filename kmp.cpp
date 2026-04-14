/*
kmp.cpp

g++ kmp.cpp -o kmp

./kmp <string text> <string pattern>

Input: Text and pattern to be found inside the text

Output: Longest Prefix Suffix Array and starting index of each 
occurrence of the pattern in the text

The program uses KMP to find occurrences of a pattern in a text

Total complexity: O(n) KMP function + O(m) LPS function
n = size of the text
m = size of the pattern

This program is O(n + m);

Student: Francisco Nassif Membrive

*/

#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

#define _ ios_base::sync_with_stdio(0);cin.tie(0);
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define dbg(x) cout << #x << " = " << x << endl
#define FOR(i, a, n) for(int i = a; i < n; i++)

typedef long long ll;

const int INF = 0x3f3f3f3f;
const ll LINF = 0x3f3f3f3f3f3f3f3fll;

vector<int> lps(string patron){
    /*
    scans the pattern to create the lps array
    linear complexity proportional to the size of the pattern

    O(m)
    */

    int m = patron.size();
    vector<int> lps(m, 0);

    int j = 0;

    FOR(i, 1, m){
        while(j > 0 && patron[i] != patron[j]){
            j = lps[j-1];
        }

        if(patron[i] == patron[j]){
            lps[i] = j+1;
            j++;
        }
        else j = 0;
    }


    return lps;
}

vector<int> kmp(string texto, string patron, const vector<int> &lps){
    /*
    follows the kmp algorithm using the previously built lps array

    linear complexity proportional to the size of the text

    O(n)
    */

    vector<int> kmp;
    int n = texto.size();
    int m = patron.size();

    int j = 0;

    FOR(i, 0, n){
        while(j > 0 && texto[i] != patron[j]){
            j = lps[j-1];
        }

        if(texto[i] == patron[j]){
            j++;
        }

        if(j == m){
            kmp.pb(i - m + 1);
            j = lps[j-1];
        }
    }

    return kmp;
}


int main(){ _
    string texto, patron;
    cin >> texto >> patron;

    vector<int> arreglo_lps = lps(patron);

    vector<int> indexes = kmp(texto, patron, arreglo_lps);


    cout << "LPS: ";

    for(auto el : arreglo_lps){
        cout << el << ' ';
    }
    cout << '\n';

    if(indexes.size() == 0){
        cout << "No se encontraron coincidencias\n";
    }
    else{
        for(auto el : indexes){
            cout << "Patron encontrado en indice: " << el << '\n';
        }
    }

    return 0;
}
