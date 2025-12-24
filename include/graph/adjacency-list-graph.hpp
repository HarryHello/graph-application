// adjacency-list-graph.hpp

#pragma once

#include <vector>
#include <memory>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include "graph.hpp"

namespace graph
{
    namespace adj_list_node
    {
        // 邻接表顶点
        struct Vertex;

        // 邻接表边
        struct Edge;
    } // namespace adj_list_node

    // 邻接表存储的图
    template <typename ExternalKey>
    class AdjList;

} // namespace graph

struct graph::adj_list_node::Vertex : public graph::Vertex
{
    graph::adj_list_node::Edge *first_edge = nullptr;

    Vertex() = default;
    Vertex(uid_type uid_) : graph::Vertex(uid_) {}

    // uid_type &get_uid() { return this->uid; }
    // const uid_type &get_uid() const { return this->uid; }
};

struct graph::adj_list_node::Edge : protected graph::Edge
{
    Edge *ilink = nullptr;

public:
    using graph::Edge::weight;
    Edge() = default;
    Edge(uid_type i, uid_type j, weight_type w = 1) : graph::Edge(i, j, w) {}

    uid_type &from() { return this->ivex; }
    uid_type &to() { return this->jvex; }
    Edge *&next_edge() { return this->ilink; }

    const uid_type &from() const { return this->ivex; }
    const uid_type &to() const { return this->jvex; }
    const Edge *next_edge() const { return this->ilink; }
};

template <typename ExternalKey>
class graph::AdjList
{
public:
    using UidMapper = std::function<uid_type(const ExternalKey &)>;
    using Vertex = graph::adj_list_node::Vertex;
    using Edge = graph::adj_list_node::Edge;
    using VerticesContainer = std::unordered_map<uid_type, adj_list_node::Vertex>;

private:
    // 由键值到 uid 的映射函数
    UidMapper uid_mapper;

    // 统一管理顶点
    VerticesContainer vertices;

public:
    // 初始化邻接表
    AdjList(UidMapper mapper) : uid_mapper(std::move(mapper)) {}

    // 析构邻接表
    ~AdjList();

    // 增加一个顶点，成功则返回 true
    bool addVertex(const ExternalKey &key);

    // 按数组增加顶点
    void addVertices(const std::vector<ExternalKey> &keys);

    // 按键检查顶点是否存在
    bool doHaveVertexFromKey(const ExternalKey &key) const
    {
        return this->doHaveVertexFromUid(uid_mapper(key));
    }

    // 按 uid 检查顶点是否存在
    bool doHaveVertexFromUid(const uid_type uid) const;

    // 增加一条边，顶点不存在时新增顶点
    void addEdge(const ExternalKey &key1, const ExternalKey &key2, const weight_type weight = 1);

    // 按 uid 增加一条边，顶点不存在时抛出错误
    void addEdgeFromUid(const uid_type uid1, const uid_type uid2, const weight_type weight = 1);

    // 按键删除一个顶点并删除其连接的边
    void removeVertex(const ExternalKey &key);

    // 按 uid 删除一个顶点并删除其连接的边
    void removeVertexFromUid(const uid_type uid);

    // 按键删除两顶点之间所有的单向边
    void removeEdge(const ExternalKey &key1, const ExternalKey &key2);

    // 按 uid 删除两顶点之间所有的单向边
    void removeEdgeFromUid(const uid_type uid1, const uid_type uid2);

    // 获取映射函数
    UidMapper &get_uid_mapper() { return this->uid_mapper; }

    // 获取映射函数
    const UidMapper &get_uid_mapper() const { return this->uid_mapper; }

    // 获取顶点
    adj_list_node::Vertex &get_vertex_from_key(const ExternalKey &key)
    {
        return this->get_vertex_from_uid(uid_mapper(key));
    }

    // 获取顶点
    const adj_list_node::Vertex &get_vertex_from_key(const ExternalKey &key) const
    {
        return this->get_vertex_from_uid(uid_mapper(key));
    }

    // 获取顶点
    adj_list_node::Vertex &get_vertex_from_uid(const uid_type uid)
    {
        return this->vertices.at(uid);
    }

    // 获取顶点
    const adj_list_node::Vertex &get_vertex_from_uid(const uid_type uid) const
    {
        return this->vertices.at(uid);
    }

    VerticesContainer &get_vertices() { return this->vertices; }

    const VerticesContainer &get_vertices() const { return this->vertices; }
};

template <typename ExternalKey>
inline bool graph::AdjList<ExternalKey>::addVertex(const ExternalKey &key)
{
    const uid_type uid = uid_mapper(key);

    // emplace 返回值是一个 std::pair<iterator, bool>，第二个参数就是是否成功加入
    return this->vertices.emplace(uid, uid).second;
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::addVertices(const std::vector<ExternalKey> &keys)
{
    for (const ExternalKey &key : keys)
    {
        this->addVertex(key);
    }
}

template <typename ExternalKey>
inline bool graph::AdjList<ExternalKey>::doHaveVertexFromUid(const uid_type uid) const
{
    return this->vertices.find(uid) != this->vertices.end();
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::addEdge(const ExternalKey &key1, const ExternalKey &key2, const weight_type weight)
{
    // 确定顶点是否存在
    if (!this->doHaveVertexFromKey(key1))
    {
        // 顶点既不存在，新增顶点也失败
        // 只能抛出错误
        if (!this->addVertex(key1))
            throw std::runtime_error("The first vertex doesn't exist and cannot be Added!");
    }

    // 对第二个顶点同理
    if (!this->doHaveVertexFromKey(key2))
    {
        if (!this->addVertex(key2))
            throw std::runtime_error("The Second vertex doesn't exist and cannot be Added!");
    }

    // 将键映射到 uid
    uid_type uid1 = uid_mapper(key1), uid2 = uid_mapper(key2);

    // 调用从 uid 创建边的函数
    this->addEdgeFromUid(uid1, uid2, weight);
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::addEdgeFromUid(const uid_type uid1, const uid_type uid2, const weight_type weight)
{
    // 本函数只处理已有节点
    // 若节点不存在则抛出错误
    if (!this->doHaveVertexFromUid(uid1))
    {
        throw std::runtime_error("The first vertex does not exist! ");
    }

    if (!this->doHaveVertexFromUid(uid2))
    {
        throw std::runtime_error("The second vertex does not exist! ");
    }

    // 获取第一个顶点
    Vertex &vex1 = this->get_vertex_from_uid(uid1);

    // 创建边
    Edge *new_edge = new Edge(uid1, uid2, weight);

    // 若起点尚未连接任何边，
    // 将该边设为第一条边
    if (vex1.first_edge == nullptr)
    {
        vex1.first_edge = new_edge;
        return;
    }

    // 将新边插入到邻接链表头
    new_edge->next_edge() = vex1.first_edge;
    vex1.first_edge = new_edge;
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::removeVertex(const ExternalKey &key)
{
    this->removeVertexFromUid(uid_mapper(key));
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::removeVertexFromUid(const uid_type uid)
{
    // 若顶点不存在则直接返回
    if (!this->doHaveVertexFromUid(uid))
    {
        return;
    }

    // 遍历所有顶点并删除指向该顶点的边
    for (auto &[uid2, vex2] : vertices)
    {
        // 跳过待删除顶点
        if (uid2 == uid)
        {
            continue;
        }

        // 删除 uid2 顶点指向 uid 顶点的边
        this->removeEdgeFromUid(uid2, uid);
    }

    // 处理待删除顶点本身
    Vertex &vex1 = this->get_vertex_from_uid(uid);

    // 删除以待删除顶点为起点的边
    Edge *current_edge = vex1.first_edge;

    // 开始清除链表
    while (current_edge != nullptr)
    {
        // 获取下一条边
        Edge *next_edge = current_edge->next_edge();

        // 删除当前边
        delete current_edge;

        // 前进一步
        current_edge = next_edge;
    }

    // 从图中彻底删除顶点
    this->vertices.erase(uid);
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::removeEdge(const ExternalKey &key1, const ExternalKey &key2)
{
    // 获取uid
    uid_type uid1 = uid_mapper(key1), uid2 = uid_mapper(key2);

    this->removeEdgeFromUid(uid1, uid2);
}

template <typename ExternalKey>
inline void graph::AdjList<ExternalKey>::removeEdgeFromUid(const uid_type uid1, const uid_type uid2)
{
    // 顶点不存在则直接返回
    if (!doHaveVertexFromUid(uid1) || !doHaveVertexFromUid(uid2))
    {
        return;
    }

    // 获取起点顶点
    Vertex &vex1 = this->vertices.at(uid1);

    // 特判起点顶点的第一条边是否指向终点顶点
    while (vex1.first_edge != nullptr && vex1.first_edge->to() == uid2)
    {
        Edge *toDeleteEdge = vex1.first_edge;
        vex1.first_edge = vex1.first_edge->next_edge();
        delete toDeleteEdge;
    }

    // 以第一条边为前置节点
    // 经过上面的循环特判,
    // 第一条边不可能指向待删除节点
    Edge *prev = vex1.first_edge;

    // 如果链表为空或只有一条边，直接返回
    if (prev == nullptr)
    {
        return;
    }

    // 遍历链表
    while (prev->next_edge() != nullptr)
    {
        // 找到指向待删除节点的边
        if (prev->next_edge()->to() == uid2)
        {
            Edge *toDelete = prev->next_edge();

            // 将待删除的边从链表中移出
            prev->next_edge() = prev->next_edge()->next_edge();

            // 删除边
            delete toDelete;
        }
        else
        {
            // 只有当没有删除边时，才移动prev指针
            prev = prev->next_edge();
        }
    }
}

template <typename ExternalKey>
inline graph::AdjList<ExternalKey>::~AdjList()
{
    // 遍历顶点并删除每个顶点的邻接链表
    for (auto &[uid, vex] : this->vertices)
    {
        Edge *current_edge = vex.first_edge;

        while (current_edge)
        {
            Edge *next_edge = current_edge->next_edge();
            delete current_edge;
            current_edge = next_edge;
        }
    }
}