struct dsu {
    int n;
    vector<int> parent, rank;
    
    dsu(int n){
        this->n = n;
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank = vector<int> (n, 0);
    }

    int find(int u) {
        if(parent[u] == u) return u;
        return parent[u] = find(parent[u]);
    }

    void merge(int u, int v){
        u = find(u); v = find(v);
        if(u == v) return;
        if(rank[u] > rank[v]) {
            parent[v] = u;
        } else if(rank[v] > rank[u]){
            parent[u] = parent[v];
        } else {
            rank[u]++;
            parent[v] = u;
        }
    }

    vector<vector<int>> getComponents(){
        vector<vector<int>> ans;
        vector<int> parMapping(n, -1);
        for(int i = 0; i < n; i++){
            int par = find(i);
            if(parMapping[par] == -1){
                // new insert for this component
                parMapping[par] = ans.size();
                ans.push_back({i});
            } else {
                ans[parMapping[par]].push_back(i);
            }
        }
        return ans;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        dsu uf(n);
        for(int i = 0; i < pairs.size(); i++) uf.merge(pairs[i][0], pairs[i][1]);
        vector<vector<int>> components = uf.getComponents();
        string ans = string(n, 'a');
        for(int i = 0; i < components.size(); i++){
            string curr = string(components[i].size(), 'a');
            for(int j = 0; j < components[i].size(); j++) curr[j] = s[components[i][j]];
            sort(curr.begin(), curr.end());
            for(int j = 0; j < components[i].size(); j++) ans[components[i][j]] = curr[j];
        }
        return ans;
    }
};