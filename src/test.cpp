// test.cpp

#include "test.hpp"

#include "logger.hpp"
#include "adjacency-multilist-graph.hpp"
#include "dfs-for-adjmulti-graph.hpp"
#include "bfs-for-adjmulti-graph.hpp"
#include "dijkstra-adjlist.hpp"
#include "read.h"
#include "bimap.hpp"
#include "traversal-for-adjlist-graph.hpp"

using namespace graph;
using logger::print;

template <typename KeyType>
struct Mapper
{
    uid_type node_num = 0;
    my_stl::Bimap<KeyType, uid_type> bp;

    uid_type operator()(const KeyType &key) const { return this->bp.left().at(key); }
    const KeyType &operator[](const uid_type uid) const { return this->bp.right().at(uid); }

    void insert(const KeyType &key)
    {
        bp.insert(key, node_num);
        ++node_num;
    }

    void ensure(const KeyType &key)
    {
        if (this->bp.count_by_key(key))
            return;
        this->insert(key);
    }

    bool erase_by_key(const KeyType &key)
    {
        return bp.erase_by_key(key);
    }

    bool erase_by_uid(const uid_type uid)
    {
        return bp.erase_by_val(uid);
    }
};

void testMainFunc()
{
    const char newline = '\n';
    print("This program is designed for classroom demonstration.", newline);
    print("Enter 1.adjmulti to use the adjacency multilist,", newline);
    print("   or 2.adjlist  to use the adjacency list.", newline);

    std::string graph_choice_str = read<std::string>();
    auto convertChoice = [&]() -> int32_t
    {
        std::string &s = graph_choice_str;
        if (s == "adjmulti" || s == "1" || s == "1.adjmulti")
            return 1;
        if (s == "adjlist" || s == "2" || s == "2.adjlist")
            return 2;
        return 0;
    };

    auto graph_choice = convertChoice();
    while (graph_choice == 0)
    {
        print(newline, "Please enter valid arguments. 1 or 2.", newline);
        graph_choice_str = read<std::string>();
        graph_choice = convertChoice();
    }

    switch (graph_choice)
    {
    case 1:
        testAdjMulti();
        break;

    case 2:
        testAdjList();
        break;
    }
}

void testAdjMulti()
{
    Mapper<std::string> namehash;
    using Graph = graph::AdjMultilist<std::string>;
    Graph G(std::ref(namehash));
    auto choicesHelp = []()
    {
        print("Allow below operation:\n");
        print("  1.help: Output options you can do.\n");
        print("  2.advex [name]: Add a vertex.\n");
        print("  3.adedg [name1] [name2] [weight]: Add an edge between two vertex.\n");
        print("  4.rmvex [name]: Remove a vertex.\n");
        print("  5.rmedg [name1] [name2]: Remove edges between two vertex.\n");
        print("  6.dfs [name]: Print the DFS visitation sequence and the edge set of the spanning tree.\n");
        print("  7.bfs [name]: Print the BFS visitation sequence and the edge set of the spanning tree.\n");
        print("  8.quit: End testing adjacency multlist graph.\n");
    };

    graph::traversal_for_adjmulti::DFS<std::string> dfs(G);
    graph::traversal_for_adjmulti::BFS<std::string> bfs(G);

    choicesHelp();

    while (true)
    {
        std::string input = readline();
        std::istringstream iss(input);
        std::string choice_str;
        if (!(iss >> choice_str))
        {
            continue;
        }
        auto convertChoice = [&]() -> int32_t
        {
            std::string &s = choice_str;
            if (s == "help" || s == "1" || s == "1.help")
                return 1;
            if (s == "advex" || s == "2" || s == "2.advex")
                return 2;
            if (s == "adedg" || s == "3" || s == "3.adedg")
                return 3;
            if (s == "rmvex" || s == "4" || s == "4.rmvex")
                return 4;
            if (s == "rmedg" || s == "5" || s == "5.rmedg")
                return 5;
            if (s == "dfs" || s == "6" || s == "6.dfs")
                return 6;
            if (s == "bfs" || s == "7" || s == "7.bfs")
                return 7;
            if (s == "quit" || s == "8" || s == "8.quit")
                return 8;
            return 0;
        };
        int32_t choice = convertChoice();
        switch (choice)
        {
        case 1:
        {
            choicesHelp();
            std::string extra;
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            break;
        }
        case 2:
        {
            std::string vexname;
            std::string extra;
            if (!(iss >> vexname))
            {
                print("Usage: 2.advex [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            namehash.insert(vexname);
            G.addVertex(vexname);
            print("Vertex added. uid is ", namehash(vexname), '\n');
            break;
        }
        case 3:
        {
            std::string vex1, vex2;
            weight_type weight;
            std::string extra;
            if (!(iss >> vex1 >> vex2 >> weight))
            {
                print("Usage: 3.adedg [name1] [name2] [weight]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            namehash.ensure(vex1);
            namehash.ensure(vex2);
            G.addEdge(vex1, vex2, weight);
            print("Edge added: from ", vex1, " to ", vex2, " with weight ", weight, '\n');
            break;
        }
        case 4:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 4.rmvex [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex.\n");
                break;
            }
            // 获取要删除的顶点的UID
            uid_type uid_to_remove = namehash(vex);
            // 删除图中的顶点
            G.removeVertex(vex);
            // 从Mapper中删除键值对
            namehash.erase_by_key(vex);
            // 重置DFS和BFS
            // dfs.removeTree();
            // bfs.removeTree();
            print("Vertex removed.\n");
            break;
        }
        case 5:
        {
            std::string vex1, vex2;
            std::string extra;
            if (!(iss >> vex1 >> vex2))
            {
                print("Usage: 5.rmedg [name1] [name2]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex1))
            {
                print("No such vertex: ", vex1, '\n');
                break;
            }
            if (!namehash.bp.count_by_key(vex2))
            {
                print("No such vertex: ", vex2, '\n');
                break;
            }
            G.removeEdge(vex1, vex2);
            print("Edge removed.\n");
            break;
        }
        case 6:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 6.dfs [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex: ", vex, '\n');
                break;
            }
            auto &access_sequence = dfs.startFromKey(vex);
            print("The visitation sequence is: \n  ");
            for (auto &uid : access_sequence)
            {
                print(namehash[uid], " ");
            }
            print('\n');
            print("The edge set of the spanning tree is: \n  ");
            for (auto &[uid1, uid2] : dfs.get_access_sequence_pair())
            {
                print("<", namehash[uid1], ", ", namehash[uid2], "> ");
            }
            print('\n');
            break;
        }
        case 7:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 7.bfs [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex: ", vex, '\n');
                break;
            }
            auto &access_sequence = bfs.startFromKey(vex);
            print("The visitation sequence is: \n  ");
            for (auto &uid : access_sequence)
            {
                print(namehash[uid], " ");
            }
            print('\n');
            print("The edge set of the spanning tree is: \n  ");
            for (auto &[uid1, uid2] : bfs.get_access_sequence_pair())
            {
                print("<", namehash[uid1], ", ", namehash[uid2], "> ");
            }
            print('\n');
            break;
        }
        case 8:
            print("Test adjacency multlist graph finished.\n");
            return;
        default:
            print("Invalid operation.\n");
            break;
        }
    }
}

void testAdjList()
{
    Mapper<std::string> namehash;
    using Graph = graph::AdjList<std::string>;
    Graph G(std::ref(namehash));
    auto choicesHelp = []()
    {
        print("Allow below operation:\n");
        print("  1.help: Output options you can do.\n");
        print("  2.advex [name]: Add a vertex.\n");
        print("  3.adedg [name1] [name2] [weight]: Add an edge between two vertex.\n");
        print("  4.rmvex [name]: Remove a vertex.\n");
        print("  5.rmedg [name1] [name2]: Remove edges between two vertex.\n");
        print("  6.dfs [name]: Print the spanning tree of DFS start from [name].\n");
        print("  7.bfs [name]: Print the spanning tree of BFS start from [name].\n");
        print("  8.path [name1] [name2]: Print the shortest path from [name1] to [name2].\n");
        print("  9.dijk [name]: Print the shortest pathlength from [name] to all other vertices.\n");
        print("  x.quit: End testing adjacency multlist graph.\n");
    };

    using DFS = graph::traversal::adj_list::Traversal<std::string, graph::stack>;
    DFS dfs(G);
    using BFS = graph::traversal::adj_list::Traversal<std::string, graph::queue>;
    BFS bfs(G);

    using Dijk = graph::adj_list::Dijkstra<std::string>;
    Dijk dijk(G);

    using TreeNode = graph::TreeNode<uid_type>;

    // 树形打印函数
    std::function<void(const TreeNode *, const Mapper<std::string> &, const std::string &, bool)> printTree =
        [&](const TreeNode *root, const Mapper<std::string> &namehash, const std::string &prefix = "", bool is_last = true)
    {
        if (root == nullptr)
            return;

        // 打印当前节点
        print(prefix);
        if (prefix.empty())
        {
            // 根节点没有前缀
            print(namehash[root->val()], "\n");
        }
        else
        {
            // 子节点根据is_last使用不同前缀
            print("|- ", namehash[root->val()], "\n");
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
            printTree(children[i], namehash, new_prefix, last_child);
        }
    };

    choicesHelp();

    while (true)
    {
        std::string input = readline();
        std::istringstream iss(input);
        std::string choice_str;
        if (!(iss >> choice_str))
        {
            continue; // Skip empty input
        }
        auto convertChoice = [&]() -> int32_t
        {
            std::string &s = choice_str;
            if (s == "help" || s == "1" || s == "1.help")
                return 1;
            if (s == "advex" || s == "2" || s == "2.advex")
                return 2;
            if (s == "adedg" || s == "3" || s == "3.adedg")
                return 3;
            if (s == "rmvex" || s == "4" || s == "4.rmvex")
                return 4;
            if (s == "rmedg" || s == "5" || s == "5.rmedg")
                return 5;
            if (s == "dfs" || s == "6" || s == "6.dfs")
                return 6;
            if (s == "bfs" || s == "7" || s == "7.bfs")
                return 7;
            if (s == "path" || s == "8" || s == "8.path")
                return 8;
            if (s == "dijk" || s == "9" || s == "9.dijk")
                return 9;
            if (s == "quit" || s == "x" || s == "x.quit")
                return 10;
            return 0;
        };
        int32_t choice = convertChoice();
        switch (choice)
        {
        case 1:
        {
            choicesHelp();
            std::string extra;
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            break;
        }
        case 2:
        {
            std::string vexname;
            std::string extra;
            if (!(iss >> vexname))
            {
                print("Usage: 2.advex [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            namehash.insert(vexname);
            G.addVertex(vexname);
            print("Vertex added. uid is ", G.get_vertex_from_key(vexname).get_uid(), '\n');
            break;
        }
        case 3:
        {
            std::string vex1, vex2;
            weight_type weight;
            std::string extra;
            if (!(iss >> vex1 >> vex2 >> weight))
            {
                print("Usage: 3.adedg [name1] [name2] [weight]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            namehash.ensure(vex1);
            namehash.ensure(vex2);
            G.addEdge(vex1, vex2, weight);
            print("Edge added: from ", vex1, " to ", vex2, " with weight ", weight, '\n');
            break;
        }
        case 4:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 4.rmvex [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex.\n");
                break;
            }
            // 删除图中的顶点
            G.removeVertex(vex);
            // 从Mapper中删除键值对
            namehash.erase_by_key(vex);
            // 重置DFS和BFS
            // dfs.removeTree();
            // bfs.removeTree();
            // 重置Dijkstra
            dijk.resetAll();
            print("Vertex removed.\n");
            break;
        }
        case 5:
        {
            std::string vex1, vex2;
            std::string extra;
            if (!(iss >> vex1 >> vex2))
            {
                print("Usage: 5.rmedg [name1] [name2]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex1))
            {
                print("No such vertex: ", vex1, '\n');
                break;
            }
            if (!namehash.bp.count_by_key(vex2))
            {
                print("No such vertex: ", vex2, '\n');
                break;
            }
            G.removeEdge(vex1, vex2);
            print("Edge removed.\n");
            break;
        }
        case 6:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 6.dfs [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex: ", vex, '\n');
                break;
            }
            auto &access_sequence = dfs.startFromKey(vex);
            TreeNode *root = dfs.get_root();

            print("The DFS traversal sequence is: \n  ");
            for (auto &uid : access_sequence)
            {
                print(namehash[uid], " ");
            }
            print("\n");

            print("The spanning tree is: \n");
            printTree(root, namehash, "", false);
            print("\n");
            break;
        }
        case 7:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 7.bfs [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex: ", vex, '\n');
                break;
            }
            auto &access_sequence = bfs.startFromKey(vex);
            TreeNode *root = bfs.get_root();

            print("The BFS traversal sequence is: \n  ");
            for (auto &uid : access_sequence)
            {
                print(namehash[uid], " ");
            }
            print("\n");

            print("The spanning tree is: \n");
            printTree(root, namehash, "", false);
            print("\n");
            break;
        }
        case 8:
        {
            std::string vex1, vex2;
            std::string extra;
            if (!(iss >> vex1 >> vex2))
            {
                print("Usage: 8.path [name1] [name2]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex1))
            {
                print("No such vertex: ", vex1, '\n');
                break;
            }
            if (!namehash.bp.count_by_key(vex2))
            {
                print("No such vertex: ", vex2, '\n');
                break;
            }

            auto distance = dijk.distanceFromKey(vex1, vex2);
            if (distance == graph::kInf)
            {
                print("No path from ", vex1, " to ", vex2, ".\n");
                break;
            }
            print("The distance from ", vex1, " to ", vex2, " is: ", distance, '\n');
            auto path = dijk.pathFromKey(vex1, vex2);
            print("The shortest path from ", vex1, " to ", vex2, " is: \n  ");
            for (auto &uid : path)
            {
                print(namehash[uid], " ");
            }
            print("\n");
            break;
        }
        case 9:
        {
            std::string vex;
            std::string extra;
            if (!(iss >> vex))
            {
                print("Usage: 9.dijk [name]\n");
                break;
            }
            if (iss >> extra)
            {
                print("Warning: Extra parameters ignored.\n");
            }
            if (!namehash.bp.count_by_key(vex))
            {
                print("No such vertex: ", vex, '\n');
                break;
            }
            dijk.startFromKey(vex);
            print("The shortest pathlength from ", vex, " to all other vertices is: \n");
            for (auto &[uid, distance] : dijk.at(namehash(vex)))
            {
                print(" - ");
                if (distance == graph::kInf)
                {
                    print(namehash[uid], " is not reachable. ");
                }
                else
                {
                    print(namehash[uid], " is ", distance, " away. ");
                }
                print('\n');
            }
            break;
        }
        case 10:
            print("Test adjacency multlist graph finished.\n");
            return;
        default:
            print("Invalid operation.\n");
            break;
        }
    }
}