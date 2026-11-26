#include <bits/stdc++.h>
using namespace std;

struct TwoSat{
    int n;
    vector<vector<int>> g;
    vector<int> scc, in, low;
    vector<bool> stk;
    stack<int> st;
    int tmp = 0, t = 0;

    TwoSat(int n) : n(n), g(2*n), scc(2*n),
                    in(2*n, -1), low(2*n), stk(2*n) {}

    int neg(int x){
        return x ^ 1;
    }

    void add_clause(int a, int b){
        g[neg(a)].push_back(b);
        g[neg(b)].push_back(a);
    }

    void calc(int f){
        low[f] = in[f] = tmp++;
        st.push(f);
        stk[f] = 1;

        for(int i:g[f]){
            if(in[i] == -1){
                calc(i);
                low[f] = min(low[f], low[i]);
            }
            else if(stk[i]){
                low[f] = min(low[f], in[i]);
            }
        }

        if(low[f] == in[f]){
            while(st.top() != f){
                int i = st.top(); st.pop();
                stk[i] = 0;
                scc[i] = t;
            }
            st.pop();
            stk[f] = 0;
            scc[f] = t++;
        }
    }

    bool solve(vector<bool>& ans){
        for(int i=0; i<2*n; i++){
            if(in[i] == -1) calc(i);
        }

        ans.resize(n);

        for(int i=0; i<n; i++){
            if(scc[2*i] == scc[2*i+1]) return false;
            ans[i] = (scc[2*i] < scc[2*i+1]);
        }

        return true;
    }
};