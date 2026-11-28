#include <bits/stdc++.h>
using namespace std;

// ---------- 字符串 / 序列哈希模板开始 ----------

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

long long rnd(long long x, long long y) {
    return uniform_int_distribution<long long>(x, y)(rng);
}

const long long MOD = 1e18 + rnd(0, 1e18);
const int BASE = 233 + rnd(0, 1e3);

struct HashSeq {
    vector<__int128> P, H;

    HashSeq(vector<int> &s) {
        int n = s.size();
        P.resize(n + 1);
        P[0] = 1;
        for (int i = 1; i <= n; i++) P[i] = P[i - 1] * BASE % MOD;
        H.resize(n + 1);
        H[0] = 0;
        for (int i = 1; i <= n; i++) H[i] = (H[i - 1] * BASE + s[i - 1]) % MOD;
    }

    long long query(int l, int r) {
        return (H[r] - H[l - 1] * P[r - l + 1] % MOD + MOD) % MOD;
    }
};

// ---------- 字符串 / 序列哈希模板结束 ----------

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        HashSeq hs(nums);

        auto check = [&](int len) {
            // 求所有长度为 len 的子数组的哈希值
            unordered_map<long long, int> mp;
            for (int l = 1, r = len; r <= n; l++, r++) mp[hs.query(l, r)]++;
            // 看看有没有只出现一次的哈希值
            for (auto &p : mp) if (p.second == 1) return true;
            return false;
        };

        // 二分答案
        int head = 1, tail = n;
        while (head < tail) {
            int mid = (head + tail) >> 1;
            if (check(mid)) tail = mid;
            else head = mid + 1;
        }
        return head;
    }
};

#ifdef LOCAL
int main() {
    vector<int> a = {1, 1, 2, 2, 1};
    cout << Solution().smallestUniqueSubarray(a) << "\n"; // 2
    vector<int> b = {3, 3, 3};
    cout << Solution().smallestUniqueSubarray(b) << "\n"; // 3
    return 0;
}
#endif
