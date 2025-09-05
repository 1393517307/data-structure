#include <iostream>
#include "sort.h"
using namespace std;

void InsertSort(vector<int> v)
{
    int hs_index = 0;
    for (int i = hs_index + 1; i < v.size(); i++)
    {
        int tempNum = v[i];
        int p=i;
        for (int j = hs_index; j >= 0; j--)
        {
            if (v[j] > tempNum)
            {
                v[j + 1] = v[j];
                p=j;
            }
        }
        v[p]=tempNum;
    }
}