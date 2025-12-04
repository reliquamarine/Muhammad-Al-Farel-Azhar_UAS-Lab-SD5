#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int dfs(int node, const vector<vector<int>>& adj) {
    int maxh = 0;
    for (int child : adj[node]) {
        maxh = max(maxh, dfs(child,adj));
    }
    
    return 1 + maxh;
}

void ya() {
    int n;
    if (!(cin >> n))  return;

    vector<vector<int>> adj(n + 1, vector<int>());

    vector<int> roots;

    for (int i = 1; i <= n; ++i) {
        int p;
        cin >> p;
        
        if (p == -1) {
            roots.push_back(i);
        } else {
            adj[p].push_back(i);
        }
    }

    int maxd;

    for (int root : roots) {
        maxd = max(maxd, dfs(root, adj));
    }
    cout << maxd << endl;
}

int main() {
    system("cls");

    cin.tie(NULL);
    ya();

    return 0;
}