class Solution {
public:
    string resultingString(string s) {
        stack<char> st;
        int n = s.length();
        for (int i = 0; i < n; i++) {
            char left = s[i] == 'a' ? 'z' : s[i] - 1;
            char right = s[i] == 'z' ? 'a' : s[i] + 1;
            if (!st.empty() && (st.top() == left || st.top() == right)) {
                st.pop();
            } else {
                st.push(s[i]);
            }
        }
        string ans = "";
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};