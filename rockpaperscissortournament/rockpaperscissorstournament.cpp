#include <iostream>
#include <vector>
#include <map>
#include <array>
using namespace std;

int main(){

	long long N, M;
	cin >> N >> M;

	vector<long long> S(N);
	array<array<vector<long long>, 2>, 2> Spardir;
	array<long long, 2> count;
	count.fill(0);
	array<array<long long, 2>, 2> countpar;
	countpar[0].fill(0);
	countpar[1].fill(0);
	map<long long, array<long long, 2>> pos;
	array<map<long long, array<long long, 2>>, 2> posparity;
	for (long long& x : S){
		cin >> x;
		count[x < 0]++;
		countpar[x & 1][x < 0]++;
		pos[abs(x)][x < 0]++;
		posparity[x & 1][abs(x)][x < 0]++;
		Spardir[x & 1][x < 0].push_back(abs(x));
	}
	
	long long n_partite = 0, t_partita = -1;

	if ((M & 1) == 0){
		
		for (int par = 0; par < 2; par++){
			n_partite += countpar[par][0] * countpar[par][1];

			for (auto [p, c] : posparity[par]){
				n_partite += c[0] * (c[0] - 1) / 2;
				n_partite += c[1] * (c[1] - 1) / 2;
			}
		}
		
	} else {

		n_partite += count[0] * count[1];

		for (auto [p, c] : pos){
			n_partite += c[0] * (c[0] - 1) / 2;
			n_partite += c[1] * (c[1] - 1) / 2;
		}

	}




	for (int par = 0; par < 2; par++){
		auto calc = [&](int a, int b) -> long long {
			if (abs(a) == abs(b))
				return 0;
			
			if ((M & 1) == 0){
				if (a < b){
					int mid = (a + b) / 2;
					return mid - a;
				} else {
					int mid = (a + b + M) / 2;
					return mid - a;
				}
			} else {
				if (a < b){
					if (((b - a) & 1) == 0){
						int mid = (a + b) / 2;
						return mid - a;
					} else {
						int mid = (a + b + M) / 2;
						return mid - a;
					}
				} else {
					if (((a - b) & 1) == 0){
						int mid = (a + b) / 2;
						return mid + M - a;
					} else {
						int mid = (a + b + M) / 2;
						return mid + M - a;
					}
				}
			}
			return 0;
		};
		long long last = 0, skip = 0;
		if ((M & 1) == 0){
			if (Spardir[par][1].empty())
				skip = 1;
			else
				last = Spardir[par][1].back();
		} else {
			if (Spardir[1-par][1].empty())
				skip = 1;
			else
				last = Spardir[1-par][1].back();
		}
		
		for (int x : Spardir[par][0]){
			if (skip){
				skip = 0;
				last = x;
				continue;
			}
			t_partita = max(t_partita, calc(x, last));
			last = x;
		}
	}

	cout << n_partite << " " << t_partita << "\n";

	return 0;
}