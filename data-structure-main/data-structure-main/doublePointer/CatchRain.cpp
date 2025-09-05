#include <iostream>
#include <vector>
#include<stack>
using namespace std;
// 接雨水的核心思路就是 计算每个位置能接的水
// 每个位置的水=更小边界-当前的高度
// 1：动态规划来回遍历记住左右边界
// 2: 双指针 指向左右两边 每次移动更小的值(会导致移动的那一边的边界总是更小) 同时记录左右边界
// 3：单调栈

// 动态规划解法
int Ptrap(vector<int> &height)
{
    int ans = 0;
    int len = height.size();
    vector<int> l_dp(len, height[0]);
    vector<int> r_dp(len, height[len - 1]);
    // 左->右 计算每个位置的左边界高度
    for (int i = 1; i < len; ++i)
    {
        l_dp[i] = max(l_dp[i - 1], height[i]);
    }
    // 右->左 计算每个位置的右边界高度
    for (int i = len - 2; i >= 0; --i)
    {
        r_dp[i] = max(r_dp[i + 1], height[i]);
    }
    for (int i = 0; i < len; ++i)
    {
        ans += min(l_dp[i], r_dp[i]) - height[i];
    }
    return ans;
}

// 双指针做法
int Dtrap(vector<int> &height)
{
    int ans = 0;
    int left = 0, right = height.size() - 1;
    int leftMax = 0, rightMax = 0;
    while (left < right)
    {
        leftMax = max(leftMax, height[left]);
        rightMax = max(rightMax, height[right]);
        if (height[left] < height[right])
        {
            ans += leftMax - height[left];
            ++left;
        }
        else
        {
            ans += rightMax - height[right];
            --right;
        }
    }
    return ans;
}

//单调栈法 
//维护一个递减的左边界 这里的每一个左边界其实代表的是和上一个左边界产生的凹槽
//只要有一个比左边界大的右边界 就会产生一个更大的凹槽 同时更新一下栈 将这个凹槽变成最后一个凹槽
int trap(vector<int> &height)
{
    int ans=0;
    int len=height.size();
    stack<int> stk;
    for(int i=0;i<len;++i)
    {
        //2：遇到比左边界大的 就会产生一个更大的凹槽 同时更新左边界
        while (!stk.empty()&&height[i]>height[stk.top()])
        {
            int top=stk.top();
            stk.pop();
            if(stk.empty())
            {
                break;
            }
            //往左边的上面涨
            int left=stk.top();
            int curWidth=i-left-1;
            int curHeight=min(height[left],height[i])-height[top];
            ans+=curHeight*curWidth;
        }
        //1:每次记录一个左边界
        stk.push(i);
    }
    return ans;
}

// 这题虽不困难，但它的扩展就很困难了。日本有个刷题网站的Ｓ难度题就是它的变种，２位矩阵的接雨水，每个位置的雨水高度需要看上下左右４个值。并且，每个位置的高度变化很大。
// int trap(vector<int> &height)
// {
//     int len = height.size();
//     int l = 0, r = len - 1;
//     int ans = 0;
//     while (l < r)
//     {
//         if (height[l] <= height[r])
//         {
//             int tempL = l + 1;
//             int blockV = 0;
//             // 找更高的
//             while (height[tempL] < height[l] && tempL < r)
//             {
//                 blockV + height[tempL];
//                 ++tempL;
//             }
//             ans += min(tempL, l) * (tempL - l) - blockV;
//             l = tempL;
//         }
//         else
//         {
//             int tempR = r - 1;
//             int blockV = 0;
//             while (height[tempR] < height[r] && l < tempR)
//             {
//                 blockV + height[tempR];
//                 --tempR
//             }
//         }
//     }
// }
int main()
{
    vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    cout << "动态规划 计算容量为：" << Ptrap(h) << endl;
    cout << "双指针 计算容量为：" << Dtrap(h) << endl;
}