#include <vector>
#include <queue>

using namespace std;

//Q1.无法吃午餐的学生数量
//学校的自助午餐提供圆形和方形的三明治，分别用数字 0 和 1 表示。所有学生站在一个队列里，每个学生要么喜欢圆形的要么喜欢方形的。
//餐厅里三明治的数量与学生的数量相同。所有三明治都放在一个 栈 里，每一轮：
//如果队列最前面的学生 喜欢 栈顶的三明治，那么会 拿走它 并离开队列。
//否则，这名学生会 放弃这个三明治 并回到队列的尾部。
//这个过程会一直持续到队列里所有学生都不喜欢栈顶的三明治为止。
//给你两个整数数组 students 和 sandwiches ，其中 sandwiches[i] 是栈里面第 i​​​​​​ 个三明治的类型（i = 0 是栈的顶部），
//students[j] 是初始队列里第 j​​​​​​ 名学生对三明治的喜好（j = 0 是队列的最开始位置）。请你返回无法吃午餐的学生数量。

class Solution {
public:
	// 方法1：统计法，也是最佳解法
	int countStudents(vector<int>& students, vector<int>& sandwiches) {
		int count[2] = { 0 };	//统计喜欢三明治0和1的学生数
		for (const int student : students) {
			++count[student];
		}
		for (const int sandwich : sandwiches) {
			if (count[sandwich] == 0) {
				//没有学生喜欢这种三明治了，退出
				break;
			}
			--count[sandwich];	//一个学生拿走了三明治
		}
		return count[0] + count[1];	//剩下的学生数
	}

	// 方法2：队列
	int countStudents(vector<int>& students, vector<int>& sandwiches) {
		std::queue<int> q;
		for (const int student : students) {
			q.push(student);
		}
		int failed = 0;	//失败次数
		//如果累积失败次数等于队列学生数，则说明剩下的学生都拿不到三明治了
		while (!q.empty() && failed < q.size())
		{
			//如果队首学生刚好和栈顶三明治匹配，则拿到三明治然后出队
			if (q.front() == sandwiches.front()) {
				q.pop();	//学生离队
				// [细节] 这里使用 erase 有两个问题：
				// 1.会修改原数组数据；
				// 2.O(n)操作，需要移动后面所有元素。
				// 使用索引会更好，见后面优化版。
				sandwiches.erase(sandwiches.begin());	//减去栈顶的三明治
				failed = 0;	//重置失败次数
			}
			//如果不匹配
			else {
				q.push(q.front());	//队首学生回到队尾
				q.pop();
				++failed;	//失败次数加1
			}
		}
		return q.size();	//返回队列最后剩余无法拿到三明治的学生总数
	}

	// 方法3：队列优化版本
	int countStudents(vector<int>& students, vector<int>& sandwiches) {
		// 将学生数组从动态数组vector变为队列queue
		// [技术] queue是容器适配器，而底层的真正容器是'双端队列'deque
		std::queue<int> q(deque<int>(students.begin(), students.end()));
		int idx = 0;
		int failed = 0;		//失败次数
		while (!q.empty() && failed < q.size())
		{
			//匹配
			const int student = q.front();
			if (student == sandwiches[idx]) {
				q.pop();
				++idx;
				failed = 0;
			}
			//不匹配
			else {
				q.pop();
				q.push(student);
				++failed;
			}
		}
		return q.size();
	}

};