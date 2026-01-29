#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
	int A, B, C;
	
	cin >> A >> B >> C;
	
	unordered_set<int> set;
	set.insert(A);
	set.insert(B);
	set.insert(C);
	
	int size = set.size();
	
	if (size == 1) cout << 1;
	else if (size == 2) cout << 3;
	else cout << 6;
}