#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool check(const string& s, int l, int r) {
    while (l < r) {
        if (s[l] != s[r]) return false;
        l++; r--;
    }
    return true;
}

int main() {
    
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (cin >> n) {
        while (n--) {
            string s;
            cin >> s;
            int l = 0, r = s.length() - 1;
            int ans = 1; 
            while (l < r) {
                if (s[l] != s[r]) { // token 수 줄이기 위한 간소화 작업 (AI tool 활용)
                    if (check(s, l + 1, r) || check(s, l, r - 1)) ans = 2;
                    else ans = 3;
                    break; 
                }
                l++; r--;
            }
            cout << ans << "\n";
        }
    }
    return 0;
}