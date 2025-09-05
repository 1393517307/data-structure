#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
using namespace std;
// 和分治很像
// 这个就是将没一个决策都分别计算出来 然后记录
// 由前面的决策计算出后面每一次的最佳决策

// 爬楼梯
// 因为只有两步
// 所以每一步路径数 都等于前两步路径数之和
int climbStairs(int n)
{
    if (n == 1)
    {
        return 1;
    }
    int pre = 1;
    int cur = 1;
    int next = 0;
    for (int i = 2; i <= n; i++) // d[i]=d[i-1]+d[i-2]  pre=d[i-2] cur=d[i-1]
    {
        next = pre + cur;
        pre = cur;
        cur = next;
    }
    return cur;
}

// 打家劫舍
// 动态转移方程   maxBenefit[i] = max(maxBenefit[i - 1], maxBenefit[i - 2]+ nums[i]);
int rob(vector<int> &nums)
{
    int len = nums.size();
    if (len == 0)
        return 0;
    if (len == 1)
        return nums[0];
    vector<int> maxBenefit(len);
    maxBenefit[0] = nums[0];
    maxBenefit[1] = max(nums[0], nums[1]);
    for (int i = 2; i < len; ++i)
    {
        maxBenefit[i] = max(maxBenefit[i - 1], maxBenefit[i - 2] + nums[i]);
    }
    return maxBenefit[len - 1];
}

// 单词拆分
// 动态转移方程   dp[i]=s.substr(i - wLen, wLen) == word && dp[i- wLen]
// 方法1：wordDict本身作为vector 进行查找元素 时间复杂度高 可以使用unorder_set 存储
// 方法2：虽然减少了wordDict查找的时间，但在对s进行截取 与unorder_set中查找对比的时候 大部分截取的长度都 是浪费的
//        直接遍历字典wordDict中的元素 再根据取出的word长度来截取s  1：减少了 在字典中查找元素的工作 2：直接截取word长度的单词与word对比，就不存在截取长度对不上的字符 3：还能节省转换字典的空间
bool wordBreak(string s, vector<string> &wordDict)
{
    int sLen = s.size();
    vector<bool> dp(sLen + 1, false);
    dp[0] = true;
    for (int i = 1; i <= sLen; ++i)
    {
        for (auto word : wordDict)
        {
            int wLen = word.size();
            if (wLen <= i)
            {
                if (s.substr(i - wLen, wLen) == word && dp[i - wLen])
                {
                    dp[i] = true;
                    break;
                }
            }
        }
    }
    return dp[sLen];
}

// 零钱转换
// dp[i] = min(dp[i - coins[j]] + 1);
// 难点1：动态转移方程，找最小的
// 难点2：上面方程的使用条件是 可以凑整的时候，当不能凑整得排除掉，这里在return的时候进行了排除
int coinChange(vector<int> &coins, int amount)
{
    int Max = amount + 1;
    vector<int> dp(amount + 1, Max);
    dp[0] = 0;
    for (int i = 1; i <= amount; ++i)
    {
        for (int j = 0; j < (int)coins.size(); ++j)
        {
            if (coins[j] <= i)
            {
                dp[i] = min(dp[i], dp[i - coins[j]] + 1);
            }
        }
    }
    return dp[amount] > amount ? -1 : dp[amount];
}

// int coinChange(vector<int> &coins, int amount)
// {
//     // amount+1只是表示一个不可能的极大值，其数量最多为amount张1元
//     vector<int> dp(amount + 1, amount + 1);
//     dp[0] = 0;
//     for (int i = 1; i <= amount; i++)
//     {
//         for (auto coin : coins)
//         {
//             // 只用算大于coin的币值
//             if (i >= coin)
//             {
//                 // 只有当i-coin也被算了dp时 才会赋值
//                 // 这时代表i-coin也大于等于最小币值
//                 dp[i] = min(dp[i], dp[i - coin] + 1);
//             }
//         }
//     }
//     return dp[amount] > amount ? -1 : dp[amount];
// }

// int lengthOfLIS(vector<int> &nums)
// {
//     vector<int> dp(nums.size(), 1);
//     int maxLength = 1;
//     for (int i = 0; i < nums.size(); i++)
//     {
//         for (int j = i - 1; j >= 0; j--)
//         {
//             if (nums[j] < nums[i])
//             {
//                 dp[i] = max(dp[i], dp[j] + 1);
//                 maxLength = max(maxLength, dp[i]);
//             }
//         }
//     }
//     return maxLength;
// }

int lengthOfLIS(vector<int> &nums)
{
    int nLen = nums.size();
    vector<int> dp(nLen, 1);
    int maxDp = 1;
    for (int i = 0; i < nLen; ++i)
    {
        for (int j = 0; j <i; ++j)
        {
            if (nums[i] > nums[j] && dp[j] >= dp[i])
            {
                dp[i] = dp[j] + 1;
            }
        }
        if (dp[i] > maxDp)
        {
            maxDp = dp[i];
        }
    }
    return maxDp;
}

int main()
{
    // vector<int> &nums = {1, 2, 3, 54};
    // rob(nums);

    // vector<string> wordDict = {"leet", "code"};
    // string s = "leetcode";
    // wordBreak(s, wordDict);

    // vector<int> coins = {2};
    // int amount = 3;
    // coinChange(coins, amount);

    vector<int> v = {10, 9, 2, 5, 3, 7, 101, 18};
    lengthOfLIS(v);
}