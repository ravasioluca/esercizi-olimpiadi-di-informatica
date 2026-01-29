#include<bits/stdc++.h>

#define ll long long
#define pb push_back

#define d(x) cerr << __LINE__ << ": " << #x << " = " << x << endl

#define idb cerr << __LINE__ << ": "
#define id(x) << #x << " = " << x << " "
#define ide
using namespace std;
#define llu long long

template <typename T>
ostream& operator<<(ostream& o, const vector<T>& v){
    o << "[ ";
    for(auto i: v){
        o << i << " ";
    }
    o << "]";
    return o;
};

#define MAXN 100000

int sfangate(int N, vector<ll> V) {
    ll sum = 0;
    for(ll i: V) sum += i;
    sort(V.begin(), V.end());
    d(V);
    d(sum);
    for(ll i=0; i<N; i++){
        sum -= 2*V[i];
        d(V[i]);
        if(sum >= 0){
            return i+1;
        }
    }
    return -1;
}

int main() {
  freopen("output.txt","w",stdout);
  freopen("input.txt","r", stdin);
    int N, i;

    cin >> N;
    vector<ll> V(N);

    for(i=0; i<N; i++)
        cin >> V[i];
    
    cout << sfangate(N, V) << endl;
    return 0;
}
