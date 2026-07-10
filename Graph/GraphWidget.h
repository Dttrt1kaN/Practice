#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QWidget>
#include <QVector>
#include <QPair>
#include <QPointF>
#include <QTimer>

class GraphWidget : public QWidget
{
    Q_OBJECT
public:
    explicit GraphWidget(QWidget *parent = nullptr);

    bool loadGraphFromFile(const QString &fileName);
    int vertexCount() const;
    int edgeCount() const;
    void highlightPath(const QVector<int> &path);

    QVector<int> findShortestPath(int from, int to);
    void startCarAnimation(const QVector<int> &path);
    void stopCarAnimation();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void onAnimationTick();

private:
    int numVertices;
    QVector<QPair<int, int>> edges;
    QVector<int> highlightedPath;
    QVector<QPointF> vertexPositions;

    int draggedVertex;

    QTimer *animationTimer;
    QPointF carPosition;
    int currentSegmentIndex;
    double carAngle;
    bool carMoving;
    double carSpeed;

    QPointF circleCenter() const;
    double layoutRadius() const;
    double vertexRadius() const;
    void initializePositions();
    int vertexAt(const QPointF &pos) const;
    double edgeWeight(int u, int v) const;
    void drawCar(QPainter &painter, const QPointF &pos, double angle);
};

#endif
