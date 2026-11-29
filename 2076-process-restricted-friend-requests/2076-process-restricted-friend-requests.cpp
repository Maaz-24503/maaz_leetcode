struct dsu{
    vector<int> rank, parent;
    vector<unordered_set<int>> blocked;

    dsu(int n){
        blocked.resize(n);
        rank = vector<int> (n, 0);
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int u){
        if(u == parent[u]) return u;
        return find(parent[u]);
    }

    void block(int u, int v){
        u = find(u); v = find(v);
        blocked[u].insert(v);
        blocked[v].insert(u);
    }

    bool merge(int u, int v){
        u = find(u); v = find(v);
        if(u == v) return true;
        for(int x : blocked[u])
            if(find(x) == v) 
                return false;
        
        if(rank[u] > rank[v]){
            blocked[u].insert(blocked[v].begin(), blocked[v].end());
            parent[v] = u;
            return true;
        } else if(rank[u] < rank[v]){
            blocked[v].insert(blocked[u].begin(), blocked[u].end());
            parent[u] = v;
            return true;
        } else {
            rank[u]++;
            blocked[u].insert(blocked[v].begin(), blocked[v].end());
            parent[v] = u;
            return true;
        }
    }
};
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        dsu uf(n);
        for(int i = 0; i < restrictions.size(); i++){
            uf.block(restrictions[i][0], restrictions[i][1]);
        }
        vector<bool> ans(requests.size());
        for(int i = 0; i < requests.size(); i++){
            ans[i] = uf.merge(requests[i][0], requests[i][1]);
        }
        return ans;
    }
};