#include<bits/stdc++.h>
#define a first
#define b second

using namespace std;

int tempo_massimo(int N, int A[], int B[])
{
  pair<int, int> memo[N];

  memo[0].a = A[0];
  memo[0].b = B[0];
  memo[1].a = A[1] + max(memo[0].a, memo[0].b);
  memo[1].b = B[1];

  for(int i=2; i<N; i++){
    memo[i].a = A[i] + max(memo[i-1].a, memo[i-1].b);
    memo[i].b = B[i] + max(memo[i-2].a, memo[i-2].b);
  }

  return max(memo[N-1].a, memo[N-1].b);
}
