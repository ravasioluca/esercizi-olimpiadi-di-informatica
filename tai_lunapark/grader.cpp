#include<bits/stdc++.h>
using namespace std;

#include"lunapark.cpp"

int main(){
	int N, M, K;
	cin>>N>>M>>K;
	vector<int> A(M), B(M), W(M);
	for(int i=0;i<M;i++)
		cin>>A[i]>>B[i]>>W[i];
	int score=progetta(N,M,K,A,B,W);
	cout<<score<<endl;
	return 0;
}
