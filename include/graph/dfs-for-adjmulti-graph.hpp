// dfs-for-adjmulti-graph.hpp

#include "adjacency-multilist-graph.hpp"
#include "my-stack.hpp"
#include <vector>
#include <deque>
#include <limits>
#include <unordered_set>

namespace graph
{
    namespace traversal_for_adjmulti
    {
        template <typename ExternalKey>
        class DFS
        {
        public:
            using Graph = graph::AdjMultilist<ExternalKey>;
            using UidMapper = std::function<uid_type(const ExternalKey &)>;

            template <typename element_type>
            using traversal_container = my_stl::Stack<element_type>;

            struct TreeNode
            {
                uid_type uid = std::numeric_limits<uid_type>::max();
                uid_type parent_id = std::numeric_limits<uid_type>::max();
                std::vector<TreeNode *> children;

                TreeNode() = default;
                TreeNode(uid_type uid_) : uid(uid_) {}
                TreeNode(uid_type uid_, uid_type parent_id_) : uid(uid_), parent_id(parent_id_) {}
            };

        private:
            // 引用要遍历的图
            Graph &G;

            // 引用图的键值映射函数
            UidMapper &uid_mapper;

            // 生成树头节点
            TreeNode *head;

            // 深度优先遍历的访问序列
            std::vector<uid_type> access_sequence;

        public:
            DFS(Graph &g) : G(g), uid_mapper(std::ref(g.get_uid_mapper())), head(nullptr) {}

            // 析构函数，释放生成树内存
            ~DFS()
            {
                removeTree();
            }

            // 从特定 id 的节点开始深度优先遍历，返回节点访问序列
            std::vector<uid_type> &startFromUid(uid_type uid);

            // 从键为 key 的节点开始深度优先遍历，返回节点访问序列
            std::vector<uid_type> &startFromKey(const ExternalKey &key)
            {
                return this->startFromUid(uid_mapper(key));
            }

            // 直接获取已有的访问序列
            std::vector<uid_type> &get_access_sequence() { return this->access_sequence; }

            // 获取生成树的边集
            std::vector<std::pair<uid_type, uid_type>> get_access_sequence_pair();

        private:
            void removeTree();
        };

        template <typename ExternalKey>
        inline std::vector<uid_type> &DFS<ExternalKey>::startFromUid(uid_type uid)
        {
            // 清空已有访问序列
            this->access_sequence.clear();

            // 清空已有的生成树
            this->removeTree();

            // 图中不包含该节点，直接返回
            if (!this->G.doHaveVertexFromUid(uid))
            {
                return access_sequence;
            }

            // 创建新的生成树
            this->head = new TreeNode(uid);

            // 用栈来进行深度优先遍历
            traversal_container<uid_type> stack_for_dfs;

            // 快速查找树节点
            std::unordered_map<uid_type, TreeNode *> tree_hash;

            // 加入初始节点
            stack_for_dfs.push(uid);
            tree_hash[uid] = head;

            // 开始遍历
            while (!stack_for_dfs.empty())
            {
                // 获取栈顶节点的 uid
                uid_type current_vex_uid = stack_for_dfs.top();
                stack_for_dfs.pop();

                // 将当前节点加入访问序列末端
                access_sequence.push_back(current_vex_uid);

                // 获取当前节点对应的树节点（应当存在，不存在会抛出错误）
                TreeNode *current_tree_node = tree_hash.at(current_vex_uid);

                // 获取当前节点
                auto &current_vex = G.get_vertex_from_uid(current_vex_uid);

                // 开始遍历当前节点的边
                auto *edge = current_vex.first_edge;

                while (edge)
                {
                    // 获取边另一端的节点的 uid
                    uid_type other_vex_uid = edge->ivex == current_vex_uid ? edge->jvex : edge->ivex;

                    // 提前获取下一条边
                    graph::adj_multi_node::Edge *next_edge = edge->ivex == current_vex_uid ? edge->ilink : edge->jlink;

                    // 该边另一端的节点不在树中，说明是新节点
                    if (tree_hash.find(other_vex_uid) == tree_hash.end())
                    {
                        // 将新节点入栈
                        stack_for_dfs.push(other_vex_uid);

                        // 由新节点创建新的树节点
                        TreeNode *new_node = tree_hash[other_vex_uid] = new TreeNode(other_vex_uid, current_vex_uid);

                        // 新节点是当前节点的子节点
                        current_tree_node->children.push_back(new_node);
                    }

                    // 处理下一条边
                    edge = next_edge;
                }
                // 处理完一个节点
                // 进入下一重循环
            }

            // 返回访问序列
            return this->access_sequence;
        }

        template <typename ExternalKey>
        inline std::vector<std::pair<uid_type, uid_type>> DFS<ExternalKey>::get_access_sequence_pair()
        {
            // 若还未经过遍历则返回空数组
            if (this->head == nullptr)
            {
                return {};
            }

            // 记录结果的数组
            std::vector<std::pair<uid_type, uid_type>> res;

            // 用于深度优先遍历树的栈
            traversal_container<TreeNode *> stack_for_dfs;
            stack_for_dfs.push(this->head);

            // 开始深度优先遍历树
            while (!stack_for_dfs.empty())
            {
                // 获取栈顶节点
                TreeNode *current_node = stack_for_dfs.top();
                stack_for_dfs.pop();

                // 若不是头节点则加入边集
                if (current_node->uid != this->head->uid)
                {
                    res.emplace_back(current_node->parent_id, current_node->uid);
                }

                // 将子节点都入栈
                for (TreeNode *child : current_node->children)
                {
                    stack_for_dfs.push(child);
                }
            }

            return res;
        }

        template <typename ExternalKey>
        inline void DFS<ExternalKey>::removeTree()
        {
            if (this->head == nullptr)
            {
                return;
            }

            std::deque<TreeNode *> Q;
            size_t count = 0;

            Q.push_back(this->head);
            while (count < Q.size())
            {
                auto current_node = Q.at(count);
                ++count;

                for (auto &node : current_node->children)
                {
                    Q.push_back(node);
                }
            }

            for (auto &node : Q)
            {
                delete node;
            }

            this->head = nullptr;
        }
    }
}