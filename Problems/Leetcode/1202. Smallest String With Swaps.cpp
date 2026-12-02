
class Solution {
public:

    // Find the ultimate parent
    int findParent(int x, vector<int>& parent) {

        if (parent[x] == x)
            return x;

        return parent[x] = findParent(parent[x], parent);
    }

    // Join two components
    void unite(int a, int b, vector<int>& parent,
               vector<int>& rank) {

        int pa = findParent(a, parent);
        int pb = findParent(b, parent);

        if (pa == pb)
            return;

        if (rank[pa] < rank[pb]) {
            parent[pa] = pb;
        }
        else if (rank[pa] > rank[pb]) {
            parent[pb] = pa;
        }
        else {
            parent[pb] = pa;
            rank[pa]++;
        }
    }

    string smallestStringWithSwaps(
        string s, vector<vector<int>>& pairs) {

        int n = s.size();

        vector<int> parent(n);
        vector<int> rank(n, 0);

        // Initially, every index is its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Connect indices
        for (auto &p : pairs) {
            unite(p[0], p[1], parent, rank);
        }

        // Step 2: Group characters by component
        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            int root = findParent(i, parent);
            mp[root].push_back(s[i]);
        }

        // Step 3: Sort characters in each component
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end(),
                 greater<char>());
        }

        // Step 4: Build the smallest string
        for (int i = 0; i < n; i++) {

            int root = findParent(i, parent);

            s[i] = mp[root].back();

            mp[root].pop_back();
        }

        return s;
    }
};
