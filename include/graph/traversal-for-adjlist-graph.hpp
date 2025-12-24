// traversal-for-adjlist-graph.hpp

#include "traversal.hpp"
#include "graph.hpp"
#include "adjacency-list-graph.hpp"
#include "tree.hpp"
#include <stack>
#include <queue>
#include <vector>

namespace graph
{
    namespace traversal::adj_list
    {
        template <typename ExternalKey,
                  template <typename> class ContainerTemplate>
        class Traversal;
    } // namespace traversal_for_adjlist
}

template <typename ExternalKey,
          template <typename> class ContainerTemplate>
class graph::traversal::adj_list::Traversal
{
public:
    using Graph = graph::AdjList<ExternalKey>;
    using UidMapper = std::function<uid_type(const ExternalKey &key)>;

private:
    using Underly = ContainerTemplate<uid_type>;
    using TraversalContainer = graph::traversal::TraversalContainer<uid_type, Underly>;
    using Vertex = graph::adj_list_node::Vertex;
    using Edge = graph::adj_list_node::Edge;
    using TreeNode = graph::TreeNode<uid_type>;

private:
    // 引用要遍历的图
    Graph &G;

    // 引用图的键值映射函数
    UidMapper &uid_mapper;

    // 生成树根节点
    TreeNode *root = nullptr;

    // 访问序列
    std::vector<uid_type> access_sequence = {};

    // 用于记录生成过的树节点
    std::unordered_map<uid_type, TreeNode *> tree_nodes;

public:
    // 构造函数, 绑定图和键值映射
    Traversal(Graph &g) : G(g), uid_mapper(g.get_uid_mapper()) {}

    // 析构函数, 释放生成树
    ~Traversal() { removeTree(); }

    // 释放生成树
    void removeTree() { graph::tree::removeTree<uid_type>(root); }

    // 从特定顶点开始遍历
    std::vector<uid_type> &startFromKey(const ExternalKey &key)
    {
        return this->startFromUid(uid_mapper(key));
    }

    // 从特定顶点开始遍历
    std::vector<uid_type> &startFromUid(const uid_type uid);

    // 直接获取已有的访问序列
    std::vector<uid_type> &get_access_sequence() { return this->access_sequence; }

    // 直接获取已有的访问序列
    const std::vector<uid_type> &get_access_sequence() const { return this->access_sequence; }

    // 获取生成树根节点
    TreeNode *get_root() { return this->root; }
};

template <typename ExternalKey,
          template <typename> class ContainerTemplate>
inline std::vector<graph::uid_type> &graph::traversal::adj_list::Traversal<ExternalKey, ContainerTemplate>::startFromUid(const uid_type uid)
{
    // 清空已有访问序列
    this->access_sequence.clear();

    // 清空已有生成树
    this->removeTree();

    // 清空树节点哈希表
    this->tree_nodes.clear();

    // 图中不包含该节点,直接返回
    if (!this->G.doHaveVertexFromUid(uid))
    {
        return access_sequence;
    }

    // 创建新的生成树
    this->root = new TreeNode(uid);

    // 使用给定的容器进行遍历
    // 若是栈, 则是深度优先;
    // 若是队列, 则是广度优先;
    // 亦可使用其他自定义容器遍历
    // 自定义容器的成员函数必须包含:
    // push, pop, top, empty
    TraversalContainer to_visit;

    // 加入起点
    to_visit.push(uid);
    this->tree_nodes[uid] = root;

    // 开始遍历
    while (!to_visit.empty())
    {
        // 获取顶部顶点的 uid
        uid_type current_vex_uid = to_visit.top();
        to_visit.pop();

        // 将当前顶点加入访问序列末端
        access_sequence.push_back(current_vex_uid);

        // 获取当前顶点对应的树节点
        // 正常运行时该顶点必定存在,
        // 不存在时由std::unordered_map<>::at()抛出错误
        TreeNode *current_tree_node = tree_nodes.at(current_vex_uid);

        // 获取当前顶点
        Vertex &current_vex = G.get_vertex_from_uid(current_vex_uid);

        // 开始遍历当前顶点的边
        Edge *edge = current_vex.first_edge;

        while (edge)
        {
            // 获取终点 uid
            uid_type other_vex_uid = edge->to();

            // 获取下一条边
            Edge *next_edge = edge->next_edge();

            // 若终点不在树中, 说明是未经过的顶点
            if (this->tree_nodes.find(other_vex_uid) == this->tree_nodes.end())
            {
                // 将终点加入待访问顶点
                to_visit.push(other_vex_uid);

                // 创建新的树节点
                this->tree_nodes[other_vex_uid] = new TreeNode(other_vex_uid);

                // 将终点设为当前顶点的子节点
                current_tree_node->children().push_back(this->tree_nodes.at(other_vex_uid));
            }

            // 处理下一条边
            edge = next_edge;
        }
        // 处理完一个顶点后接着处理队列中的下一个顶点
    }

    // 返回访问序列
    return this->access_sequence;
}