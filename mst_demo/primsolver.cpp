#include "primsolver.h"

#include <QQueue>
#include <algorithm>
#include <limits>

PrimSolver::PrimSolver(const GraphModel &graph) : m_graph(graph) {}

QVector<PrimStep> PrimSolver::buildSingleRunSteps(int startVertex) const {
    QVector<PrimStep> steps;
    const int n = m_graph.vertexCount();
    if (n == 0 || startVertex < 0 || startVertex >= n) {
        return steps;
    }

    QSet<int> visited;
    visited.insert(startVertex);
    QVector<int> chosen;

    PrimStep init;
    init.visited = visited;
    init.description = QString("随机起点为 v%1").arg(startVertex);
    steps.push_back(init);

    while (visited.size() < n) {
        QVector<int> frontier;
        int bestW = std::numeric_limits<int>::max();
        for (int u : visited) {
            const QVector<int> inc = m_graph.incidentEdges(u);
            for (int edgeId : inc) {
                const Edge &e = m_graph.edges()[edgeId];
                const bool uIn = visited.contains(e.u);
                const bool vIn = visited.contains(e.v);
                if (uIn == vIn) {
                    continue;
                }
                frontier.push_back(edgeId);
                bestW = std::min(bestW, e.w);
            }
        }
        if (frontier.isEmpty()) {
            break;
        }

        int picked = -1;
        for (int edgeId : frontier) {
            if (m_graph.edges()[edgeId].w == bestW) {
                picked = edgeId;
                break;
            }
        }

        const Edge &pe = m_graph.edges()[picked];
        visited.insert(pe.u);
        visited.insert(pe.v);
        chosen.push_back(picked);

        PrimStep s;
        s.visited = visited;
        s.frontierEdgeIds = frontier;
        s.chosenEdgeIds = chosen;
        s.pickedEdgeId = picked;
        s.description = QString("从割边中选最小权值边 e(%1,%2), w=%3")
                        .arg(pe.u).arg(pe.v).arg(pe.w);
        steps.push_back(s);
    }

    return steps;
}

QVector<MSTResult> PrimSolver::enumerateAllMSTByPrimIdea() const {
    QVector<MSTResult> results;
    const int n = m_graph.vertexCount();
    if (n <= 1) {
        return results;
    }

    int bestWeight = std::numeric_limits<int>::max();
    QSet<QString> dedup;

    for (int s = 0; s < n; ++s) {
        QSet<int> visited;
        visited.insert(s);
        dfsEnumerate(visited, {}, 0, bestWeight, results, dedup);
    }

    return results;
}

void PrimSolver::dfsEnumerate(
    QSet<int> visited,
    QVector<int> chosen,
    int chosenWeight,
    int &bestWeight,
    QVector<MSTResult> &results,
    QSet<QString> &dedup
) const {
    const int n = m_graph.vertexCount();
    if (visited.size() == n) {
        if (chosen.size() != n - 1) {
            return;
        }
        if (chosenWeight > bestWeight) {
            return;
        }
        const QString key = normalizeKey(chosen);
        if (chosenWeight < bestWeight) {
            bestWeight = chosenWeight;
            results.clear();
            dedup.clear();
        }
        if (!dedup.contains(key)) {
            dedup.insert(key);
            results.push_back({chosen, chosenWeight});
        }
        return;
    }

    QVector<int> crossing;
    int bestCutW = std::numeric_limits<int>::max();
    for (int u : visited) {
        const QVector<int> inc = m_graph.incidentEdges(u);
        for (int edgeId : inc) {
            const Edge &e = m_graph.edges()[edgeId];
            const bool uIn = visited.contains(e.u);
            const bool vIn = visited.contains(e.v);
            if (uIn == vIn) {
                continue;
            }
            if (e.w < bestCutW) {
                crossing.clear();
                bestCutW = e.w;
                crossing.push_back(edgeId);
            } else if (e.w == bestCutW) {
                crossing.push_back(edgeId);
            }
        }
    }

    if (crossing.isEmpty()) {
        return;
    }

    if (chosenWeight + bestCutW > bestWeight) {
        return;
    }

    for (int edgeId : crossing) {
        const Edge &e = m_graph.edges()[edgeId];
        QSet<int> nextVisited = visited;
        nextVisited.insert(e.u);
        nextVisited.insert(e.v);

        QVector<int> nextChosen = chosen;
        nextChosen.push_back(edgeId);

        dfsEnumerate(nextVisited, nextChosen, chosenWeight + e.w, bestWeight, results, dedup);
    }
}

QString PrimSolver::normalizeKey(const QVector<int> &edgeIds) const {
    QVector<int> sorted = edgeIds;
    std::sort(sorted.begin(), sorted.end());
    QStringList parts;
    for (int id : sorted) {
        parts.push_back(QString::number(id));
    }
    return parts.join('-');
}
