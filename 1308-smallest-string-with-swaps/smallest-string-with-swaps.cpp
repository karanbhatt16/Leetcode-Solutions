class Solution {
private:
    vector<int> parent;
    vector<int> size;
    int find(int a) {
        if (a == parent[a]) {
            return a;
        }
        return parent[a] = find(parent[a]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) {
            return;
        } else if (size[a] > size[b]) {
            parent[b] = a;
            size[a] += size[b];
        } else {
            parent[a] = b;
            size[b] += size[a];
        }
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int len = s.length();
        parent.resize(len);
        iota(parent.begin(), parent.end(), 0);
        size.assign(len, 1);

        for (auto pair : pairs) {
            unite(pair[0], pair[1]);
        }
        
        unordered_map<int, vector<char>> mp;
        unordered_map<int, vector<int>> mpidx;
        for (int i = 0; i < len; i++) {
            mp[find(i)].push_back(s[i]);
            mpidx[find(i)].push_back(i);
        }

        for (auto &v : mp) {
            sort(v.second.begin(), v.second.end());
            int n = v.second.size();
            for (int i = 0; i < n; i++) {
                s[mpidx[v.first][i]] = mp[v.first][i];
            }
        }

        return s;
    }
};