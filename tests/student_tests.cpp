// Exit code 0 = all checks passed, 1 = at least one failure.

#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

int passes   = 0;
int failures = 0;

std::string ids(const std::vector<Vertex> &v)
{
    std::string out = "[";
    for (std::size_t i = 0; i < v.size(); ++i)
    {
        if (i != 0)
            out += ", ";
        out += std::to_string(v[i]);
    }
    return out + "]";
}

void check(const std::string &label, const std::vector<Vertex> &actual,
           const std::vector<Vertex> &expected)
{
    if (actual == expected)
    {
        ++passes;
        std::cout << "  PASS  " << label << "\n";
    }
    else
    {
        ++failures;
        std::cout << "  FAIL  " << label << "\n"
                  << "        expected: " << ids(expected) << "\n"
                  << "        actual:   " << ids(actual) << "\n";
    }
}

void checkTrue(const std::string &label, bool ok)
{
    if (ok)
    {
        ++passes;
        std::cout << "  PASS  " << label << "\n";
    }
    else
    {
        ++failures;
        std::cout << "  FAIL  " << label << "\n";
    }
}

std::vector<Edge> withoutWalkway(const std::vector<Edge> &edges, Vertex u, Vertex v)
{
    std::vector<Edge> kept;
    kept.reserve(edges.size());
    for (const Edge &edge : edges)
        if (!((edge.first == u && edge.second == v) ||
              (edge.first == v && edge.second == u)))
            kept.push_back(edge);
    return kept;
}

} // namespace

int main()
{
    // Campus map: A=0, B=1, C=2, D=3, E=4, F=5

    // [1] Graph construction -------------------------------------------
    std::cout << "[1] buildGraph\n";

    // Edge (1,2) appears twice, and reversed as (2,1): must end up listed once.
    const Graph dedup = buildGraph(3, {{1, 2}, {2, 1}, {1, 2}, {0, 2}});
    check("repeated + reversed edge listed once (vertex 1 row)", dedup[1], {2});
    check("neighbors ascending, once each (vertex 2 row)",      dedup[2], {0, 1});

    // Vertex 3 has no edges but must still get its own row.
    const Graph isolated = buildGraph(4, {{0, 1}});
    checkTrue("isolated vertex keeps an (empty) row", isolated.size() == 4 && isolated[3].empty());

    // [2]-[5] Required cases -------------------------------------------
    const std::vector<Edge> walkways = {
        {0, 1}, // A - B
        {0, 2}, // A - C
        {1, 3}, // B - D
        {2, 4}, // C - E
        {3, 4}, // D - E
        {4, 5}, // E - F
    };
    const Graph campus = buildGraph(6, walkways);

    std::cout << "\n[2] Required case 1: original campus, A to F\n";
    check("BFS path", shortestPathBFS(campus, 0, 5), {0, 2, 4, 5});
    check("DFS order", depthFirstOrder(campus, 0), {0, 1, 3, 4, 2, 5});

    std::cout << "\n[3] Required case 2: close C-E in both directions, A to F\n";
    const Graph campusNoCE = buildGraph(6, withoutWalkway(walkways, 2, 4));
    check("BFS path", shortestPathBFS(campusNoCE, 0, 5), {0, 1, 3, 4, 5});
    check("DFS order", depthFirstOrder(campusNoCE, 0), {0, 1, 3, 4, 5, 2});

    std::cout << "\n[4] Required case 3: close E-F in the original campus, A to F\n";
    const Graph campusNoEF = buildGraph(6, withoutWalkway(walkways, 4, 5));
    check("BFS path (F unreachable -> empty)", shortestPathBFS(campusNoEF, 0, 5), {});
    check("DFS order (F not visited)", depthFirstOrder(campusNoEF, 0), {0, 1, 3, 4, 2});

    std::cout << "\n[5] Required case 4: original campus, A to A\n";
    check("BFS path (start == goal)", shortestPathBFS(campus, 0, 0), {0});
    check("DFS order", depthFirstOrder(campus, 0), {0, 1, 3, 4, 2, 5});

    // [6] Own changed-input case ---------------------------------------
    std::cout << "\n[6] Own case: disconnected graph (components {0,1,2} and {3,4})\n";
    const Graph split = buildGraph(5, {{0, 1}, {1, 2}, {3, 4}});
    check("BFS 0->4 across components is empty", shortestPathBFS(split, 0, 4), {});
    check("DFS from 0 returns only its component", depthFirstOrder(split, 0), {0, 1, 2});

    // [7] Immutability --------------------------------------------------
    std::cout << "\n[7] Searches leave the graph unchanged\n";
    const Graph snapshot = campus;
    shortestPathBFS(campus, 0, 5);
    depthFirstOrder(campus, 0);
    checkTrue("campus identical after both searches", snapshot == campus);

    // Summary -----------------------------------------------------------
    std::cout << "\n" << passes << " passed, " << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}