#include "mstdemowindow.h"

#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QPen>
#include <QPushButton>
#include <QRandomGenerator>
#include <QSpinBox>
#include <QTimer>
#include <QVBoxLayout>
#include <random>

MSTDemoWindow::MSTDemoWindow(QWidget *parent)
    : QMainWindow(parent), m_scene(new QGraphicsScene(this)), m_timer(new QTimer(this)) {
    auto *central = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(central);
    auto *controls = new QHBoxLayout;

    m_vertexSpin = new QSpinBox(this);
    m_vertexSpin->setRange(4, 12);
    m_vertexSpin->setValue(7);

    m_probSpin = new QSpinBox(this);
    m_probSpin->setRange(10, 80);
    m_probSpin->setValue(35);

    auto *genBtn = new QPushButton("随机生成图", this);
    auto *prevBtn = new QPushButton("上一步", this);
    auto *nextBtn = new QPushButton("下一步", this);
    m_playBtn = new QPushButton("播放", this);
    m_statusLabel = new QLabel(this);

    controls->addWidget(new QLabel("顶点数", this));
    controls->addWidget(m_vertexSpin);
    controls->addWidget(new QLabel("额外边概率(%)", this));
    controls->addWidget(m_probSpin);
    controls->addWidget(genBtn);
    controls->addWidget(prevBtn);
    controls->addWidget(nextBtn);
    controls->addWidget(m_playBtn);

    auto *view = new QGraphicsView(m_scene, this);
    view->setRenderHint(QPainter::Antialiasing, true);
    mainLayout->addLayout(controls);
    mainLayout->addWidget(view, 1);
    mainLayout->addWidget(m_statusLabel);

    setCentralWidget(central);
    resize(860, 660);
    setWindowTitle("Prim最小生成树动态图演示");

    m_timer->setInterval(900);

    connect(genBtn, &QPushButton::clicked, this, &MSTDemoWindow::generateGraph);
    connect(nextBtn, &QPushButton::clicked, this, &MSTDemoWindow::nextStep);
    connect(prevBtn, &QPushButton::clicked, this, &MSTDemoWindow::prevStep);
    connect(m_playBtn, &QPushButton::clicked, this, &MSTDemoWindow::playOrPause);
    connect(m_timer, &QTimer::timeout, this, &MSTDemoWindow::tick);

    generateGraph();
}

void MSTDemoWindow::generateGraph() {
    std::random_device rd;
    std::mt19937 rng(rd());

    const int n = m_vertexSpin->value();
    const double prob = m_probSpin->value() / 100.0;

    m_graph.generateRandomConnected(n, prob, 1, 20, rng);

    std::uniform_int_distribution<int> startDist(0, n - 1);
    m_startVertex = startDist(rng);

    PrimSolver solver(m_graph);
    m_steps = solver.buildSingleRunSteps(m_startVertex);
    m_allMST = solver.enumerateAllMSTByPrimIdea();

    m_currentStep = 0;
    m_timer->stop();
    m_playBtn->setText("播放");

    rebuildScene();
    renderStep();
}

void MSTDemoWindow::playOrPause() {
    if (m_steps.isEmpty()) {
        return;
    }
    if (m_timer->isActive()) {
        m_timer->stop();
        m_playBtn->setText("播放");
    } else {
        m_timer->start();
        m_playBtn->setText("暂停");
    }
}

void MSTDemoWindow::nextStep() {
    if (m_currentStep + 1 < m_steps.size()) {
        ++m_currentStep;
        renderStep();
    }
}

void MSTDemoWindow::prevStep() {
    if (m_currentStep > 0) {
        --m_currentStep;
        renderStep();
    }
}

void MSTDemoWindow::tick() {
    if (m_currentStep + 1 < m_steps.size()) {
        ++m_currentStep;
        renderStep();
    } else {
        m_timer->stop();
        m_playBtn->setText("播放");
    }
}

void MSTDemoWindow::rebuildScene() {
    m_scene->clear();
    m_scene->setSceneRect(0, 0, 620, 520);
}

void MSTDemoWindow::renderStep() {
    rebuildScene();
    if (m_steps.isEmpty()) {
        return;
    }

    const PrimStep &step = m_steps[m_currentStep];
    QSet<int> chosenSet(step.chosenEdgeIds.begin(), step.chosenEdgeIds.end());
    QSet<int> frontierSet(step.frontierEdgeIds.begin(), step.frontierEdgeIds.end());

    for (const Edge &e : m_graph.edges()) {
        const QPointF p1 = m_graph.positions()[e.u];
        const QPointF p2 = m_graph.positions()[e.v];

        QPen pen(Qt::lightGray, 2);
        if (frontierSet.contains(e.id)) {
            pen = QPen(QColor("#f39c12"), 3, Qt::DashLine);
        }
        if (chosenSet.contains(e.id)) {
            pen = QPen(QColor("#2ecc71"), 4);
        }
        if (e.id == step.pickedEdgeId) {
            pen = QPen(QColor("#e74c3c"), 5);
        }

        m_scene->addLine(QLineF(p1, p2), pen);

        auto *text = m_scene->addSimpleText(QString::number(e.w));
        text->setBrush(QBrush(Qt::darkBlue));
        text->setPos((p1 + p2) / 2.0);
    }

    for (int i = 0; i < m_graph.vertexCount(); ++i) {
        const QPointF p = m_graph.positions()[i];
        QColor color = step.visited.contains(i) ? QColor("#3498db") : QColor("#ecf0f1");
        m_scene->addEllipse(p.x() - 16, p.y() - 16, 32, 32, QPen(Qt::black, 2), QBrush(color));
        auto *lab = m_scene->addSimpleText(QString("v%1").arg(i));
        lab->setPos(p.x() - 10, p.y() - 10);
    }

    QString mstSummary = QString("共找到 %1 棵最小生成树").arg(m_allMST.size());
    if (!m_allMST.isEmpty()) {
        mstSummary += QString("，最小权值=%1").arg(m_allMST.front().totalWeight);
    }

    m_statusLabel->setText(
        QString("Step %1/%2 | %3 | %4")
            .arg(m_currentStep + 1)
            .arg(m_steps.size())
            .arg(step.description)
            .arg(mstSummary)
    );
}
