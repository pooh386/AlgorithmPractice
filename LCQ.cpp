#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int dp[1005][1005];

int main() {    
    int k;
    if (!(cin >> k)) return 0;
    string S, T;
    cin >> S >> T;
    
    int N = S.length(), M = T.length();
    int max_len = 0;

    // 역방향 DP 테이블 채우기
    for (int i = N - 1; i >= 0; --i) {
        for (int j = M - 1; j >= 0; --j) {
            if (S[i] == T[j]) {
                int nxt = 0;
            
                for (int u = 1; u <= k + 1; ++u) {
                    for (int v = 1; v <= k + 1; ++v) {
                        if (i + u < N && j + v < M) {
                            nxt = max(nxt, dp[i + u][j + v]);
                        }
                    }
                }
                dp[i][j] = 1 + nxt;
                max_len = max(max_len, dp[i][j]);
            }
        }
    }

    if (max_len == 0) {
        cout << "\n";
        return 0;
    }

    
    vector<pair<int, int>> cands;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            if (dp[i][j] == max_len) cands.push_back({i, j});
        }
    }

    string ans = "";
    int cur_len = max_len;
    
    // 언더바(_)를 알파벳보다 우선순위로 두는 람다 함수 (LLM 이용해서 생성한 코드 참고)
    auto get_val = [](char c) { return c == '_' ? 0 : c; };

    // 사전식 순서로 전진
    while (cur_len > 0) {
        char best_c = 'z' + 1;
    
        for (auto p : cands) {
            if (get_val(S[p.first]) < get_val(best_c)) {
                best_c = S[p.first];
            }
        }
        ans += best_c;
        if (cur_len == 1) break;

        vector<pair<int, int>> nxt_cands;
        vector<vector<bool>> visited(N, vector<bool>(M, false));

        
        for (auto p : cands) {
            int i = p.first, j = p.second;
            if (S[i] != best_c) continue;

            for (int u = 1; u <= k + 1; ++u) {
                for (int v = 1; v <= k + 1; ++v) {
                    int ni = i + u, nj = j + v;
                    if (ni < N && nj < M && dp[ni][nj] == cur_len - 1 && !visited[ni][nj]) {
                        visited[ni][nj] = true;
                        nxt_cands.push_back({ni, nj});
                    }
                }
            }
        }
        cands = nxt_cands;
        cur_len--;
    }

    cout << ans << "\n";
    return 0;
}