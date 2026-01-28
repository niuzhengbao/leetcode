#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

//Q3.柱状图中最大的矩形
//给定 n 个非负整数，用来表示柱状图中各个柱子的高度。每个柱子彼此相邻，且宽度为 1 。
//求在该柱状图中，能够勾勒出来的矩形的最大面积

class Solution {
public:
	//方法1：单调栈：最优解法
	int largestRectangleArea(vector<int>& heights) {
		int ans = 0;
		stack<int> st;
		heights.push_back(0);	//哨兵：用于最后弹出所有柱子
		const int n = heights.size();
		for (int right = 0; right < n; right++)
		{
			while (!st.empty() && heights[right] <= heights[st.top()])
			{
				const int height = heights[st.top()];
				st.pop();
				const int left = st.empty() ? -1 : st.top();		//-1位置则说明左侧可以延伸到最左边
				const int area = height * (right - left - 1);		//计算面积
				ans = std::max(area, ans);
			}
			st.push(right);
		}
		return ans;
	}
};