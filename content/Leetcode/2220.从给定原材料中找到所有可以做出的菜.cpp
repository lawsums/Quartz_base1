#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        int n = recipes.size();

        // outdegrees[x] = 做 x 还差多少种原料（依赖图里的入度）
        unordered_map<string, int> outdegrees;
        // graph[ingredient] = 所有用到该原料的菜
        unordered_map<string, vector<string>> graph;
        for (int i = 0; i < n; i++) {
            outdegrees[recipes[i]] += ingredients[i].size();

            // 添加每个原料对应的菜
            for (int j = 0; j < ingredients[i].size(); j++) {
                graph[ingredients[i][j]].push_back(recipes[i]);
            }
        }

        // supplies 是一开始就有的物品，等价于拓扑排序的源点
        queue<string> q;
        for (const auto s : supplies) { q.push(s); }

        while (!q.empty()) {
            auto u = q.front(); q.pop();
            for (const auto& v : graph[u]) {
                outdegrees[v]--;   // 拿到原料 u，菜 v 少缺一种原料

                // 添加出度为零的元素到队列里面
                if (outdegrees[v] == 0) {
                    q.push(v);     // v 已能做出，可作为原料继续传播
                }
            }
        }

        // 度数仍为 0 的菜，说明所有原料都满足
        vector<string> ans;
        for (int i = 0; i < n; i++ ) {
            if (outdegrees[recipes[i]] == 0) {
                ans.push_back(recipes[i]);
            }
        }
        return ans;

    }
};
