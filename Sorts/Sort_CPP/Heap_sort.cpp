#include <iostream>
#include "Main.h"
using namespace std;

void DownAdjust(int a[],int k,int n)
{
    
}

void HeapSort(vector<int> v)
{
    //建堆
    int Last_Index=v.size()/2-1;
    for(int i=Last_Index;i>=0;i--)
    {
        int bigIndex=v[Last_Index*2]>=v[Last_Index*2+1]?Last_Index*2:Last_Index*2+1;
        if(v[Last_Index]<v[bigIndex])
        {

        }
    }
    //排序
}

// void HeapSort(std::vector<int>& v) {
//     int len = v.size();
//     if (len <= 1) return; // 如果元素个数小于等于1，无需排序

//     // 建堆阶段：构建最大堆
//     int Last_Index = len / 2 - 1; // 最后一个非叶子节点索引
//     for (int i = Last_Index; i >= 0; i--) {
//         int parent = i;
//         // 持续向下调整直到满足堆条件
//         while (parent <= len / 2 - 1) {
//             int left = 2 * parent + 1;
//             int right = 2 * parent + 2;
//             int bigIndex = parent;

//             // 找出父节点和两个子节点中的最大值
//             if (left < len && v[left] > v[bigIndex]) {
//                 bigIndex = left;
//             }
//             if (right < len && v[right] > v[bigIndex]) {
//                 bigIndex = right;
//             }

//             // 如果最大值不是父节点，交换并继续调整
//             if (bigIndex != parent) {
//                 std::swap(v[parent], v[bigIndex]);
//                 parent = bigIndex; // 移动到交换后的位置继续检查
//             } else {
//                 break; // 父节点已是最大值，调整结束
//             }
//         }
//     }

//     // 排序阶段：不断移走堆顶元素并调整堆
//     for (int end = len - 1; end > 0; end--) {
//         std::swap(v[0], v[end]); // 将最大值移到数组末尾
        
//         // 调整新的堆顶
//         int parent = 0;
//         while (parent <= end / 2 - 1) { // 只需检查非叶子节点
//             int left = 2 * parent + 1;
//             int right = 2 * parent + 2;
//             int bigIndex = parent;

//             // 注意：子节点索引不能超过当前堆边界end
//             if (left < end && v[left] > v[bigIndex]) {
//                 bigIndex = left;
//             }
//             if (right < end && v[right] > v[bigIndex]) {
//                 bigIndex = right;
//             }

//             if (bigIndex != parent) {
//                 std::swap(v[parent], v[bigIndex]);
//                 parent = bigIndex;
//             } else {
//                 break;
//             }
//         }
//     }
// }