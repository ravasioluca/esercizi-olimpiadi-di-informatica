#include<bits/stdc++.h>

using namespace std;
unordered_map<long long int, int> CAT;

void aggiungi(long long int id){
    CAT[id] += 1;
}

void togli(long long int id){
    CAT[id] -= 1;
}

int conta(long long int id){
    return CAT[id];
}

int main(){}
