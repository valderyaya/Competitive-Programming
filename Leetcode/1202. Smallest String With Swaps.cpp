class Solution {
public:
    int fa[100001], rk[100001];
    int find_pa(int x){
        return fa[x] == x ? x : fa[x] = find_pa(fa[x]);
    }
    void merge_(int x, int y){
        x = find_pa(x), y = find_pa(y);
        if(x == y) return;
        if(rk[x] < rk[y]) swap(x, y);
        fa[y] = x;
        rk[x] += rk[y];
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size(), par;
        multiset<char> se[n];
        for(int i = 0; i < n; ++i)
            fa[i] = i, rk[i] = 1;
        
        for(auto &v : pairs)
            merge_(v[0], v[1]);

        for(int i = 0; i < n; ++i)
            se[find_pa(i)].insert(s[i]);
        
        string ret = "";
        for(int i = 0; i < n; ++i){
            par = find_pa(i);
            ret.push_back(*se[par].begin());
            se[par].erase(se[par].begin());
        }

        return ret;
    }
};
