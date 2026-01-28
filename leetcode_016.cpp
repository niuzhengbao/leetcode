#include <vector>

using namespace std;

//Q1.最后一块石头的重量
//有一堆石头，每块石头的重量都是正整数。
//每一回合，从中选出两块 最重的 石头，然后将它们一起粉碎。
//假设石头的重量分别为 x 和 y，且 x <= y。那么粉碎的可能结果如下：
//如果 x == y，那么两块石头都会被完全粉碎；
//如果 x != y，那么重量为 x 的石头将会完全粉碎，而重量为 y 的石头新重量为 y - x。
//最后，最多只会剩下一块石头。返回此石头的重量。如果没有石头剩下，就返回 0。

//方法1：暴力排序。首次排序耗时长，后面排序耗时较短。
#include <stack>
#include <algorithm>
int lastStoneWeight(vector<int>& stones) 
{
	while (!stones.empty())
	{
		std::sort(stones.begin(), stones.end());
		if (stones.size() == 1) {
			return stones.front();	//如果最终只剩下一块石头，则返回这块石头的重量
		}
		const int right = stones.back(); stones.pop_back();		//重量大的石头
		const int left  = stones.back(); stones.pop_back();		//重量小的石头
		if (right != left) {
			stones.push_back(right - left);		//如果重量不一致，则加入碰撞后的重量
		}
	}
	return 0;
}

//方法2：最大堆。二叉树。
#include <queue>
int lastStoneWeight(vector<int>& stones)
{
	//最大堆，顶部是最大值，内部已经智能排序。
	std::priority_queue<int> pq(stones.begin(), stones.end());	
	while (!pq.empty())
	{
		if (pq.size() == 1) {
			return pq.top();
		}
		const int weight1 = pq.top(); pq.pop();
		const int weight2 = pq.top(); pq.pop();
		if (weight1 > weight2) {
			pq.push(weight1 - weight2);	//自动维护堆性质
		}
	}
	return 0;
}

//方法3：优化方法2
int lastStoneWeight(vector<int>& stones)
{
	//最大堆，顶部是最大值，内部已经智能排序。
	std::priority_queue<int> pq(stones.begin(), stones.end());
	//只要石头数量大于1块，则进入碰撞
	while (pq.size() > 1)
	{
		const int heavier = pq.top(); pq.pop();
		const int lighter = pq.top(); pq.pop();
		if (heavier > lighter) {
			pq.push(heavier - lighter);	//自动维护堆性质
		}
	}
	//碰撞结束，如果没有剩余，则返回0；否则返回最终剩余石头的重量。
	return pq.empty() ? 0 : pq.top();
}
