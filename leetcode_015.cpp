#include <stack>

using namespace std;

//Q3.用栈实现队列
//请你仅使用两个栈实现先入先出队列。队列应当支持一般队列支持的所有操作（push、pop、peek、empty）：
//实现 MyQueue 类：
//void push(int x) 将元素 x 推到队列的末尾
//int pop() 从队列的开头移除并返回元素
//int peek() 返回队列开头的元素
//boolean empty() 如果队列为空，返回 true ；否则，返回 false
//说明：
//你 只能 使用标准的栈操作 —— 也就是只有 push to top, peek / pop from top, size, 和 is empty 操作是合法的。
//你所使用的语言也许不支持栈。你可以使用 list 或者 deque（双端队列）来模拟一个栈，只要是标准的栈操作即可。

// 方法1：常规方法。每次都频繁转移，效率低。
class MyQueue {
private:
	stack<int> pushStack, popStack;
public:
	MyQueue() {}
	void push(int x) {
		if (!popStack.empty())
		{
			pushStack.push(popStack.top());
			popStack.pop();
		}
		pushStack.push(x);
	}

	int pop() {
		while (!pushStack.empty())
		{
			popStack.push(pushStack.top());
			pushStack.pop();
		}
		int top = popStack.top();
		popStack.pop();
		while (!popStack.empty())
		{
			pushStack.push(popStack.top());
			popStack.pop();
		}
		return top;
	}

	int peek() {
		while (!pushStack.empty())
		{
			popStack.push(pushStack.top());
			pushStack.pop();
		}
		int top = popStack.top();
		while (!popStack.empty())
		{
			pushStack.push(popStack.top());
			popStack.pop();
		}
		return top;
	}

	bool empty() {
		return pushStack.empty() && popStack.empty();
	}
};

// 方法2：优化版。in只维护push操作，out只维护peek和pop操作。
class MyQueue 
{
public:
	MyQueue() {}
	void push(int x) {
		in.push(x);
	}

	int pop() {
		if (out.empty()) {
			in2out();
		}
		const int top = out.top();
		out.pop();
		return top;
	}

	int peek() {
		if (out.empty()) {
			in2out();
		}
		return out.top();
	}

	bool empty() {
		return in.empty() && out.empty();
	}

private:
	stack<int> in, out;
	void in2out() {
		while (!in.empty()) {
			out.push(in.top());
			in.pop();
		}
		return;
	}
};