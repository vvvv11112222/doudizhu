#include "graphmodel.h"

#include <QLineF>
#include <QtMath>

void GraphModel::clear() {
    m_positions.clear();
    m_edges.clear();
    m_adjEdgeIds.clear();
}

void GraphModel::generateRandomConnected(int n, double extraEdgeProbability, int minW, int maxW, std::mt19937 &rng) {
    clear();
    if (n <= 1) {
        return;
    }

    m_positions.resize(n);
    m_adjEdgeIds = QVector<QVector<int>>(n);

    const qreal radius = 230.0;
    const QPointF center(300.0, 250.0);
    for (int i = 0; i < n; ++i) {
        const qreal angle = 2.0 * M_PI * static_cast<qreal>(i) / static_cast<qreal>(n);
        m_positions[i] = center + QPointF(radius * qCos(angle), radius * qSin(angle));
    }

    std::uniform_int_distribution<int> weightDist(minW, maxW);
    auto addEdge = [&](int u, int v) {
        Edge e;
        e.id = m_edges.size();
        e.u = u;
        e.v = v;
        e.w = weightDist(rng);
        m_edges.push_back(e);
        m_adjEdgeIds[u].push_back(e.id);
        m_adjEdgeIds[v].push_back(e.id);
    };

    // 先生成一棵随机树，保证连通。
    for (int v = 1; v < n; ++v) {
        std::uniform_int_distribution<int> parentDist(0, v - 1);
        addEdge(v, parentDist(rng));
    }

    std::bernoulli_distribution extraDist(extraEdgeProbability);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool exists = false;
            for (int edgeId : m_adjEdgeIds[i]) {
                const Edge &e = m_edges[edgeId];
                if ((e.u == i && e.v == j) || (e.u == j && e.v == i)) {
                    exists = true;
                    break;
                }
            }
            if (!exists && extraDist(rng)) {
                addEdge(i, j);
            }
        }
    }
}

int GraphModel::vertexCount() const {
    return m_positions.size();
}

const QVector<QPointF>& GraphModel::positions() const {
    return m_positions;
}

const QVector<Edge>& GraphModel::edges() const {
    return m_edges;
}

QVector<int> GraphModel::incidentEdges(int vertex) const {
    if (vertex < 0 || vertex >= m_adjEdgeIds.size()) {
        return {};
    }
    return m_adjEdgeIds[vertex];
}
