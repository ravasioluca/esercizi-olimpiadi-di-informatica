#include <cassert>
#include <iostream>
#include <vector>
using namespace std;

const long long MOD = 1e9 + 7;

long long POW(long long b, long long e){
	long long res = 1;
	while (e){
		if (e & 1){
			res = res * b % MOD;
		}
		b = b * b % MOD;
		e >>= 1;
	}
	return res;
}

long long inv(long long x){
	return POW(x, MOD - 2);
}

int main(){

	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	int N, Q;
	cin >> N >> Q;

	assert(N * Q <= 10000000);

	vector<long long> A(N);
	for (long long& x : A){
		cin >> x;
	}

	long long op, l, r, val;
	while (Q--){
		cin >> op;

		if (op == 1){
			cin >> l >> r >> val;
			for (int i = l; i <= r; i++){
				A[i] = val;
			}
		} else {
			cin >> l >> r;

			long long ans = 0;

			long long prod = 1;
			for (int i = l; i <= r; i++){
				prod = prod * (A[i] + 1) % MOD;
			}
			// vector<long long> pref(N+1, 0), suff(N+1, 0);
			// for (int i = l; i <= r; i++){
			// 	pref[i+1] = pref[i] * (A[i]+1) % MOD + 1;
			// }
			// for (int i = r; i >= l; i--){
			// 	suff[i] = suff[i+1] * (A[i]+1) % MOD + 1;
			// }

			for (int i = l; i <= r; i++){
				long long v = (i - l + 1) * (r - i + 1) % MOD;
				long long m = A[i] * (A[i] + 1) % MOD;
				m = m * 500000004 % MOD;
				long long m2 = prod * inv(A[i]+1) % MOD;

				long long tmp = v * m % MOD;

				ans += tmp * m2 % MOD;
				ans %= MOD;
			}

			cout << ans << "\n";
		}
	}

	return 0;
}
