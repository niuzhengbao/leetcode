#include <vector>
#include <stack>

using namespace std;

//Q1.商品折扣后的最终价格
//给你一个数组 prices ，其中 prices[i] 是商店里第 i 件商品的价格。
//商店里正在进行促销活动，如果你要买第 i 件商品，那么你可以得到与 prices[j] 相等的折扣，
//其中 j 是满足 j > i 且 prices[j] <= prices[i] 的 最小下标 ，如果没有满足条件的 j ，你将没有任何折扣。
//请你返回一个数组，数组中第 i 个元素是折扣后你购买商品 i 最终需要支付的价格。

class Solution {
public:
	//方法1：常规，速度O(n2)
	vector<int> finalPrices(vector<int>& prices) {
		vector<int> ans = prices;
		const size_t count = prices.size();
		for (size_t i = 0; i < count; i++) {
			for (size_t j = i + 1; j < count; j++) {
				if (prices[j] <= prices[i]) {
					ans[i] = prices[i] - prices[j];
					break;
				}
			}
		}
		return ans;
	}

	//方法2：单调栈
	vector<int> finalPrices(vector<int>& prices) {
		vector<int> ans = prices;
		stack<int> monoStack;	//单调栈
		const size_t count = prices.size();
		for (size_t i = 0; i < count; i++)
		{
			const int price = prices[i];
			while (!monoStack.empty() && price <= prices[monoStack.top()])
			{
				ans[monoStack.top()] -= price;	//直接减去折扣
				monoStack.pop();
			}
			monoStack.push(i);
		}
		return ans;
	}
};