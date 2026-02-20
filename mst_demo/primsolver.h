#pragma once

#include "graphmodel.h"

#include <QSet>
#include <QString>
#include <QVector>

struct PrimStep {
    QSet<int> visited;
    QVector<int> chosenEdgeIds;
    QVector<int> frontierEdgeIds;
    int pickedEdgeId = -1;
    QString description;
};

struct MSTResult {
    QVector<int> edgeIds;
    int totalWeight = 0;
};

class PrimSolver {
public:
    explicit PrimSolver(const GraphModel &graph);

    QVector<PrimStep> buildSingleRunSteps(int startVertex) const;
    QVector<MSTResult> enumerateAllMSTByPrimIdea() const;

private:
    void dfsEnumerate(
        QSet<int> visited,
        QVector<int> chosen,
        int chosenWeight,
        int &bestWeight,
        QVector<MSTResult> &results,
        QSet<QString> &dedup
    ) const;

    QString normalizeKey(const QVector<int> &edgeIds) const;

    const GraphModel &m_graph;
};
