#include <iostream>
#include <windows.h>
#include <vector>
#include <unordered_map>
using namespace std;

// 力扣 1. 两数之和
// 思路：用一个哈希表，存储数组中每个元素的值和索引。
// 遍历数组，对于每个元素，计算它与目标值的差值，并在哈希表中查找是否存在该差值。
// 如果存在，则返回两个数的索引。
// 如果不存在，则将当前元素的值和索引存入哈希表中。
// 时间复杂度：O(n)，空间复杂度：O(n)。
vector<int> twoSum(vector<int>& nums,int target){
    unordered_map<int,int> count;
    for(int i = 0 ; i < nums.size(); i++ ) {
        auto it = count.find(target - nums[i]);
        if (it != count.end()) {
            return {it -> second,i};
        }
        count[nums[i]] = i;
    }
    return {};
}


int main(){
    SetConsoleOutputCP(CP_UTF8);
    vector<int> nums = {2,7,11,15};
    int target = 13;
    vector<int> result = twoSum(nums,target);
    cout << result[0] << " " << result[1] << endl;
    return 0;
}