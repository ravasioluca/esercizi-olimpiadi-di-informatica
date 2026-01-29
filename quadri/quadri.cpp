#include<bits/stdc++.h>

using namespace std;

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl
#define ml cerr << __LINE__ << ": "
#define di(x) << #x << " = " << x << " "
#define ll long long
#define llu long long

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
  ml di(sum) di(N) di(M) << endl;
  if(B == N){
    return N;
  }

  int i = 0;
  while(B+i < N){
    sum += V[B+i];
    sum -= V[i];
    i++;
    
    while(sum > M){
      sum -= V[B+i-1];
      B--;
    }

    if(B <= 0){
      return 0;
    }

  }
  d(B);
  return B;
}

