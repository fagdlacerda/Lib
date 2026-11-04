#include <bits/stdc++.h>
using namespace std;

const int MAX = 2e5;

vector<vector<int>> g(MAX);
vector<int> grau(MAX);

void read(int m){
    for(int i=0; i<m; i++){
        int a, b; cin>>a>>b; --a, --b;
        g[a].push_back(b);
        grau[b]++;
    }

}

vector<int> top(int n){
    vector<int> ord;
    queue<int> q;
    for(int i=0; i<MAX; i++) if(!grau[i]) q.push(i);
    
    while(q.size()){
        int f = q.front(); q.pop();
        ord.push_back(f);
        for(int i:g[f]){
            grau[i]--;
            if(!grau[i]) {
                q.push(i);
            }
        }
    }
    if(ord.size() != n) return {};
    return ord;
}

struct Topo {
    int n;
    vector<vector<int>> g;
 
    Topo(int n) : n(n), g(n) {}
 
    void add_edge(int u, int v) {
        g[u].push_back(v);
    }
 
    // Se for ordem lexicográfica descomentar a priority queue e comentar a queue
    vector<int> sort() {
        vector<int> aux(n, 0);
        for (int u = 0; u < n; ++u)
            for (int v : g[u]) aux[v]++;
 
        queue<int> q;
        //priority_queue<int, vector<int>, greater<>> q;
        for (int i = 0; i < n; ++i)
            if (aux[i] == 0) q.push(i);
 
        vector<int> ord;
        while (!q.empty()) {
            //int u = q.top();
            int u = q.front();
            q.pop();
            ord.push_back(u);
            for (int v : g[u])
                if (--aux[v] == 0) q.push(v);
        }
 
        if ((int)ord.size() != n) return {}; // ciclo
        return ord;
    }
};
