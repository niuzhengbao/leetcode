#include <vector>
#include <stack>

using namespace std;

//Q2.有效的山脉数组
//给定一个整数数组 arr，如果它是有效的山脉数组就返回 true，否则返回 false。
//让我们回顾一下，如果 arr 满足下述条件，那么它是一个山脉数组：

class Solution {
public:
	// 方法1：双指针：从左右两侧搜索峰顶位置，并判断两个位置是否一致
	bool validMountainArray(vector<int>& arr) {
		const int n = arr.size();
		int pos1 = 0, pos2 = 0;
		for (int left = 0; left < n - 1; ++left)
		{
			if (arr[left + 1] <= arr[left])
			{
				pos1 = left;
				break;
			}
		}
		for (int right = n - 1; right > 0; --right)
		{
			if (arr[right - 1] <= arr[right])
			{
				pos2 = right;
				break;
			}
		}
		if (pos1 == 0 || pos2 == 0)
		{
			return false;
		}
		return (pos1 == pos2);
	}

	// 方法2：简化版双指针
	bool validMountainArray(vector<int>& arr) {
		const int n = arr.size();
		// 从左边找上升的终点
		int left = 0;
		while (left + 1 < n && arr[left] < arr[left + 1]) {
			++left;
		}
		//从右边找上升的终点
		int right = n - 1;
		while (right > 0 && arr[right] < arr[right - 1]) {
			--right;
		}
		// 峰值应该在同一位置，且不在两端
		return left == right && left != 0 && right != n - 1;
	}

};
