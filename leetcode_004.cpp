#include <vector>
#include <algorithm>
using namespace std;

// 错误的集合
// 集合 s 包含从 1 到 n 的整数。不幸的是，因为数据错误，
// 导致集合里面某一个数字复制成了集合里面的另外一个数字的值，
// 导致集合 丢失了一个数字 并且 有一个数字重复 。
// 给定一个数组 nums 代表了该集合发生错误后的结果。
// 请你找出重复出现的整数，再找到丢失的整数，将它们以数组的形式返回。
// 示例 1：
// 输入：nums = [1, 2, 2, 4]
// 输出：[2, 3]
// 示例 2：
// 输入：nums = [1, 1]
// 输出：[1, 2]

class Solution {
public:
    // v1:按位标记法
    vector<int> findErrorNums(vector<int>& nums) {
        // 通过统计的方法来判断，速度快，不过需要额外的空间
        size_t n = nums.size();
        vector<int> count(n + 1, 0);    //因为题目是1~n，所以这里用(n+1)个数字，相当于count[0]不用。
        for (int num : nums) {
            count[num]++;
        }
        int duplicate = 0, missing = 0;
        for (size_t i = 1; i <= n; i++) {
            if (count[i] == 2) duplicate = i;   //重复位置
            if (count[i] == 0) missing = i;     //丢失位置
            if (duplicate && missing) break;    //如果都找到了，可以提前退出
        }
        return { duplicate, missing };
    }

    // v2:排序版，时间O(nlogn)
    vector<int> findErrorNums(vector<int>& nums) {
        size_t n = nums.size();
        std::sort(nums.begin(), nums.end());
        int prev = 0, curr = 0;
        int duplicate = 0, missing = 0;
        for (size_t i = 0; i < n; i++)
        {
            curr = nums[i];
            if (curr == prev)
                duplicate = curr;
            if (curr - prev > 1)
                missing = prev + 1;
            prev = curr;
        }
        if (nums.back() != n)
            missing = n;
        return { duplicate, missing };
    }
    
    // v3: 原地哈希：时间O(n)，空间O(1)
    vector<int> findErrorNums(vector<int>& nums) {
        size_t n = nums.size();
        int duplicate = 0, missing = 0;
        for (int num : nums) {
            int i = std::abs(num) - 1;  //索引位置
            if (nums[i] < 0)
                duplicate = std::abs(num);
            else
                nums[i] *= -1;  //标记为已访问
        }
        //第2次遍历：找到缺失的数字
        for (size_t i = 0; i < n; i++) {
            if (nums[i] > 0) {
                missing = i + 1;    //缺失的数字
                break;
            }
        }
        return { duplicate, missing };
    }
};
