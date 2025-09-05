#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// 双指针:通过两个指针来维持某种平衡
// 当我们需要枚举数组中的两个元素时，如果我们发现随着第一个元素的递增，第二个元素是递减的，那么就可以使用双指针的方法
// 滑动窗口更像是一种扫描 用一个窗口扫描一段数据 来寻找特殊区间

// 求水桶最大容量
// v=min(h)*L  使用两个指针指向两边 其中一个指针向中间移动 l就会减小 那么就需要h增加
// area=w*min(min(height[l],height[r]) 因为面积由最小短板决定，每次想办法改变最小短板的思路
int maxArea(vector<int> &height)
{
    int l = 0, r = height.size() - 1;
    int ans = (r - l) * min(height[l], height[r]);
    while (l < r)
    {
        if (height[l] <= height[r])
        {
            ++l;
        }
        else
        {
            --r;
        }
        int area = (r - l) * min(height[l], height[r]);
        ans = max(area, ans); // 找更大的H
    }
    return ans;
}

// 找和
// 最大值 +最小值  大了=》最大值减小   小了=》最大值增大
vector<int> twoSum(vector<int> &numbers, int target)
{
    int nLen = numbers.size();
    int low = 1, high = nLen - 1;
    while (low < high)
    {
        int sum = numbers[low] + numbers[high];
        if (sum == target)
        {
            return vector<int>{low, high};
        }
        else if (sum > target)
        {
            high--;
        }
        else
        {
            low++;
        }
    }
    return {-1, -1};
}

// void QuickSort(vector<int> &nums, int start, int end)
// {
//     int l=start,int r=end;
//     if (r - l <= 0)
//     {
//         return;
//     }
//     int pivot = nums[l];
//     bool pLeft = true;//标志坑位 在左边
//     while (l < r)
//     {
//         if (pLeft)
//         {
//             while (nums[r] >= pivot&&l < r)
//             {
//                 r--;
//             }
//             nums[l] = nums[r];
//             pLeft = false;
//         }
//         else
//         {
//             while (nums[l] <= pivot&&l < r)
//             {
//                 l++;
//             }
//             nums[r] = nums[l];
//             pLeft = true;
//         }
//     }
//     QuickSort(nums,start,l);
//     QuickSort(nums,r,end);
// }

// 三数之和
vector<vector<int>> threeSum(vector<int> &nums)
{
    sort(nums.begin(), nums.end());
    int len = nums.size();
    vector<vector<int>> ans;
    for (int i = 0; i < len; ++i)
    {
        int m = len - 1;
        for (int j = i + 1; j < len; ++j)
        {
            if (j > i + 1 && nums[j] == nums[j - 1])
            {
                continue;
            }
            int c = -(nums[i] + nums[j]);
            while (m > j && nums[m] > c)
            {
                --m;
            }
            if (nums[m] == c)
            {
                ans.push_back({nums[i], nums[j], nums[m]});
            }
            if (m == j + 1)
            {
                break;
            }
        }
    }
    return ans;
}

int main()
{
}

