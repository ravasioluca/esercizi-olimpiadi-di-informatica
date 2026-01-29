#include<bits/stdc++.h>

using namespace std;

const int MX = 1e7;

bool accesa();
void accendi();
void soffia();
void gira_sinistra();
void gira_destra(); 

int conta() {
	long long count = 1;
	for(long long i=0; i<MX; i++){
		soffia();
	}

	// accendi();
	// gira_destra();
	for(long long i=0; i<25; i++){
		cout << accesa() << endl;
		gira_destra();
	}
	while(!accesa()){
		count++;
		gira_destra();
	}
	return count;

}
