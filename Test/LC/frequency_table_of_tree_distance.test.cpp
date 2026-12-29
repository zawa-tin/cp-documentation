#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"
#include "../../Src/Graph/Tree/FrequencyTableOfTreeDistance.hpp"
#include <iostream>
#include <vector>
using namespace std;
int main() {
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    int N;
    cin>>N;
    vector<vector<int>>G(N);
    for(int i=0;i+1<N;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    auto ans=zawa::FrequencyTableOfTreeDistance(G);
    for(int i=1;i<N;i++)
        cout<<ans[i]<<(i+1==N?'\n':' ');
}
