#include <iostream>
#include "sort.h"
using namespace std;

void Bubbing_sort(vector<int> v)
{
    for (int i = 0; i < v.size(); i++)
    {
        int p = -1;
        for (int j = 0; j < v.size() - i; j++)
        {
            if (v[j] > v[j + 1])
            {
                p = 0;
                int tempNum = v[j + 1];
                v[j + 1] = v[j];
                v[j] = tempNum;
            }
        }
        if (p == -1)
        {
            break;
        }
    }
}