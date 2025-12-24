// tree.hpp

#include <vector>
#include <unordered_set>
#include "logger.hpp"

namespace graph
{
    template <typename ValType = int>
    class TreeNode;
} // namespace graph

namespace graph::tree
{
    template <typename ValType = int>
    void removeTree(graph::TreeNode<ValType> *root);

    template <typename ValType = int>
    void printTree(const TreeNode<ValType> *root, const std::string &prefix = "", bool is_last = true);

} // namespace graph::tree

template <typename ValType>
class graph::TreeNode
{
public:
    using ChildrenContainer = std::vector<TreeNode *>;

private:
    ValType val_;
    ChildrenContainer children_ = {};

public:
    TreeNode() = default;
    TreeNode(const ValType &value) : val_(value) {}
    TreeNode(ValType &&value) : val_(value) {}

public:
    ValType &val() { return this->val_; }
    ValType &data() { return this->val_; }
    ChildrenContainer &children() { return this->children_; }
    TreeNode *&left()
    {
        if (this->children().size() < 1)
            this->children().resize(2, nullptr);

        return this->children().at(0);
    }

    TreeNode *&right()
    {
        if (this->children().size() < 2)
            this->children().resize(2, nullptr);

        return this->children().at(1);
    }

    const ValType &val() const { return this->val_; }
    const ValType &data() const { return this->val_; }
    const ChildrenContainer &children() const { return this->children_; }
    TreeNode *left() const
    {
        if (this->children().size() >= 1)
            return this->children().at(0);
        else
            return nullptr;
    }

    TreeNode *right() const
    {
        if (this->children().size() >= 2)
            return this->children().at(1);
        else
            return nullptr;
    }
};

template <typename ValType>
void graph::tree::removeTree(graph::TreeNode<ValType> *root)
{
    if (root == nullptr)
        return;

    using TreeNode = graph::TreeNode<ValType>;

    graph::queue<TreeNode *> Q;

    // 防止树中有环
    std::unordered_set<TreeNode *> visited;

    Q.push(root);
    visited.insert(root);

    while (!Q.empty())
    {
        TreeNode *current = Q.front();
        Q.pop();

        for (TreeNode *child : current->children())
        {
            if (visited.find(child) == visited.end())
            {
                Q.push(child);
            }
        }
    }

    for (TreeNode *node : visited)
    {
        delete node;
    }

    root = nullptr;
}

template <typename ValType>
void graph::tree::printTree(const TreeNode<ValType> *root, const std::string &prefix, bool is_last)
{
    using logger::print;
    if (root == nullptr)
        return;

    // 打印当前节点
    print(prefix);
    if (prefix.empty())
    {
        // 根节点没有前缀
        print(root->val(), "\n");
    }
    else
    {
        // 子节点根据is_last使用不同前缀
        print("|- ", root->val(), "\n");
    }

    // 处理子节点
    const auto &children = root->children();
    for (size_t i = 0; i < children.size(); ++i)
    {
        bool last_child = (i == children.size() - 1);
        std::string new_prefix = prefix;
        if (prefix.empty())
        {
            new_prefix += " ";
        }
        else if (is_last)
        {
            new_prefix += "    ";
        }
        else
        {
            new_prefix += "|   ";
        }
        printTree(children[i], new_prefix, last_child);
    }
}