#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Job {
    int b, e, c;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<Job> jobs(n);
    int max_time = 0;
    
    for (int i = 0; i < n; i++) {
        cin >> jobs[i].b >> jobs[i].e >> jobs[i].c;
        max_time = max(max_time, jobs[i].e);
    }

    sort(jobs.begin(), jobs.end(), [](const Job& x, const Job& y) {
        return x.e < y.e;
    });

    vector<int> dp_profit(max_time + 1, 0);
    vector<int> dp_days(max_time + 1, 0);

    int job_idx = 0;
    
    for (int t = 1; t <= max_time; t++) {
        dp_profit[t] = dp_profit[t - 1];
        dp_days[t] = dp_days[t - 1];

        while (job_idx < n && jobs[job_idx].e == t) {
            int b = jobs[job_idx].b;
            int c = jobs[job_idx].c;
            int d = t - b + 1; 

            int cand_p = c; 
            int cand_d = d;

            if (dp_profit[b - 1] > 0) {
               
                int combined_p = dp_profit[b - 1] + c - 10;
                int combined_d = dp_days[b - 1] + d;
                
                // (이전 작업 + 현재 작업)이 단독 수행보다 이익이 크거나, 
                // 이익이 완전히 같더라도 작업 일수가 더 적다면 그 값을 최적 후보로 갱신(AI툴을 활용해 논리 정리)
                if (combined_p > cand_p || (combined_p == cand_p && combined_d < cand_d)) {
                    cand_p = combined_p;
                    cand_d = combined_d;
                }
            }

        
            if (cand_p > dp_profit[t] || (cand_p == dp_profit[t] && cand_d < dp_days[t])) {
                dp_profit[t] = cand_p;
                dp_days[t] = cand_d;
            }
      
            
            job_idx++;
        }
    }

    cout << dp_profit[max_time] << " " << dp_days[max_time] << "\n";
    return 0;
}