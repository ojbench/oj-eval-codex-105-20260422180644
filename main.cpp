// Problem 105 - 小源吃苹果
// Computes expected number of days to eat m apples
// Process: Starting with n apples, each day with k remaining eats uniformly 1..k apples.
// We seek E[days] until remaining apples <= n - m.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    if (!(cin >> n >> m)) return 0;
    long long threshold = n - m; // stop when remaining <= threshold
    // E[r] = expected days to reach remaining <= threshold from r
    // E[r] = 0 for r <= threshold
    // For r > threshold: E[r] = 1 + (1/r) * sum_{s=0}^{r-1} E[s]

    vector<long double> E(n + 1, 0.0L);
    vector<long double> prefix(n + 1, 0.0L); // prefix sums of E

    for (long long r = 0; r <= n; ++r) {
        if (r <= threshold) {
            E[r] = 0.0L;
        } else {
            long double sumPrev = prefix[r - 1];
            E[r] = 1.0L + sumPrev / static_cast<long double>(r);
        }
        prefix[r] = (r ? prefix[r - 1] : 0.0L) + E[r];
    }

    long double ans = E[n];
    cout.setf(ios::fixed); 
    cout << setprecision(2) << static_cast<long double>(ans) << "\n";
    return 0;
}

