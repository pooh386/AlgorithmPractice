#include <iostream>
#include <vector>
#include <algorithm>
#include <set> 

using namespace std;
// 문자열 중, 정렬이 안된 구간 찾는 논리 (AI 활용해서 함수 구현)
vector<int> get_breaks(const vector<int>& v) {
    vector<int> b;
    for (int i = 1; i < v.size(); ++i) {
        if (v[i] - v[i - 1] != 1) b.push_back(i);
    }
    return b;
}

void flip(vector<int>& v, int l, int r) {
    reverse(v.begin() + l, v.begin() + r + 1);
    for (int i = l; i <= r; ++i) 
    v[i] = -v[i];
}

bool check_one(vector<int> v) {
    vector<int> b = get_breaks(v);
    if (b.empty()) return true;
    if (b.size() == 2) {
        flip(v, b[0], b[1] - 1);
        if (get_breaks(v).empty()) 
        return true;
    }
    return false;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int k;
    while (cin >> k) {
        for (int t = 0; t < 5; ++t) {
            vector<int> v(k + 2);
            v[0] = 0;
            v[k + 1] = k + 1;
            for (int i = 1; i <= k; ++i) cin >> v[i];

            if (check_one(v)) {
                cout << "one" << endl;
                continue;
            }
            // 이론적으로 1번의 Flip은 불연속점을 최대 2개 제거 가능 (AI 활용해서 논리 이해)
            vector<int> b = get_breaks(v);
            if (b.size() > 4) {
                cout << "over" << endl;
                continue;
            }

            set<int> candidates;
            for (int x : b) {
                candidates.insert(x);
                candidates.insert(x - 1);
            }

            bool possible = false;
            vector<int> c(candidates.begin(), candidates.end());

            for (int l : c) {
                for (int r : c) {
                    if (l > r || l < 1 || r > k) continue;

                    vector<int> next_v = v;
                    flip(next_v, l, r);

                    if (check_one(next_v)) {
                        possible = true;
                        break;
                    }
                }
                if (possible) break;
            }

            if (possible) cout << "two" << endl;
            else cout << "over" << endl;
        }
    }
    return 0;
}