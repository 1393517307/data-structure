#include <iostream>
#include "sort.h"

void Merge_sort(std::vector<int> &v)
{
}

void Merge(std::vector<int> &v, int head, int end)
{
    int mid = (head + end) / 2;
    //1：分治 递归启动
    if (end - head > 0)
    {
        Merge(v, head, mid);
        Merge(v, mid, end);
    }
    std::vector<int> tempV(end - head + 1);
    int l = head;
    int r = mid;
    //2:比较归并
    //TODO索引安全检测
    while (l < mid &&r < end)
    {
        if (v[l] <= v[r])
        {
            tempV.push_back(v[l]);
            l++;
        }
        else
        {
            tempV.push_back(v[r]);
            r++;
        }
    }
    //3:写回原来的表中
    for(int i=head;i<=end;i++)
    {
        v[i]=tempV[i-head];
    }
}
