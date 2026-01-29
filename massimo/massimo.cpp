#include <vector>
#include<bits/stdc++.h>
using namespace std;

int trova_massimo(int N, vector<int> V) {
    int max = V[0];
    for(int val: V){
        if(val > max){
            max = val;
        }
    }
    return max;
}
