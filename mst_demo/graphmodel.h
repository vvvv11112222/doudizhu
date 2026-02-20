#pragma once

#include <QPointF>
#include <QVector>
#include <random>

struct Edge {
    int id = -1;
    int u = -1;
    int v = -1;
    int w = 0;
};

class GraphModel {
public:
    void clear();
    void generateRandomConnected(int n, double extraEdgeProbability, int minW, int maxW, std::mt19937 &rng);

    int vertexCount() const;
    const QVector<QPointF>& positions() const;
    const QVector<Edge>& edges() const;
    QVector<int> incidentEdges(int vertex) const;

private:
    QVector<QPointF> m_positions;
    QVector<Edge> m_edges;
    QVector<QVector<int>> m_adjEdgeIds;
};
