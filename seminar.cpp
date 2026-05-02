#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool isPossible(int limit, int k, int n, const vector<int>& pages) {
    int count = 1;
    int current_sum = 0;
    for (int i = 0; i < n; i++) {
        if (current_sum + pages[i] > limit) {
            count++;
            current_sum = pages[i];
            if (count > k) return false;
        } else {
            current_sum += pages[i];
        }
    }
    return true;
}

int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> pages(n);
    int low = 0, high = 0;
    for (int i = 0; i < n; i++) {
        cin >> pages[i];
        low = max(low, pages[i]);
        high += pages[i];
    }

    int result = high;
    // AI를 통해 최댓값의 최소화를 '이진 탐색'으로 해결하는 Parametric Search 논리를 적용함
    while (low <= high) {
        int mid = (low + high) / 2;
        if (isPossible(mid, k, n, pages)) {
            result = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }

    cout << result << endl;
    return 0;
}