#include<bits/stdc++.h>
using namespace std;
#define llu long long unsigned

llu rsa(int c, int N, int d){
  llu result = 1;
  for(int i=0; i<d; i++){
    result *= c;
    result %= N;
  }
  return result % N;
}

void decifra(int N, int d, int L, int* messaggio, char* plaintext) {
  // Esempio di implementazione con un solo carattere da decifrare.
  // Mettiamo il risultato della decifrazione in plaintext[0] e il
  // carattere di fine stringa in plaintext[1].

  for(int i=0; i<L; i++){
    plaintext[i] = rsa(messaggio[i], N, d);
  }


}
