#pragma once

#include "graphmodel.h"
#include "primsolver.h"

#include <QMainWindow>
#include <QGraphicsScene>

class QSpinBox;
class QPushButton;
class QLabel;
class QTimer;

class MSTDemoWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MSTDemoWindow(QWidget *parent = nullptr);

private slots:
    void generateGraph();
    void playOrPause();
    void nextStep();
    void prevStep();
    void tick();

private:
    void rebuildScene();
    void renderStep();

    GraphModel m_graph;
    QVector<PrimStep> m_steps;
    QVector<MSTResult> m_allMST;

    int m_currentStep = 0;
    int m_startVertex = 0;

    QGraphicsScene *m_scene = nullptr;
    QSpinBox *m_vertexSpin = nullptr;
    QSpinBox *m_probSpin = nullptr;
    QLabel *m_statusLabel = nullptr;
    QPushButton *m_playBtn = nullptr;
    QTimer *m_timer = nullptr;
};
