#include <vector>

using namespace std;

//Q2.查找和最小的 K 对数字
//给定两个以 非递减顺序排列 的整数数组 nums1 和 nums2, 以及一个整数 k 。
//定义一对值(u, v)，其中第一个元素来自 nums1，第二个元素来自 nums2 。
//请找到和最小的 k 个数对(u1, v1), (u2, v2)  ...  (uk, vk) 。

// 方法1：双指针
#include <algorithm>
#include <queue>
vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) 
{
	auto cmp = [&nums1, &nums2](const pair<int, int>& a, const pair<int, int>& b) {
		return nums1[a.first] + nums2[a.second] > nums1[b.first] + nums2[b.second];
	};
	const int m = nums1.size();
	const int n = nums2.size();
	vector<vector<int>> ans;
	std::priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
	for (int i = 0; i < std::min(k, m); i++) {
		pq.emplace(i, 0);
	}
	while (k-- > 0 && !pq.empty()) {
		pair<int, int> idx = pq.top();
		pq.pop();
		ans.emplace_back(initializer_list<int>{ nums1[idx.first], nums2[idx.second] });
		if (idx.second + 1 < n) {
			pq.emplace(idx.first, idx.second + 1);
		}
	}
	return ans;
}


// 方式2：官方题解
#include <queue>
vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) 
{
	auto cmp = [&nums1, &nums2](const pair<int, int>& a, const pair<int, int>& b) {
		return nums1[a.first] + nums2[a.second] > nums1[b.first] + nums2[b.second];
	};
	int m = nums1.size();
	int n = nums2.size();
	vector<vector<int>> ans;
	priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
	for (int i = 0; i < std::min(k, m); i++) {
		pq.emplace(i, 0);
	}
	while (k-- > 0 && !pq.empty()) {
		pair<int, int> value = pq.top();
		pq.pop();
		ans.emplace_back(initializer_list<int>{ nums1[value.first], nums2[value.second] });
		if (value.second + 1 < n) {
			pq.emplace(value.first, value.second + 1);
		}
	}
	return ans;
}