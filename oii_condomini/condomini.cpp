#include<vector>
#include<set>
#include<climits>
#pragma GCC optimize("O3")

using namespace std;

#define deb(x) cerr << __LINE__ << ": " << #x << " = " << (x) << endl

int sbugiarda(int N, vector<int> H) {
  vector<int> D1(N, 1);
  vector<int> D2(N, 1);
  vector<int> next(N, -1);
  set<pair<int, int>> Q;

  Q.emplace(INT_MAX, INT_MAX);

  // O(N logN)
  for(int i=0; i<N; i++){
    auto it = Q.lower_bound({H[i], i});
    if(it != Q.end() && it != Q.begin()){
      for(auto s = Q.begin(); s != it; s++){
        next[(*s).second] = i;
      }
      Q.erase(Q.begin(), it);
    }
    Q.insert({H[i], i});
  }


  for(int i=0; i<N; i++){
    if(next[i] != -1) D1[next[i]] = max(D1[next[i]], D1[i]+1);
  }

  fill(next.begin(), next.end(), -1);
  Q.clear(); Q.emplace(INT_MAX, INT_MAX);

  // O(N logN)
  for(int i=N-1; i>=0; i--){
    auto it = Q.lower_bound({H[i], i});
    if(it != Q.end() && it != Q.begin()){
      for(auto s = Q.begin(); s != it; s++){
        next[(*s).second] = i;
      }
      Q.erase(Q.begin(), it);
    }
    Q.insert({H[i], i});
  }

  for(int i=N-1; i>=0; i--){
    if(next[i] != -1) D2[next[i]] = max(D2[next[i]], D2[i]+1);
  }

  int ans = 0;
  for(int i=0; i<N; i++) ans = max(ans, D1[i]+D2[i]);

  return ans-1;
}
