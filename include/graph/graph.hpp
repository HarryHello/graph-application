// graph.hpp

#pragma once

#include <limits>
#include <cstdint>
#include <graph-basic-type.hpp>

// 图的命名空间
namespace graph
{
    int32_t min(int32_t a, int32_t b)
    {
        if (a == kInf)
        {
            return b;
        }

        if (b == kInf)
        {
            return a;
        }
        return a < b ? a : b;
    }

    struct Vertex;
    struct Edge;
} // namespace graph

struct graph::Vertex
{
    uid_type uid;

    graph::Edge *first_edge = nullptr;

    Vertex(uid_type uid_) : uid(uid_) {}

    virtual ~Vertex() = default;

    virtual uid_type &get_uid() { return this->uid; }
    virtual const uid_type &get_uid() const { return this->uid; }
};

struct graph::Edge
{
public:
    uid_type ivex;
    uid_type jvex;
    weight_type weight;
    Edge *ilink = nullptr;
    Edge *jlink = nullptr;

public:
    Edge() = default;
    Edge(uid_type i, uid_type j, weight_type w = 1) : ivex(i), jvex(j), weight(w) {}
};