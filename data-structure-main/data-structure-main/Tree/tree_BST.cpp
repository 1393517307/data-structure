#include <vector>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// 数组转化成平衡二叉搜索数
// 二叉搜索树的 中序遍历是升序的。 为了使每左右树平衡，每次使用中间节点做根节点，有多种树
TreeNode *sortedArrayToBST(vector<int> &nums)
{
    int len = nums.size();
    return helper(nums, 0, len - 1);
}
TreeNode *helper(vector<int> &nums, int left, int right)
{
    if (left > right)
        return nullptr;
    int mid = left + (right - left) / 2;
    TreeNode *root = new TreeNode(nums[mid]);
    root->left = helper(nums, left, mid - 1);
    root->right = helper(nums, mid + 1, right);
    return root;
}

// 判断是否是二叉搜索树
bool isValidBST(TreeNode *root)
{
    return isValidBSTHelper(root, root->val);
}

bool isValidBSTHelper(TreeNode *root, int parentValue)
{
    if (!root)
        return true;
    auto leftPtr = root->left;
    auto rightPtr = root->right;
    bool isBST_left = true;
    bool isBST_right = true;
    if (!leftPtr)
    {
        isBST_left = isBST_left && leftPtr->val < root->val && leftPtr->val < parentValue;
        isBST_left = isBST_left && isValidBSTHelper(leftPtr, root->val);
    }
    if (!rightPtr)
    {
        isBST_right = isBST_right && rightPtr->val > root->val && rightPtr->val > parentValue;
        isBST_right = isBST_right && isValidBSTHelper(rightPtr, root->val);
    }
    return isBST_left && isBST_right;
}

int main()
{
}