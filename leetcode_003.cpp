#include <vector>
#include <algorithm>
using namespace std;

//最大连续1的个数：
//给定一个二进制数组 nums ， 计算其中最大连续 1 的个数。
//示例 1：
//输入：nums = [1, 1, 0, 1, 1, 1]
//输出：3
//解释：开头的两位和最后的三位都是连续 1 ，所以最大连续 1 的个数是 3.
//示例 2:
//输入：nums = [1, 0, 1, 1, 0, 1]
//输出：2

class Solution {
public:
    // v1:简单版
    int findMaxConsecutiveOnes(vector<int>& nums)
    {
        int max = 0;
        int count = 0;
        for (const auto& num : nums) {
            if (num == 1) {
                count++;
                if (count > max)
                    max = count;
            }
            else {
                count = 0;
            }
        }
        return max;
    }

    // v2:简化
    int findMaxConsecutiveOnes(vector<int>& nums) {
        bool flag = false;
        int max = 0;
        int count = 0;
        for (const auto& num : nums) {
            if (num == 1) {
                count++;
            }
            else {
                if (count > max) max = count;
                count = 0;
            }
        }
        if (count > max) max = count;
        return max;
    }

    // v3: 最优且最快。
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int maxCount = 0, count = 0;
        for (const int& num : nums) {
            count = (num == 1) ? count + 1 : 0;
            maxCount = std::max(maxCount, count);
        }
        return maxCount;
    }

    // v4: 特解：遇1则+1，遇0清零。但分支预测开销较大，不如v3。
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int maxCount = 0, count = 0;
        for (const int& num : nums) {
            if (num) count++;
            else {
                maxCount = (count > maxCount) ? count : maxCount;
                count = 0;
            }
        }
        maxCount = (count > maxCount) ? count : maxCount;
        return maxCount;
    }


};
