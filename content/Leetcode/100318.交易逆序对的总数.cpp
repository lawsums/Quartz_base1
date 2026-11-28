#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int ans = 0;

public:
    int reversePairs(vector<int>& record) {
        MergeSort(record);
        return ans;
    }

    void Merge(int start, int mid, int end, vector<int>& nums) {
        if (start >= end) return;

        vector<int> tmp;
        int p1 = start, p2 = mid + 1;
        while (p1 <= mid && p2 <= end) {
            if (nums[p1] <= nums[p2]) { // 相等时取左边，保证相等不计数
                tmp.push_back(nums[p1++]);
            } else { // 说明有逆序对
                ans += mid - p1 + 1;   // 左半剩余元素个数
                tmp.push_back(nums[p2++]);
            }
        }
        while (p1 <= mid) tmp.push_back(nums[p1++]);
        while (p2 <= end) tmp.push_back(nums[p2++]);

        for (int i = 0; i < (int)tmp.size(); i++) {
            nums[start + i] = tmp[i];
        }
    }

    void MergeSort(vector<int>& nums, int start = 0, int end = INT_MAX) {
        if (end == INT_MAX) end = nums.size() - 1; // 默认不写范围为整个数组排序
        if (start >= end) return; // 如果start >= end就不用排序
        int mid = (start + end) / 2; // 取中间值

        MergeSort(nums, start, mid); // 把两边排序好
        MergeSort(nums, mid + 1, end);
        Merge(start, mid, end, nums); // 合并数组
    }
};
