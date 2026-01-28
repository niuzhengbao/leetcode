#include <string>
#include <vector>
#include <stack>
#include <unordered_map>
#include <functional>

using namespace std;
//逆波兰表达式求值
//给你一个字符串数组 tokens ，表示一个根据 逆波兰表示法 表示的算术表达式。
//请你计算该表达式。返回一个表示表达式值的整数。
//注意：
//有效的算符为 '+'、'-'、'*' 和 '/' 。
//每个操作数（运算对象）都可以是一个整数或者另一个表达式。
//两个整数之间的除法总是 向零截断 。
//表达式中不含除零运算。
//输入是一个根据逆波兰表示法表示的算术表达式。
//答案及所有中间计算结果可以用 32 位 整数表示。
//

class Solution {
public:
	// 方法1：正常解法
	inline bool isOperator(const string& token) {
		return	token == "+" || token == "-" || token == "*" || token == "/";
	}
	int evalRPN(vector<string>& tokens) {
		stack<int> operands;	//操作数栈
		for (const auto& token : tokens)
		{
			if (isOperator(token))
			{
				int right = operands.top(); operands.pop();
				int left = operands.top(); operands.pop();
				if (token == "+")		operands.push(left + right);
				else if (token == "-")	operands.push(left - right);
				else if (token == "*")	operands.push(left * right);
				else if (token == "/")  operands.push(left / right);
			}
			else {
				operands.push(std::stoi(token));
			}
		}
		return operands.top();	//最后栈顶即为结果
	}

	// 方法2：无序哈希表：unordered_map
	std::unordered_map<string, std::function<int(int, int)>> ops = {
		{"+", [](int a, int b) { return a + b; }},
		{"-", [](int a, int b) { return a - b; }},
		{"*", [](int a, int b) { return a * b; }},
		{"/", [](int a, int b) { return a / b; }}
	};
	int evalRPN(vector<string>& tokens) {
		stack<int> operands;	//操作数栈
		for (const auto& token : tokens)
		{
			if (ops.count(token))	//检查是否有操作数
			{
				int right = operands.top();	operands.pop();
				int left  = operands.top(); operands.pop();
				operands.push(ops[token](left, right));
			}
			else
			{
				operands.push(std::stoi(token));
			}
		}
		return operands.top();	//最后栈顶即为结果
	}
	// 方法3：一点优化
	int evalRPN(vector<string>& tokens) {
		stack<int> operands;	//操作数栈
		for (const auto& token : tokens)
		{
			// [语义] c之所以使用count是为了类似容器接口保持一致，这里确实是统计token在unorder_map里出现的次数，
			// 只不过unorder_map数据类型中最多出现一次而已，所以此处count可以理解为查询ops中是否有token。
			if (!ops.count(token)) {
				operands.push(std::stoi(token));
				continue;
			}
			int right = operands.top();	operands.pop();
			int left = operands.top(); operands.pop();
			//方式1：如果token不存在，则会插入；
			// [语义] "给我这个token的值，如果不存在就创建一个"
			//operands.push(ops[token](left, right));
			//方式2：如果token不存在，则会报out_of_range异常，更有利于开发阶段发现错误。
			// [语义] "我知道这个token存在，给我它的值"
			operands.push(ops.at(token)(left, right));
		}
		return operands.top();	//最后栈顶即为结果
	}
};