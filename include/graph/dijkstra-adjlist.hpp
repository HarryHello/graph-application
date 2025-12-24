// dijkstra-adjlist.hpp

#include "adjacency-list-graph.hpp"
#include <algorithm>
#include <queue>
#include <utility>
#include <stdexcept>

namespace graph::adj_list
{
    // 用 Dijkstra 算法计算单源最短路径的类
    template <typename ExternalKey>
    class Dijkstra;

} // namespace adj_list

template <typename ExternalKey>
class graph::adj_list::Dijkstra
{
public:
    using Graph = graph::AdjList<ExternalKey>;
    using Vertex = graph::adj_list_node::Vertex;
    using Edge = graph::adj_list_node::Edge;
    using UidMapper = std::function<uid_type(const ExternalKey &)>;
    using DistanceContainer = std::vector<weight_type>;

    // uid_type = uint32_t
    // We need -1 to represent no parent, so use int64_t
    using parent_type = int64_t;
    using ParentContainer = std::vector<parent_type>;

    template <typename Key, typename Value>
    using map = std::unordered_map<Key, Value>;

    using index_type = uid_type;

private:
    // 引用原始图
    Graph &G;

    // 引用原始映射表
    UidMapper &uid_mapper;

    // 将原始图使用的不连续 id 映射为计算用的连续 index
    map<uid_type, index_type> id_to_index;

    // 将计算用的连续 index 映射为原始图使用的不连续 id
    map<index_type, uid_type> index_to_id;

    // 记录距离
    DistanceContainer distances;

    // 记录父节点
    ParentContainer parents;

    // 记录上一次搜索的起点 (uid)
    parent_type starting = -1;

private:
    // 重置内置索引和 uid 的映射
    void setIndexMapper();

public:
    // 绑定原始图
    Dijkstra(Graph &g) : G(g), uid_mapper(g.get_uid_mapper()) {}

    // 重置起点
    void reset();

    // 重载所有
    void resetAll();

    // 开始计算距离
    void startFromKey(const ExternalKey &key) { this->startFromUid(uid_mapper(key)); }

    // 开始计算距离
    void startFromUid(const uid_type uid);

    // 两顶点间距离
    weight_type distanceFromKey(const ExternalKey &key_from, const ExternalKey &key_to);

    // 两顶点间距离
    weight_type distanceFromUid(const uid_type uid_from, const uid_type &uid_to);

    // 两顶点间路径
    std::vector<uid_type> pathFromKey(const ExternalKey &key_from, const ExternalKey &key_to);

    // 两顶点间路径
    std::vector<uid_type> pathFromUid(const uid_type uid_from, const uid_type &uid_to);

    // 基于 uid 返回从某起点开始的所有距离
    std::vector<std::pair<uid_type, weight_type>> at(const uid_type uid_from);
};

template <typename ExternalKey>
inline void graph::adj_list::Dijkstra<ExternalKey>::setIndexMapper()
{
    this->resetAll();
    using VerticesContainer = typename Graph::VerticesContainer;
    VerticesContainer &vertices = this->G.get_vertices();

    size_t vertices_num = 0;

    for (auto &[uid, vex] : vertices)
    {
        index_to_id[vertices_num] = uid;
        id_to_index[uid] = vertices_num;
        ++vertices_num;
    }

    distances = DistanceContainer(vertices_num, graph::kInf);
    parents = ParentContainer(vertices_num, -1);
}

template <typename ExternalKey>
inline void graph::adj_list::Dijkstra<ExternalKey>::reset()
{
    this->starting = -1;
    this->distances.clear();
    this->parents.clear();
}

template <typename ExternalKey>
inline void graph::adj_list::Dijkstra<ExternalKey>::resetAll()
{
    this->id_to_index.clear();
    this->index_to_id.clear();
    this->reset();
}

template <typename ExternalKey>
inline graph::weight_type graph::adj_list::Dijkstra<ExternalKey>::distanceFromKey(const ExternalKey &key_from, const ExternalKey &key_to)
{
    uid_type uid_from = uid_mapper(key_from);
    uid_type uid_to = uid_mapper(key_to);
    return this->distanceFromUid(uid_from, uid_to);
}

template <typename ExternalKey>
inline graph::weight_type graph::adj_list::Dijkstra<ExternalKey>::distanceFromUid(const uid_type uid_from, const uid_type &uid_to)
{
    if (uid_from != this->starting)
    {
        startFromUid(uid_from);
    }

    index_type index_to = id_to_index.at(uid_to);

    return distances.at(index_to);
}

template <typename ExternalKey>
inline std::vector<graph::uid_type> graph::adj_list::Dijkstra<ExternalKey>::pathFromKey(const ExternalKey &key_from, const ExternalKey &key_to)
{
    uid_type uid_from = uid_mapper(key_from);
    uid_type uid_to = uid_mapper(key_to);
    return this->pathFromUid(uid_from, uid_to);
}

template <typename ExternalKey>
inline std::vector<graph::uid_type> graph::adj_list::Dijkstra<ExternalKey>::pathFromUid(const uid_type uid_from, const uid_type &uid_to)
{
    if (uid_from != this->starting)
    {
        startFromUid(uid_from);
    }

    index_type index_to = id_to_index.at(uid_to);

    std::vector<graph::uid_type> path;
    for (index_type index = index_to; index != -1; index = parents[index])
    {
        path.push_back(index_to_id.at(index));
    }
    std::reverse(path.begin(), path.end());

    return path;
}

template <typename ExternalKey>
inline std::vector<std::pair<graph::uid_type, graph::weight_type>> graph::adj_list::Dijkstra<ExternalKey>::at(const uid_type uid_from)
{
    if (uid_from != this->starting)
    {
        startFromUid(uid_from);
    }

    std::vector<std::pair<graph::uid_type, graph::weight_type>> res;

    for (size_t index_to = 0; index_to < distances.size(); ++index_to)
    {
        // 将终点 index 转换为 uid
        uid_type uid_to = index_to_id.at(index_to);

        res.emplace_back(uid_to, distances.at(index_to));
    }

    return res;
}

template <typename ExternalKey>
inline void graph::adj_list::Dijkstra<ExternalKey>::startFromUid(const uid_type uid)
{
    this->setIndexMapper();

    // 检查起点是否存在
    if (!this->G.doHaveVertexFromUid(uid))
    {
        throw std::invalid_argument("Starting vertex does not exist!");
    }

    // 获取起点的索引
    index_type start_index = this->id_to_index.at(uid);

    // 设置起始顶点距离为0 (setIndexMapper已将所有距离初始化为无穷大)
    this->distances[start_index] = 0;

    // 优先队列: 存储 <距离, 顶点索引>, 按距离升序排列
    using PQElement = std::pair<weight_type, index_type>;
    std::priority_queue<PQElement, std::vector<PQElement>, std::greater<PQElement>> to_visit;

    // 将起点加入优先队列
    to_visit.emplace(0, start_index);

    // 已访问标记数组
    std::vector<bool> visited(this->distances.size(), false);

    while (!to_visit.empty())
    {
        // 取出当前距离最小的顶点
        auto [current_dist, current_index] = to_visit.top();
        to_visit.pop();

        // 如果已经访问过, 跳过
        if (visited[current_index])
        {
            continue;
        }

        // 标记为已访问
        visited[current_index] = true;

        // 如果当前距离大于已知距离, 跳过
        if (current_dist > this->distances[current_index])
        {
            continue;
        }

        // 获取当前顶点的UID
        uid_type current_uid = this->index_to_id.at(current_index);

        // 获取当前顶点
        const Vertex &current_vertex = this->G.get_vertex_from_uid(current_uid);

        // 遍历当前顶点的所有邻接边
        const Edge *edge = current_vertex.first_edge;
        while (edge != nullptr)
        {
            // 获取邻接顶点的UID
            uid_type neighbor_uid = edge->to();

            // 获取邻接顶点的索引
            index_type neighbor_index = id_to_index.at(neighbor_uid);

            // 如果邻接顶点未访问过
            if (!visited[neighbor_index])
            {
                // 计算新的距离
                weight_type new_dist = current_dist + edge->weight;

                // 如果新距离更小, 更新距离和父节点
                if (new_dist < this->distances[neighbor_index])
                {
                    this->distances[neighbor_index] = new_dist;
                    parents[neighbor_index] = current_index;
                    to_visit.emplace(new_dist, neighbor_index);
                }
            }

            // 处理下一条边
            edge = edge->ilink;
        }
    }

    // 记录本次搜索的起点
    this->starting = uid;
}