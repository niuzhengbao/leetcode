#include <vector>
#include <stack>

using namespace std;

//Q2.每日温度
//给定一个整数数组 temperatures ，表示每天的温度，返回一个数组 answer ，
//其中 answer[i] 是指对于第 i 天，下一个更高温度出现在几天后。
//如果气温在这之后都不会升高，请在该位置用 0 来代替。

class Solution {
public:
	// 方法1：单调栈：已经最优
	vector<int> dailyTemperatures(vector<int>& temperatures) {
		const size_t n = temperatures.size();
		vector<int> ans(n, 0);
		stack<int> monostack;	//存储索引的单调递减栈
		for (size_t i = 0; i < n; i++)
		{
			while (!monostack.empty() && temperatures[i] > temperatures[monostack.top()])
			{
				const int idx = monostack.top();
				ans[idx] = i - idx;
				monostack.pop();
			}
			monostack.push(i);
		}
		return ans;
	}


};