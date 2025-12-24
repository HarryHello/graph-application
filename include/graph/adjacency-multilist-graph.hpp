// adjacency-multilist-graph.hpp

#pragma once

#include <vector>
#include <memory>
#include <cstdint>
#include <unordered_map>
#include <functional>
#include <unordered_set>
#include "graph.hpp"

namespace graph
{
    namespace adj_multi_node
    {
        struct Edge;

        // 邻接多重表的顶点结构体
        struct Vertex
        {
            uid_type uid;

            Edge *first_edge = nullptr;

            Vertex() = default;

            Vertex(uid_type uid_) : uid(uid_) {}
        };

        // 邻接多重表的边结构体
        struct Edge
        {
            uid_type ivex, jvex;
            weight_type weight;
            Edge *ilink = nullptr;
            Edge *jlink = nullptr;

            Edge(uid_type i, uid_type j, weight_type w) : ivex(i), jvex(j), weight(w) {}
        };

    } // namespace adj_multi_node

    // 邻接多重表存储的无向图
    template <typename ExternalKey>
    class AdjMultilist
    {
    public:
        using UidMapper = std::function<uid_type(const ExternalKey &)>;

    private:
        // 由键值到 uid 的映射函数
        UidMapper uid_mapper;

        // 统一管理顶点
        std::unordered_map<uid_type, adj_multi_node::Vertex> vertices;

    public:
        // 初始化邻接多重表
        AdjMultilist(UidMapper mapper) : uid_mapper(std::move(mapper)) {}

        // 析构邻接多重表
        ~AdjMultilist();

        // 增加一个顶点，成功则返回 true
        bool addVertex(const ExternalKey &key);

        // 按数组增加顶点
        void addVertices(const std::vector<ExternalKey> &keys);

        // 检查节点是否存在
        bool doHaveVertexFromKey(const ExternalKey &key) const;

        // 检查节点是否存在
        bool doHaveVertexFromUid(const uid_type uid) const;

        // 增加一条边 (其中顶点不存在时新增顶点)
        void addEdge(const ExternalKey &key1, const ExternalKey &key2, weight_type weight = 1);

        // 删除对应顶点 (同时删除其连接的边)
        void removeVertex(const ExternalKey &key);

        // 删除两个顶点之间的所有边
        void removeEdge(const ExternalKey &key1, const ExternalKey &key2);

        // 获取映射函数
        UidMapper &get_uid_mapper() { return std::ref(this->uid_mapper); }

        // 获取顶点
        adj_multi_node::Vertex &get_vertex_from_key(const ExternalKey &key);

        // 获取顶点
        adj_multi_node::Vertex &get_vertex_from_uid(const uid_type uid);
    };

} // namespace graph

template <typename ExternalKey>
graph::AdjMultilist<ExternalKey>::~AdjMultilist()
{
    // 创建一个集合来存储所有需要删除的边
    std::unordered_set<adj_multi_node::Edge *> edges_to_delete;

    // 遍历所有顶点，收集所有边
    for (auto &[uid, vertex] : this->vertices)
    {
        // 从当前顶点的第一条边开始
        auto edge = vertex.first_edge;
        while (edge)
        {
            // 保存下一个边的指针，因为当前边可能会被标记为已处理
            adj_multi_node::Edge *next_edge = nullptr;

            // 只遍历当前顶点的边
            next_edge = edge->ivex == uid ? edge->ilink : edge->jlink;

            // 将边添加到删除集合中
            edges_to_delete.insert(edge);

            // 移动到下一个边
            edge = next_edge;
        }
    }

    // 删除所有边
    for (adj_multi_node::Edge *edge : edges_to_delete)
    {
        delete edge;
    }
}

template <typename ExternalKey>
bool graph::AdjMultilist<ExternalKey>::addVertex(const ExternalKey &key)
{
    uid_type uid = this->uid_mapper(key);
    // 如果顶点不存在，则添加
    if (this->vertices.find(uid) == this->vertices.end())
    {
        this->vertices[uid] = adj_multi_node::Vertex(uid);
        return true;
    }
    return false;
}

template <typename ExternalKey>
void graph::AdjMultilist<ExternalKey>::addVertices(const std::vector<ExternalKey> &keys)
{
    for (const auto &key : keys)
    {
        this->addVertex(key);
    }
}

template <typename ExternalKey>
bool graph::AdjMultilist<ExternalKey>::doHaveVertexFromKey(const ExternalKey &key) const
{
    return this->doHaveVertexFromUid(uid_mapper(key));
}

template <typename ExternalKey>
bool graph::AdjMultilist<ExternalKey>::doHaveVertexFromUid(const uid_type uid) const
{
    return this->vertices.find(uid) != this->vertices.end();
}

template <typename ExternalKey>
void graph::AdjMultilist<ExternalKey>::addEdge(const ExternalKey &key1, const ExternalKey &key2, weight_type weight)
{
    // 获取唯一 uid
    uid_type uid1 = this->uid_mapper(key1);
    uid_type uid2 = this->uid_mapper(key2);

    // 确保两个顶点都存在
    this->addVertex(key1);
    this->addVertex(key2);

    auto &vex1 = this->vertices.at(uid1);
    auto &vex2 = this->vertices.at(uid2);

    // 创建新边
    adj_multi_node::Edge *new_edge = new adj_multi_node::Edge(uid1, uid2, weight);

    // 将边插入到uid1的边链表头部
    new_edge->ilink = vex1.first_edge;
    vex1.first_edge = new_edge;

    // 将边插入到uid2的边链表头部
    new_edge->jlink = vex2.first_edge;
    vex2.first_edge = new_edge;
}

template <typename ExternalKey>
void graph::AdjMultilist<ExternalKey>::removeVertex(const ExternalKey &key)
{
    uid_type uid = this->uid_mapper(key);

    // 检查顶点是否存在
    auto vertex_it = this->vertices.find(uid);
    if (vertex_it == this->vertices.end())
    {
        return;
    }

    // 遍历该顶点的所有边
    auto edge = vertex_it->second.first_edge;
    while (edge)
    {
        // 保存下一个边的指针，根据边属于哪个顶点来决定使用哪个链接
        auto next_edge = (edge->ivex == uid) ? edge->ilink : edge->jlink;

        // 找到另一个顶点
        uid_type other_uid = (edge->ivex == uid) ? edge->jvex : edge->ivex;

        // 从另一个顶点的边链表中移除该边
        auto &other_vertex = this->vertices.at(other_uid);
        adj_multi_node::Edge *prev_edge = nullptr;
        auto current_edge = other_vertex.first_edge;

        while (current_edge)
        {
            if (current_edge == edge)
            {
                if (prev_edge)
                {
                    // 确定使用哪个链接来跳过当前边
                    if (current_edge->ivex == other_uid)
                    {
                        prev_edge->ilink = current_edge->ilink;
                    }
                    else
                    {
                        prev_edge->jlink = current_edge->jlink;
                    }
                }
                else
                {
                    // 如果是第一个边，更新顶点的first_edge
                    other_vertex.first_edge = (current_edge->ivex == other_uid) ? current_edge->ilink : current_edge->jlink;
                }
                break;
            }

            // 移动到下一个边
            prev_edge = current_edge;
            if (current_edge->ivex == other_uid)
            {
                current_edge = current_edge->ilink;
            }
            else
            {
                current_edge = current_edge->jlink;
            }
        }

        // 删除边
        delete edge;
        edge = next_edge;
    }

    // 删除顶点
    this->vertices.erase(vertex_it);
}

template <typename ExternalKey>
void graph::AdjMultilist<ExternalKey>::removeEdge(const ExternalKey &key1, const ExternalKey &key2)
{
    uid_type uid1 = this->uid_mapper(key1);
    uid_type uid2 = this->uid_mapper(key2);

    // 检查两个顶点是否都存在
    if (this->vertices.find(uid1) == this->vertices.end() || this->vertices.find(uid2) == this->vertices.end())
    {
        return;
    }

    // 遍历uid1的边链表查找连接uid2的边
    adj_multi_node::Edge *prev_edge = nullptr;
    auto edge = this->vertices[uid1].first_edge;

    while (edge)
    {
        // 检查是否是要删除的边
        if ((edge->ivex == uid1 && edge->jvex == uid2) ||
            (edge->ivex == uid2 && edge->jvex == uid1))
        {

            // 从uid1的边链表中移除
            if (prev_edge)
            {
                prev_edge->ilink = edge->ilink;
            }
            else
            {
                this->vertices[uid1].first_edge = edge->ilink;
            }

            // 从uid2的边链表中移除
            adj_multi_node::Edge *prev_edge2 = nullptr;
            auto edge2 = this->vertices[uid2].first_edge;

            while (edge2)
            {
                if (edge2 == edge)
                {
                    if (prev_edge2)
                    {
                        if (edge2->ivex == uid2)
                        {
                            prev_edge2->ilink = edge2->ilink;
                        }
                        else
                        {
                            prev_edge2->jlink = edge2->jlink;
                        }
                    }
                    else
                    {
                        this->vertices[uid2].first_edge = (edge2->ivex == uid2) ? edge2->ilink : edge2->jlink;
                    }
                    break;
                }

                prev_edge2 = edge2;
                if (edge2->ivex == uid2)
                {
                    edge2 = edge2->ilink;
                }
                else
                {
                    edge2 = edge2->jlink;
                }
            }

            // 删除边
            delete edge;
            // 不 return, 删除两节点间所有的边
        }

        prev_edge = edge;
        // 根据边属于哪个顶点来决定使用哪个链接移动到下一个边
        edge = (edge->ivex == uid1) ? edge->ilink : edge->jlink;
    }
}

template <typename ExternalKey>
inline graph::adj_multi_node::Vertex &graph::AdjMultilist<ExternalKey>::get_vertex_from_key(const ExternalKey &key)
{
    return this->get_vertex_from_uid(uid_mapper(key));
}

template <typename ExternalKey>
inline graph::adj_multi_node::Vertex &graph::AdjMultilist<ExternalKey>::get_vertex_from_uid(const uid_type uid)
{
    return this->vertices.at(uid);
}
