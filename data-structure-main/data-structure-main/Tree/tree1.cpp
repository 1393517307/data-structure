#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <unordered_map>
using namespace std;

struct TreeNode
{
  int val;
  TreeNode *left;
  TreeNode *right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {};
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {};
  TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {};
};

int arr[] = {5, 4, 8, 11, -1, 13, 4, 7, 2, -1, -1, -1, 1};
int length = sizeof(arr) / sizeof(arr[0]);
int *p = arr;
int *endArr = arr + length;           // 地址相加减只能进行指针偏移


void PreCreatTree(TreeNode *&bitTree) // 指针只是一个变量，和引用还是有差别的，引用是直接改变传进来的变量，指针做参数不会对指针变量进行更新赋值
{
  if (p == endArr) // 最后一个元素不
  {
    return;
  }
  if (*p == -1) // 空元素
  {
    bitTree = nullptr;
    p++;
    return;
  }
  int num = *p;
  p++;
  bitTree = new TreeNode(num);
  PreCreatTree(bitTree->left);
  PreCreatTree(bitTree->right);
}

//[3,9,20,15,7]   in:[9,3,15,20,7]
TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder)
{
  int size = inorder.size();
  if (size == 0)
  {
    return nullptr;
  }
  int rootData = preorder[0];
  TreeNode *root = new TreeNode(rootData);
  int pos;
  for (int i = 0; i < size; i++)
  {
    if (inorder[i] == rootData)
      pos = i;
  }
  if (size == 1)
    return root;
  vector<int> lftInOrder(inorder.begin(), inorder.begin() + pos);
  int number = lftInOrder.size();
  vector<int> leftPreOrder(preorder.begin() + 1, preorder.begin() + 1 + number);

  vector<int> rgtInOrder(inorder.begin() + 1 + pos, inorder.end());
  vector<int> rgtPreOrder(preorder.begin() + 1 + number, preorder.end());
  root->left = buildTree(leftPreOrder, lftInOrder);
  root->right = buildTree(rgtPreOrder, rgtInOrder);
  return root;
}

// unordered_map<int, int> indx;
// TreeNode* build(vector<int>& inorder, vector<int>& postorder, int inStart) {
//     if (inorder.empty() || postorder.empty()) return nullptr;
//     int rootData = postorder.back();
//     TreeNode* node = new TreeNode(rootData);
//     postorder.pop_back();  // Remove the root element from postorder for next recursion
//     int pos = indx[rootData];
//     if (pos > inStart) {
//         vector<int> lInOrder(inorder.begin() + inStart, inorder.begin() + pos);
//         vector<int> lPsOrder(postorder.begin(), postorder.begin() + lInOrder.size());
//         node->left = build(lInOrder, lPsOrder, inStart);
//     }
//     if (pos < inorder.size() - 1) {
//         vector<int> rInOrder(inorder.begin() + pos + 1, inorder.end());
//         vector<int> rPsOrder(postorder.begin() + lInOrder.size(), postorder.end());
//         node->right = build(rInOrder, rPsOrder, pos + 1);
//     }
//     return node;
// }

// TreeNode* buildTreePost(vector<int>& inorder, vector<int>& postorder)
// {
//     int size=inorder.size();
//     for(int i=0;i<size;i++)
//     {
//        indx[inorder[i]]=i;
//     }
//     return build(inorder,postorder,0);
// }

// /：inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]

// 前序遍历树
void PrePrintTree(TreeNode *treeNode)
{
  if (treeNode == nullptr)
    return;
  cout << (treeNode->val) << "--";
  PrePrintTree(treeNode->left);
  PrePrintTree(treeNode->right);
}

// 中序遍历
// 就是对每个根节点遍历到最左边 回溯一个 放入右节点
vector<int> inorderTraversal(TreeNode *root)
{
  vector<int> ans;
  stack<TreeNode *> stk;
  TreeNode *cur = root;
  while (cur || !stk.empty())
  {
    // 这里有个易错点: 如果判断条件为 stk.top()->left 则会重复遍历左节点 进入死循环
    // 只有配合cur cur是一直指向新节点的，当指向新节点不为空时才进行加入左节点（有可能会回到上一个节点）
    // 1:指向最左边节点 直到最null
    while (cur)
    {
      stk.push(cur);
      cur = cur->left;
    }
    // 2:回溯一个 就是中间节点
    cur = stk.top();
    stk.pop();
    ans.push_back(cur->val);
    // 3:同时放入右节点进行相同的操作
    cur = cur->right;
  }
  return ans;
}

// bfs dfs 都能做
// 树最大高度
int maxDepth(TreeNode *root)
{
  if (!root)
  {
    return 0;
  }
  queue<TreeNode *> que;
  que.push(root);
  int h = 0;
  while (!que.empty())
  {
    int size = que.size();
    while (size > 0)
    {
      TreeNode *cur = que.front();
      que.pop();
      if (cur->left)
      {
        que.push(cur->left);
      }
      if (cur->right)
      {
        que.push(cur->right);
      }
      --size;
    }
    h++;
  }
  return h;
}

// 反转树
// 就一直交换左右子树位置
TreeNode *invertTree(TreeNode *root)
{
  if (!root)
    return root;
  queue<TreeNode *> que;
  que.push(root);
  while (!que.empty())
  {
    TreeNode *front = que.front();
    que.pop();
    TreeNode *left = front->left;
    front->left = front->right;
    front->right = left;
    if (front->left)
      que.push(front->left);
    if (front->right)
      que.push(front->right);
  }
  return root;
}

bool Check(TreeNode *left, TreeNode *right)
{
  if (!left && !right)
    return true;
  if (!left || !right)
    return false;
  return left->val == right->val && Check(left->left, right->right) && Check(left->right, right->left);
}
// 是否是对称数树
// 一直判断左子树是否等于右子树
bool isSymmetric(TreeNode *root)
{
  return Check(root->left, root->right);
}

// 对称树
// 一层一层来检查是否相等
// bool isSymmetric(TreeNode *root)
// {
//   if (root == nullptr)
//   {
//     return true; // 空树是对称的
//   }
//   queue<TreeNode *> leftNodes;
//   queue<TreeNode *> rightNodes;
//   leftNodes.push(root->left);
//   rightNodes.push(root->right);
//   while (!leftNodes.empty() && !rightNodes.empty())
//   {
//     TreeNode *tempLNode = leftNodes.front();
//     TreeNode *tempRNode = rightNodes.front();
//     leftNodes.pop();
//     rightNodes.pop();
//     if (tempLNode == nullptr && tempRNode == nullptr)
//     {
//       continue;
//     }
//     if (tempLNode == nullptr || tempRNode == nullptr || tempLNode->val != tempRNode->val)
//     {
//       return false;
//     }
//     leftNodes.push(tempLNode->left);
//     leftNodes.push(tempLNode->right);
//     rightNodes.push(tempRNode->right);
//     rightNodes.push(tempRNode->left);
//   }
//   return leftNodes.empty() && rightNodes.empty();
// }

// 相同树
bool isSameTree(TreeNode *p, TreeNode *q)
{
  if (p == nullptr && q == nullptr) // 都为空
  {
    return true;
  }
  if (p == nullptr || q == nullptr || p->val != q->val) // 两边不同
  {
    return false;
  }
  return isSameTree(p->left, q->left) && isSameTree(p->right, q->right); // 当前层相同，比较下一层
}

// 反转树 dfs
TreeNode *invertTree(TreeNode *root)
{
  if (root == nullptr)
    return nullptr;
  TreeNode *tempNode = root->left;
  root->left = root->right;
  root->right = tempNode;
  if (root->left != nullptr)
    invertTree(root->left);
  if (root->right != nullptr)
    invertTree(root->right);
  return root;
}

// 二叉树的直径
// 先遍历到最左边 再看看有没有右节点一直反复遍历到底
// 然后 每个节点的直径=左右节点深度和+1  所以回溯的过程中用一个字典保存子节点的深度
int diameterOfBinaryTree(TreeNode *root)
{
  if (root == nullptr)
  {
    return 0;
  }
  stack<TreeNode *> st;
  unordered_map<TreeNode *, int> depth_map; // 记录深度 （节点数
  TreeNode *current = root;
  TreeNode *lastNode = nullptr; // 上一次弹出的对象 防止重复访问
  int ans = 0;
  // 1：先左边走到底 记录最左边的边
  while (current != nullptr)
  {
    st.push(current);
    current = current->left;
  }
  while (!st.empty())
  {
    TreeNode *node = st.top();
    // 2：对（所有）右子树进行走到底
    if (node->right != nullptr && node->right != lastNode)
    {
      current = node->right;
      // 同时还有左子树
      while (current != nullptr)
      {
        st.push(current);
        current = current->left;
      }
    }
    // 3：回溯算值
    else
    {
      st.pop();
      int left_depth = 0, right_depth = 0;
      if (node->left != nullptr)
      {
        left_depth = depth_map[node->left];
      }
      if (node->right != nullptr)
      {
        right_depth = depth_map[node->right];
      }
      int current_depth = max(left_depth, right_depth) + 1;
      depth_map[node] = current_depth;
      ans = max(ans, left_depth + right_depth + 1);
      lastNode = node;
    }
  }
  return ans - 1;
}

// 二叉树的层序遍历
//使用 队列
vector<vector<int>> levelOrder(TreeNode *root)
{
  vector<vector<int>> ans;
  if (!root)
  {
    return ans;
  }
  queue<TreeNode *> que;
  que.push(root);
  while (!que.empty())
  {
    int size = que.size();
    ans.push_back(vector<int>());
    while (size > 0)
    {
      TreeNode *cur = que.front();
      que.pop();
      ans.back().push_back(cur->val);
      if (cur->left)
      {
        que.push(cur->left);
      }
      if (cur->right)
      {
        que.push(cur->right);
      }
      --size;
    }
  }
  return ans;
}

// 目标路径和 wfs
// bool hasPathSum(TreeNode *root, int targetSum)
// {
//   if (root == nullptr)
//     return false;
//   queue<TreeNode *> nodes;
//   queue<int> targets;
//   nodes.push(root);
//   targets.push(root->val);
//   while ((!nodes.empty()))
//   {
//     int size = nodes.size();
//     while (size > 0)
//     {
//       TreeNode *tempNode = nodes.front();
//       nodes.pop();
//       int parentNum = targets.front();
//       targets.pop();
//       if (tempNode->left == nullptr && tempNode->right == nullptr && parentNum == targetSum) // 获得目标深度的 叶子结点 返回true
//         return true;
//       if (tempNode->left != nullptr)
//       {
//         nodes.push(tempNode->left);
//         targets.push(parentNum + (tempNode->left->val));
//       }
//       if (tempNode->right != nullptr)
//       {
//         nodes.push(tempNode->right);
//         targets.push(parentNum + (tempNode->right->val));
//       }
//     }
//   }
//   return false;
// }
//[5,4,8,11,null,13,4,7,2,null,null,null,1]

int main()
{
  // TreeNode* root;
  // PreCreatTree(root);
  // PrePrintTree(root);

  // inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
  //  vector<int> v{9,3,15,20,7};
  //  vector<int> v2{9,15,7,20,3};
  //  TreeNode* root=buildTreePost(v,v2);
  //  PrePrintTree(root);
}