#include <iostream>
#include <vector>
#include <queue>
#include "container.h"

using namespace std;

vector<int> defeated[10005];

int main() {
    box_ready();
    
    int N = box_num();
    queue<int> q;

    for (int i = 1; i <= N; i++) {
        q.push(i);
        
    }

    while (q.size() > 1) {
        int u = q.front(); q.pop();
        int v = q.front(); q.pop();

        if (box_comp(u, v) == 1) {
            defeated[u].push_back(v);
            q.push(u);
        } else {
            defeated[v].push_back(u);
            q.push(v);
        }
    }

    int first = q.front();
    int second = defeated[first][0];
    
    for (size_t i = 1; i < defeated[first].size(); i++) {
        if (box_comp(defeated[first][i], second) == 1) {
            second = defeated[first][i];
        }
    }
    //container.h 내부의 box_report() 함수를 보면
    //이 위치에서 printf("REPORTED\n")를 적어도 실행 X (AI Tool 활용으로 이 사실 이해)
    box_report(second);
    

    return 0;
}