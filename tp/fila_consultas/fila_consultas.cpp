#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int max_no_frustrados(const vector<ll> &consultas) {
    ll espera = 0;
    int count = 0;
    
    for(ll t : consultas) {
        if(espera <= t) {
            espera = espera + t;
            count++;
        }
    }
    return count;
}

void solve() {
    int n;
    cin >> n;
    vector<ll> consultas(n);
    for(int i = 0; i < n; i++) {
        cin >> consultas[i];
    }

    sort(consultas.begin(), consultas.end());

    int result = max_no_frustrados(consultas);
    cout << result << endl;
}


int main() {
    
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    
    return 0;
}