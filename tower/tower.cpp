#include <iostream>
#include <vector>
using namespace std;

int main(){

	int N, S;
	cin >> N >> S;

	vector<int> H(N);
	for (int& x : H){
		cin >> x;
	}

	vector<vector<bool>> knap(N+1, vector<bool>(S+1, 0));
	vector<vector<bool>> knap2(N+1, vector<bool>(S+1, 0));
	
	knap[0][0] = 1;
	for (int i = 0; i < N; i++){
		for (int j = 0; j <= S; j++){
			if (knap[i][j] == 0)
				continue;

			knap[i+1][j] = 1;

			if (j + H[i] <= S){
				knap[i+1][j+H[i]] = 1;
			}
		}
	}


	vector<int> indispensabile(S+1, 1);

	knap2[N][S] = 1;

	for (int i = N-1; i >= 0; i--){
		for (int j = 0; j <= S; j++){
			if (knap[i][j] == 0)
				continue;

			if (knap2[i+1][j]){
				knap2[i][j] = 1;
				indispensabile[H[i]] = 0;
			}

			if (j + H[i] <= S && knap2[i+1][j+H[i]]){
				knap2[i][j] = 1;
			}
		}
	}

	for (int x : H){
		cout << (indispensabile[x] ? "YES\n" : "NO\n");
	}

	return 0;
}
