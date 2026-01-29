#include<bits/stdc++.h>

#define ll long long
#define llu long long

using namespace std;

int quadri(int N, long long M, int V[]) {
  ll sum = 0;
  ll B;
  for(B=0; B<N; B++){
    sum += V[B];
    if(sum > M){
      sum -= V[B];
      break; 
    }
  }

  int i = 0;
  while(B+i < N){
    sum += V[B+i];
    sum -= V[i];
    
    
    while(sum > M){
      sum -= V[B+i];
      B--;
    }

    if(B <= 0) return 0;
    
    i++;
  }
  return B;
}
