#include "oil.h"

int main() {
    initial();
    int N = oil_size();

    int left_s = 0, left_e = N - 1;
    int L = 0;
    while (left_s <= left_e) {
        int mid = left_s + (left_e - left_s) / 2;
        
        if (observe(0, mid) > 0) {
            L = mid;
            left_e = mid - 1;
        } else {
            left_s = mid + 1;
        }
    }

    int right_s = L, right_e = N - 1;
    int R = N - 1;
    while (right_s <= right_e) {
        int mid = right_s + (right_e - right_s) / 2;
        
        /* [AI 활용: 끝점 탐색 로직 이해 ] */
        if (observe(mid, N - 1) > 0) {
            R = mid;
            right_s = mid + 1;
        } else {
            right_e = mid - 1;
        }
    }

    oil_report(L, R);
    return 0;
}