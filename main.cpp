#include "GraphSearch.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

const std::string BUILDINGS = "ABCDEF";

std::string building(Vertex v)
{
    return v < BUILDINGS.size() ? std::string(1, BUILDINGS[v]) : std::string("?");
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

void printBfs(const std::vector<Vertex> &path)
{
    if (path.empty())
    {
        std::cout << "  BFS path : (unreachable - empty vector returned)\n";
        return;
    }
    std::cout << "  BFS path : " << building(path.front());
    for (std::size_t i = 1; i < path.size(); ++i)
        std::cout << " -> " << building(path[i]);
    std::cout << "  (" << path.size() - 1 << " walkways)\n";
}

void printDfs(const std::vector<Vertex> &order)
{
    std::cout << "  DFS order: ";
    if (order.empty())
    {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < order.size(); ++i)
    {
        if (i != 0)
            std::cout << ", ";
        std::cout << building(order[i]);
    }
    std::cout << '\n';
}

void runCase(int number, const std::string &title,
             const Graph &graph, Vertex start, Vertex goal)
{
    std::cout << number << ". " << title << '\n';
    printBfs(shortestPathBFS(graph, start, goal));
    printDfs(depthFirstOrder(graph, start));
    std::cout << '\n';
}

}

int main()
{
    
    const std::vector<Edge> walkways = {
        {0, 1}, // A - B
        {0, 2}, // A - C
        {1, 3}, // B - D
        {2, 4}, // C - E
        {3, 4}, // D - E
        {4, 5}, // E - F
    };

    const Graph originalCampus = buildGraph(6, walkways);

    // Case 1 — expected: BFS A -> C -> E -> F (3 walkways); DFS A, B, D, E, C, F
    runCase(1, "Original campus, A to F", originalCampus, 0, 5);

    // Case 2 — expected: BFS A -> B -> D -> E -> F (4 walkways); DFS A, B, D, E, F, C
    const Graph campusNoCE = buildGraph(6, withoutWalkway(walkways, 2, 4));
    runCase(2, "Close C-E in both directions, A to F", campusNoCE, 0, 5);

    // Case 3 — expected: BFS empty path; DFS A, B, D, E, C
    const Graph campusNoEF = buildGraph(6, withoutWalkway(walkways, 4, 5));
    runCase(3, "Close E-F in the original campus, A to F", campusNoEF, 0, 5);

    // Case 4 — expected: BFS A (0 walkways); DFS A, B, D, E, C, F
    runCase(4, "Original campus, A to A", originalCampus, 0, 0);

    return 0;
}