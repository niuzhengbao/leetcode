#include <vector>

using namespace std;

//Q1.加一
//给定一个表示 大整数 的整数数组 digits，其中 digits[i] 是整数的第 i 位数字。
//这些数字按从左到右，从最高位到最低位排列。这个大整数不包含任何前导 0。
//将大整数加 1，并返回结果的数字数组。

class Solution {
public:
	//方法1：从后向前处理
	vector<int> plusOne(vector<int>& digits) {
		const int n = digits.size();
		for (int i = n - 1; i >= 0; --i)
		{
			if (digits[i] < 9) {
				// [细节]++obj前自增，没有临时对象，性能更好；
				// obj++后自增，有临时对象，先拷贝，再修改。
				++digits[i];	//没有进位，直接+1
				return digits;
			} else {
				digits[i] = 0;	//当前位变为0，进位继续
			}
		}
		//如果到这个位置，说明原数组所有位都是9，现在均已置0，需要在开头插入1。
		// [细节] insert: 构造临时int(1)，然后移动到容器；
		// emplace: 直接在容器位置构造int(1)，性能更好。
		// 这些对于基本数据类型影响不大，但是对于复杂类型，区别明显。
		//digits.insert(digits.begin(), 1);	
		digits.emplace(digits.begin(), 1);	//更优，但是没有insert的可读性好
		return digits;
	}
	//方法2：使用carry进位变量。不如方法1清晰，仅提供关于"进位"场景的思路。
	vector<int> plusOne(vector<int>& digits) {
		const int n = digits.size();
		int carry = 1;	//开始进位为1，同时表示对末位+1
		for (int i = n - 1; i >= 0; i--)
		{
			const int sum = digits[i] + carry;
			digits[i] = sum % 10;	//模运算
			carry = sum / 10;		//除法运算
			//如果 carry == 0 说明进位结束
			if (carry == 0) {
				break;
			}
		}
		// 如果到这里carry仍然进位，说明原数组全为9，且现在均已置0，
		// 需要在开头插入1。
		if (carry == 1) {
			digits.insert(digits.begin(), 1);
		}
		return digits;
	}

};