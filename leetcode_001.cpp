#include <vector>
using namespace std;

//数组串联：
//给你一个长度为 n 的整数数组 nums 。请你构建一个长度为 2n 的答案数组 ans ，数组下标 从 0 开始计数 ，
// 对于所有 0 <= i < n 的 i ，满足下述所有要求
//ans[i] == nums[i]
//ans[i + n] == nums[i]
//具体而言，ans 由两个 nums 数组 串联 形成。
//返回数组 ans 。

class Solution {
public:
    // v1: 新数组两次添加
    vector<int> getConcatenation(vector<int>& nums) {
        size_t count = nums.size();
        vector<int> ans;
        ans.reserve(count * 2);
        for (size_t i = 0; i < count; i++) {
            ans.emplace_back(nums[i]);
        }
        for (size_t i = 0; i < count; i++) {
            ans.emplace_back(nums[i]);
        }
        return ans;
    }
    // v2: 原数组尾部添加
    vector<int> getConcatenation(vector<int>& nums) {
        size_t count = nums.size();
        nums.reserve(count * 2);    //这里也要预分配内存
        for (size_t i = 0; i < count; i++) {
            nums.emplace_back(nums[i]);
        }
        return nums;
    }
    // v3: stl
    vector<int> getConcatenation(vector<int>& nums) {
        size_t count = nums.size();
        nums.insert(nums.end(), nums.begin(), nums.end());  //自动处理内存
        return nums;
    }
};
