#include<bits/stdc++.h>
using namespace std;
#define llu long long unsigned

llu rsa(llu c, int N, int d){
  c %= N;
  llu result = 1;
  // 3^28 = 3^4*3^8*3^16
  while (d > 0){
    if(d%2)
      result *= c; result %= N;
    c *= c; c %= N;
    d /= 2;
  }
  return result;
}

void decifra(int N, int d, int L, int* messaggio, char* plaintext) {
  // Esempio di implementazione con un solo carattere da decifrare.
  // Mettiamo il risultato della decifrazione in plaintext[0] e il
  // carattere di fine stringa in plaintext[1].
  llu result;
  for(int i=0; i<L; i++){
    plaintext[i] = rsa(messaggio[i], N, d) % N;
  }


}
