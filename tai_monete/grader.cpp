#include<bits/stdc++.h>
using namespace std;
#include "monete.cpp"
int main(){
	int N, K;
	cin>>N>>K;
	vector<int> v(N);
	for(int i=0;i<N;i++)
		cin>>v[i];
	cout<<best_score(N,K,v)<<endl;
}
