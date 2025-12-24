// adjacency-matrix-graph.hpp

#pragma once

#include <vector>
#include <cstdint>
#include "graph.hpp"

namespace graph
{
    class AdjacencyMatrix;
} // namespace graph

// 用邻接矩阵存储的图
class graph::AdjacencyMatrix
{
    // 邻接矩阵
    std::vector<std::vector<weight_type>> matrix_;

public:
    // 根据节点个数初始化邻接矩阵
    AdjacencyMatrix(const size_t node_num)
        : matrix_(node_num, std::vector<weight_type>(node_num, kInf)) {}

    // 调整节点个数
    void resize(const size_t new_node_num);

    // 设置边长
    void setEdge(const uid_type from, const uid_type to, const weight_type weight = 1)
    {
        this->matrix_.at(from).at(to) = weight;
    }

    // 添加单向边, 若边已存在则返回 false
    bool addEdge(const uid_type from, const uid_type to, const weight_type weight = 1);

    // 移除边
    void removeEdge(const uid_type from, const uid_type to)
    {
        this->matrix_.at(from).at(to) = kInf;
    }

    // 返回两节点之间的距离
    weight_type distance(const uid_type from, const uid_type to) const
    {
        return this->matrix_.at(from).at(to);
    }

    // 返回两节点之间的距离
    weight_type &distance(const uid_type from, const uid_type to)
    {
        return this->matrix_.at(from).at(to);
    }

    // 返回节点数量
    size_t get_node_num() const { return this->matrix_.size(); }

    // 返回邻接表
    std::vector<std::vector<weight_type>> &get_adjacency_matrix()
    {
        return this->matrix_;
    }

    // 返回邻接表
    const std::vector<std::vector<weight_type>> &get_adjacency_matrix() const
    {
        return this->matrix_;
    }

    // 返回某顶点所有的边长
    std::vector<weight_type> &at(const uid_type from) { return matrix_.at(from); }

    // 返回某顶点所有的边长
    const std::vector<weight_type> &at(const uid_type from) const { return matrix_.at(from); }

    // 返回某顶点所有的边长, 不包含溢出检测
    std::vector<weight_type> &operator[](const uid_type from) { return matrix_[from]; }

    // 返回某顶点所有的边长, 不包含溢出检测
    const std::vector<weight_type> &operator[](const uid_type from) const { return matrix_[from]; }
};

inline void graph::AdjacencyMatrix::resize(const size_t new_node_num)
{
    matrix_.resize(new_node_num);

    for (auto &row : matrix_)
        row.resize(new_node_num, kInf);
}

inline bool graph::AdjacencyMatrix::addEdge(const uid_type from, const uid_type to, const weight_type weight)
{
    if (matrix_.at(from).at(to) == kInf)
        matrix_[from][to] = weight;

    return matrix_[from][to] == weight;
}