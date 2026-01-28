#include <vector>
using namespace std;

//重新排列数组：
//给你一个数组 nums ，数组中有 2n 个元素，按[x1, x2, ..., xn, y1, y2, ..., yn] 的格式排列。
//请你将数组按[x1, y1, x2, y2, ..., xn, yn] 格式重新排列，返回重排后的数组。

class Solution {
public:
    // [v1] 简单版
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int> x;
        vector<int> y;
        x.reserve(n);
        y.reserve(n);
        for (size_t i = 0; i < n; i++)
            x.emplace_back(nums[i]);
        for (size_t i = n; i < 2 * n; i++)
            y.emplace_back(nums[i]);
        vector<int> ans;
        ans.reserve(2 * n);
        for (size_t i = 0; i < n; i++)
        {
            ans.emplace_back(x[i]);
            ans.emplace_back(y[i]);
        }
        return ans;
    }
    // [v2] 优化版
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int> ans(2 * n);
        for (size_t i = 0; i < n; i++)
        {
            ans[2 * i] = nums[i];
            ans[2 * i + 1] = nums[i + n];
        }
        return ans;
    }
    // [v3] 指针版
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int> ans(2 * n);
        int* src = nums.data();
        int* dst = ans.data();
        for (int i = 0; i < n; i++) {
            dst[2 * i] = src[i];
            dst[2 * i + 1] = src[i + n];
        }
        return ans;
    }
};
