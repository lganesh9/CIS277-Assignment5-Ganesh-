#include "GraphSearch.h"
#include <queue>
#include <algorithm>

static void depthFirstHelper(const Graph &graph, std::vector<Vertex> &out, std::vector<bool> &seen, Vertex start)
{
    if (seen[start])
        return;
    out.push_back(start);
    seen[start] = true;
    for (Vertex neighbor : graph[start])
        depthFirstHelper(graph, out, seen, neighbor);
}

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge> &edges)
{
    Graph graph(vertexCount);
    for (Edge edge : edges)
    {
        graph[edge.first].push_back(edge.second);
        graph[edge.second].push_back(edge.first);
    }
    for (auto &neighbors : graph)
    {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
    }
    return graph;
}

std::vector<Vertex> shortestPathBFS(const Graph &graph, Vertex start, Vertex goal)
{
    if (start >= graph.size() || goal >= graph.size())
        return {};
    std::queue<Vertex> pending;
    std::vector<bool> seen(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), graph.size());
    parent[start] = start;
    seen[start] = true;
    pending.push(start);
    while (!pending.empty())
    {
        const Vertex current = pending.front();
        pending.pop();
        if (current == goal)
        {
            std::vector<Vertex> route;
            for (Vertex v = goal; v != start; v = parent[v])
                route.push_back(v);
            route.push_back(start);
            std::reverse(route.begin(), route.end());
            return route;
        }
        for (Vertex neighbor : graph[current])
        {
            if (!seen[neighbor])
            {
                seen[neighbor] = true;
                parent[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }
    return {};
}
std::vector<Vertex> depthFirstOrder(const Graph &graph, Vertex start)
{
    if (start >= graph.size())
        return {};
    std::vector<Vertex> output;
    std::vector<bool> seen(graph.size(), false);
    depthFirstHelper(graph, output, seen, start);
    return output;
}