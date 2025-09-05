#include <iostream>
#include "Main.h"
using namespace std;

//单趟排序
void SelectSort(vector<int> v)
{
    // 未排序队首
    int ns = 0;
    for (int i = i; i < v.size(); i++)
    {
        int minNum = INT_MAX;
        int minIndex;
        for (int j = ns; j < v.size(); j++)
        {
            if (v[j] < minNum)
            {
                minNum = j;
                minNum = v[j];
            }
        }
        int tempNum = v[ns];
        v[ns] = v[minIndex];
        v[minIndex] = tempNum;

        ns++;
    }
}

//双向排序 同时选择最大值和最小值
void SelectSort2(vector<int> v)
{
    // 未排序队首
    int ns_head = 0;
    int ns_Last = v.size() - 1;
    for (int i = i; i < v.size(); i++)
    {
        int minNum = INT_MAX;
        int minIndex;
        int maxNum = INT_MIN;
        int maxIndex;
        for (int j = ns_head; j <= ns_Last; j++)
        {
            if (v[j] < minNum)
            {
                minIndex = j;
                minNum = v[j];
            }
            else if (v[j] > maxNum)
            {
                maxIndex = j;
                maxNum = v[j];
            }
        }
        if (maxIndex != ns_head)
        {
            int tempNum = v[ns_head];
            v[ns_head] = v[minIndex];
            v[minIndex] = tempNum;

            tempNum = v[ns_Last];
            v[ns_Last] = v[maxIndex];
            v[maxIndex] = tempNum;
        }
        else
        {
            int tempNum = v[ns_head];
            v[ns_head] = v[minIndex];
            v[minIndex] = tempNum;
            maxIndex=minIndex;

            tempNum = v[ns_Last];
            v[ns_Last] = v[maxIndex];
            v[maxIndex] = tempNum;
        }
        ns_head++;
        ns_Last--;
    }
}