#include <vector>

using namespace std;

int timeRequiredToBuy(vector<int>& tickets, int k);

int main()
{
	vector<int> tickets = { 2, 3, 2 };
	int time = timeRequiredToBuy(tickets, 2);
	return time;
}

//Q2.买票需要的时间
//有 n 个人前来排队买票，其中第 0 人站在队伍 最前方 ，第(n - 1) 人站在队伍 最后方 。
//给你一个下标从 0 开始的整数数组 tickets ，数组长度为 n ，其中第 i 人想要购买的票数为 tickets[i] 。
//每个人买票都需要用掉 恰好 1 秒 。一个人 一次只能买一张票 ，如果需要购买更多票，
// 他必须走到  队尾 重新排队（瞬间 发生，不计时间）。如果一个人没有剩下需要买的票，那他将会 离开 队伍。
//返回位于位置 k（下标从 0 开始）的人完成买票需要的时间（以秒为单位）。

// 方法1：使用idx循环，k的位置不同，实时判断k是否完成购买任务
int timeRequiredToBuy(vector<int>& tickets, int k) 
{
	int time = 0;
	int idx = 0;
	while (tickets[k] > 0) {			//关键：一直循环到第k个人买完票
		if (idx == tickets.size())		//防止越界
			idx = 0;					
		if (tickets[idx] != 0) {		//如果这个人还需要买票
			--tickets[idx];				//买一张票
			++time;						//时间+1秒
		}
		++idx;							//轮到下一个人
	}
	return time;
}

// 方法2：数学
#include <algorithm>
int timeRequiredToBuy(vector<int>& tickets, int k) 
{
	const size_t n = tickets.size();
	int time = 0;
	for (size_t i = 0; i < n; i++)
	{
		// [技术] 这里的条件判断可以写成如下一行即可，但是会牺牲一些可读性。
		// time += std::min(tickets[i], tickets[k] - (int)(i > k));		//bool->int的转换
		// time += std::min(tickets[i], tickets[k] - (i > k ? 1 : 0));	//三目运算符，语义更加清晰
		
		// 传统写法：
		if (i <= k)
			//在k前面或者就是k的人
			time += std::min(tickets[i], tickets[k]);
		else
			//在k后面的人，要比k少买一张票
			time += std::min(tickets[i], tickets[k] - 1);
	}
	return time;
}

// 方法3：队列
#include <queue>
int timeRequiredToBuy(vector<int>& tickets, int k) 
{
	std::queue<int> q(std::deque<int>(tickets.begin(), tickets.end()));
	int time = 0;
	while (!q.empty())
	{
		++time;		//首先计算此次的买票时间，直接+1
		//如果轮到第k个人，并且仅需再买一张就结束
		if (k == 0 && q.front() == 1)
			break;
		//如果队首的人需要购买的票>1张，则购买后，继续回到队尾
		if (q.front() > 1) {
			q.push(q.front() - 1);
		}
		q.pop();
		//索引：如果到队首，则移到队尾；否则向前移动一位
		k = (k == 0) ? q.size() - 1 : k - 1;
		// [技术] 取模运算，但是此处不适合，因为除法/取模运算较慢，
		// 不适合放入在循环中。
		//k = (k - 1 + q.size()) % q.size();	
	}
	return time;
}

// 方法4：队列优化。队列使用索引，而非每个人的票数
int timeRequiredToBuy(vector<int>& tickets, int k) 
{
	if (tickets.empty()) {
		return 0;
	}
	const size_t n = tickets.size();
	std::queue<int> q;
	for (size_t i = 0; i < n; i++) {
		q.push(i);	//队列中使用索引
	}
	int time = 0;
	while (true)
	{
		//获取当前队首购票者的索引
		const int idx = q.front();
		q.pop();
		//当前人买一张票
		--tickets[idx];
		++time;
		//如果是目标人物k，并且票已买完，结束
		if (idx == k && tickets[idx] == 0) {
			break;
		}
		//如果当前购票者仍需购票，则排到队尾
		if (tickets[idx] > 0) {
			q.push(idx);
		}
	}
	return time;
}

