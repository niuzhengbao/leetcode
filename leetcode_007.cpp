#include <string>
#include <vector>
#include <stack>

using namespace std;

int main() {
	Solution solution;
	vector<string> logs = { "0:start:0", "1:start:2", "1:end:5", "0:end:6" };
	solution.exclusiveTime(1, logs);
	return 0;
}

// 有一个 单线程 CPU 正在运行一个含有 n 道函数的程序。每道函数都有一个位于  0 和 n - 1 之间的唯一标识符。
// 函数调用 存储在一个 调用栈 上 ：当一个函数调用开始时，它的标识符将会推入栈中。而当一个函数调用结束时，它的标识符将会从栈中弹出。
// 标识符位于栈顶的函数是 当前正在执行的函数 。每当一个函数开始或者结束时，将会记录一条日志，包括函数标识符、是开始还是结束、以及相应的时间戳。
// 给你一个由日志组成的列表 logs ，其中 logs[i] 表示第 i 条日志消息，该消息是一个按 "{function_id}:{"start" | "end"}:{timestamp}" 
// 进行格式化的字符串。例如，"0:start:3" 意味着标识符为 0 的函数调用在时间戳 3 的 起始开始执行 ；
// 而 "1:end:2" 意味着标识符为 1 的函数调用在时间戳 2 的 末尾结束执行。注意，函数可以 调用多次，可能存在递归调用 。
// 函数的 独占时间 定义是在这个函数在程序所有函数调用中执行时间的总和，调用其他函数花费的时间不算该函数的独占时间。
// 例如，如果一个函数被调用两次，一次调用执行 2 单位时间，另一次调用执行 1 单位时间，那么该函数的 独占时间 为 2 + 1 = 3 。
// 以数组形式返回每个函数的 独占时间 ，其中第 i 个下标对应的值表示标识符 i 的函数的独占时间。

class Solution {
public:
	// 方法1：栈顶永远是正在执行的函数，并使用prevTime来记录上次事件的时间节点。
	vector<int> exclusiveTime(int n, vector<string>& logs) {
		vector<int> ans(n, 0);
		//正在执行的函数栈，栈顶永远是正在执行的函数id
		//start入栈，end出栈。每次事件都加上对应函数的执行时间。
		stack<int> callStack;	// 调用栈	
		int prevTime = 0;		// [注意]这里prevTime指的是start的时间，如果是end的时间，则要+1
		for (const auto& log : logs)
		{
			const int currTime = timestamp(log);
			if (status(log) == "start")
			{
				// 有函数开始执行
				if (!callStack.empty()) {
					ans[callStack.top()] += currTime - prevTime;	// 记录执行中函数所用的时间	
				}
				callStack.push(funcId(log));						// 将此刻开始执行的函数入栈
				prevTime = currTime;								// 更新时间点
			}
			else
			{
				// 有函数执行结束
				ans[callStack.top()] += currTime - prevTime + 1;	// 记录执行中函数所用的时间
				callStack.pop();									// 将此刻结束执行的函数出栈
				prevTime = currTime + 1;							// 更新时间点
			}
		}
		return ans;
	}

private:
	int funcId(const string& log) {
		size_t pos = log.find(':');
		return std::stoi(log.substr(0, pos));
	}
	string status(const string& log) {
		size_t first = log.find(':');
		size_t second = log.find(':', first + 1);
		return log.substr(first + 1, second - first -1);
	}
	int timestamp(const string& log) {
		size_t last = log.find_last_of(':');
		return std::stoi(log.substr(last + 1));
	}
};