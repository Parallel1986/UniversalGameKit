#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <unordered_map>
#include <utility>
#include <vector>

namespace UGK
{
    using FGraphNodeId = std::uint64_t;

    // One allocator is shared by all transport graphs. The game authority owns
    // allocation and persistence/replication of its next ID.
    class FGraphNodeIdAllocator final
    {
    public:
        explicit FGraphNodeIdAllocator(FGraphNodeId firstId = 1) noexcept
            : m_nextId(firstId),
              m_exhausted(firstId == 0)
        {
        }

        [[nodiscard]] std::optional<FGraphNodeId> Allocate() noexcept
        {
            if (m_exhausted)
            {
                return std::nullopt;
            }

            const FGraphNodeId id = m_nextId;
            if (m_nextId == std::numeric_limits<FGraphNodeId>::max())
            {
                m_exhausted = true;
            }
            else
            {
                ++m_nextId;
            }
            return id;
        }

        [[nodiscard]] bool RestoreNextId(FGraphNodeId nextId) noexcept
        {
            if (nextId == 0)
            {
                return false;
            }
            m_nextId = nextId;
            m_exhausted = false;
            return true;
        }

        [[nodiscard]] FGraphNodeId GetNextId() const noexcept { return m_nextId; }
        [[nodiscard]] bool IsExhausted() const noexcept { return m_exhausted; }

    private:
        FGraphNodeId m_nextId = 1;
        bool m_exhausted = false;
    };

    // Generic graph with non-negative edge costs. For transport route selection,
    // callers should use estimated traversal time as the cost.
    class FGraph final
    {
    public:
        struct FPath final
        {
            std::vector<FGraphNodeId> Nodes;
            double TotalCost = 0.0;
        };

        explicit FGraph(bool isDirected = true) noexcept
            : m_isDirected(isDirected)
        {
        }

        [[nodiscard]] bool IsDirected() const noexcept { return m_isDirected; }
        [[nodiscard]] std::size_t GetNodeCount() const noexcept { return m_adjacency.size(); }
        [[nodiscard]] std::size_t GetEdgeCount() const noexcept { return m_edges.size(); }
        [[nodiscard]] bool ContainsNode(FGraphNodeId nodeId) const noexcept
        {
            return m_adjacency.find(nodeId) != m_adjacency.end();
        }

        [[nodiscard]] bool AddNode(FGraphNodeId nodeId)
        {
            if (nodeId == 0)
            {
                return false;
            }
            return m_adjacency.emplace(nodeId, std::vector<std::size_t>{}).second;
        }

        [[nodiscard]] bool AddEdge(FGraphNodeId from, FGraphNodeId to, double cost)
        {
            if (!ContainsNode(from) || !ContainsNode(to) || !std::isfinite(cost) || cost < 0.0)
            {
                return false;
            }

            const std::size_t edgeIndex = m_edges.size();
            m_edges.push_back({from, to, cost});
            m_adjacency[from].push_back(edgeIndex);
            if (!m_isDirected && from != to)
            {
                m_adjacency[to].push_back(edgeIndex);
            }
            return true;
        }

        [[nodiscard]] bool RemoveNode(FGraphNodeId nodeId)
        {
            if (!ContainsNode(nodeId))
            {
                return false;
            }

            std::vector<FEdge> remainingEdges;
            remainingEdges.reserve(m_edges.size());
            for (const FEdge& edge : m_edges)
            {
                if (edge.From != nodeId && edge.To != nodeId)
                {
                    remainingEdges.push_back(edge);
                }
            }

            m_adjacency.erase(nodeId);
            m_edges.clear();
            for (auto& entry : m_adjacency)
            {
                entry.second.clear();
            }
            for (const FEdge& edge : remainingEdges)
            {
                const std::size_t edgeIndex = m_edges.size();
                m_edges.push_back(edge);
                m_adjacency[edge.From].push_back(edgeIndex);
                if (!m_isDirected && edge.From != edge.To)
                {
                    m_adjacency[edge.To].push_back(edgeIndex);
                }
            }
            return true;
        }

        [[nodiscard]] std::optional<FPath> FindShortestPath(FGraphNodeId start, FGraphNodeId goal) const
        {
            if (!ContainsNode(start) || !ContainsNode(goal))
            {
                return std::nullopt;
            }
            if (start == goal)
            {
                return FPath{{start}, 0.0};
            }

            using FQueueItem = std::pair<double, FGraphNodeId>;
            std::priority_queue<FQueueItem, std::vector<FQueueItem>, std::greater<FQueueItem>> queue;
            std::unordered_map<FGraphNodeId, double> distances;
            std::unordered_map<FGraphNodeId, FGraphNodeId> previous;
            distances.reserve(m_adjacency.size());
            for (const auto& entry : m_adjacency)
            {
                distances.emplace(entry.first, std::numeric_limits<double>::infinity());
            }
            distances[start] = 0.0;
            queue.emplace(0.0, start);

            while (!queue.empty())
            {
                const auto [distance, nodeId] = queue.top();
                queue.pop();
                if (distance > distances[nodeId])
                {
                    continue;
                }
                if (nodeId == goal)
                {
                    break;
                }

                for (const std::size_t edgeIndex : m_adjacency.at(nodeId))
                {
                    const FEdge& edge = m_edges[edgeIndex];
                    if (m_isDirected && edge.From != nodeId)
                    {
                        continue;
                    }
                    const FGraphNodeId next = edge.From == nodeId ? edge.To : edge.From;
                    const double candidate = distance + edge.Cost;
                    if (candidate < distances[next])
                    {
                        distances[next] = candidate;
                        previous[next] = nodeId;
                        queue.emplace(candidate, next);
                    }
                }
            }

            if (!std::isfinite(distances[goal]))
            {
                return std::nullopt;
            }

            std::vector<FGraphNodeId> path;
            for (FGraphNodeId nodeId = goal;; nodeId = previous.at(nodeId))
            {
                path.push_back(nodeId);
                if (nodeId == start)
                {
                    break;
                }
            }
            std::reverse(path.begin(), path.end());
            return FPath{std::move(path), distances[goal]};
        }

    private:
        struct FEdge final
        {
            FGraphNodeId From = 0;
            FGraphNodeId To = 0;
            double Cost = 0.0;
        };

        bool m_isDirected = true;
        std::unordered_map<FGraphNodeId, std::vector<std::size_t>> m_adjacency;
        std::vector<FEdge> m_edges;
    };
}
