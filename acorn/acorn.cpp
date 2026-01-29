#include<bits/stdc++.h>

#define ll long long

using namespace std;

typedef vector<ll> vi;
typedef vector<vector<ll>> mi;

const double pi_greek = 3.14159265358979;

const ll oo = numeric_limits<ll>::max();
const ll moo = numeric_limits<ll>::min();

int main(){
  // ifstream cin("input.txt");
  // ofstream cout("output.txt");

  int X, Y;
  cin >> X >> Y;

  if(X > Y) swap (X, Y);

  char winner;

  if(X % 2 == 0 and Y == X+1) winner = 'N';
  else winner = 'C';

  int new_X = X, new_Y = Y;

  cout << winner << endl;
  cout.flush();

  while(true){
    if(winner == 'C'){
      if(X < Y){
        new_Y = 2*((ll)(X/2)) + (1 - X%2);  
        new_X = X;
      }else{
        new_X = 2*((ll)(Y/2)) + (1 - Y%2);
        new_Y = Y;
      }
      cout << new_X << " " << new_Y << endl;
      cout.flush();
      if(new_X == 0 and new_Y == 1) break;
      if(new_X == 1 and new_Y == 0) break;
      cin >> X >> Y;
    }else{
      cin >> X >> Y;
      if(X < Y){
        new_Y = 2*((ll)(X/2)) + (1 - X%2);  
        new_X = X;
      }else{
        new_X = 2*((ll)(Y/2)) + (1 - Y%2);
        new_Y = Y;
      }
      cout << new_X << " " << new_Y << endl;
      cout.flush();
      if(new_X == 0 and new_Y == 1) break;
      if(new_X == 1 and new_Y == 0) break;
    }
  }

  return 0;
}
