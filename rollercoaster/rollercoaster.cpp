// NOTE: it is recommended to use this even if you don't understand the following code.

#include <bits/stdc++.h>

using namespace std;

int main() {
    // uncomment the two following lines if you want to read/write from files
    // ifstream cin("input.txt");
    // ofstream cout("output.txt");

    int N;
    cin >> N;

    string S;
    cin >> S;

    int speed = 0;
    int n_H = 0;
    int count = 0;
    
    for(char s: S){
    	if(s == 'H') n_H++;
    	else if(s == 'U') speed -= 11;
    	else if(s == 'D') speed += 9;
    	else if(s == 'B') speed += 10;
    	
    	while(speed < 1){
    		n_H--; speed += 10; count++;
		}
		
		if(n_H < 0){
			count = -1;
			break;
		}
	}
	
	cout << count << endl;

    return 0;
}
