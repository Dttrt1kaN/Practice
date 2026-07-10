#include "graphwidget.h"
#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <QtMath>
#include <QMouseEvent>
#include <QVector>
#include <QQueue>
#include <limits>

GraphWidget::GraphWidget(QWidget *parent)
    : QWidget(parent), numVertices(0), draggedVertex(-1),
    animationTimer(new QTimer(this)),
    currentSegmentIndex(0), carAngle(0), carMoving(false),
    carSpeed(4.0)
{
    animationTimer->setInterval(30);
    connect(animationTimer, &QTimer::timeout, this, &GraphWidget::onAnimationTick);
}

bool GraphWidget::loadGraphFromFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    in >> numVertices;
    int numEdges;
    in >> numEdges;

    edges.clear();
    for (int i = 0; i < numEdges; ++i)
    {
        int u, v;
        in >> u >> v;
        if (u >= 1 && u <= numVertices && v >= 1 && v <= numVertices)
            edges.append({u, v});
    }

    highlightedPath.clear();
    stopCarAnimation();
    initializePositions();
    update();
    return true;
}

int GraphWidget::vertexCount() const { return numVertices; }
int GraphWidget::edgeCount() const { return edges.size(); }

void GraphWidget::highlightPath(const QVector<int> &path)
{
    highlightedPath = path;
    update();
}

void GraphWidget::initializePositions()
{
    vertexPositions.clear();
    QPointF center = circleCenter();
    double r = layoutRadius();

    for (int i = 0; i < numVertices; ++i)
    {
        double angle = -M_PI / 2.0 + 2.0 * M_PI * i / numVertices;
        QPointF pos(center.x() + r * qCos(angle),
                    center.y() + r * qSin(angle));
        vertexPositions.append(pos);
    }
}

QPointF GraphWidget::circleCenter() const
{
    return QPointF(width() / 2.0, height() / 2.0);
}

double GraphWidget::layoutRadius() const
{
    return 0.4 * (height() / 2.0);
}

double GraphWidget::vertexRadius() const
{
    double base = 0.05 * (height() / 2.0);
    if (numVertices <= 0) return base;
    double scale = qMin(1.0, 10.0 / numVertices);
    return base * scale;
}

int GraphWidget::vertexAt(const QPointF &pos) const
{
    double vRadius = vertexRadius();
    double hitRadius = vRadius + 5;

    for (int i = 0; i < numVertices; ++i)
    {
        QPointF diff = vertexPositions[i] - pos;
        if (qSqrt(diff.x() * diff.x() + diff.y() * diff.y()) <= hitRadius)
            return i;
    }
    return -1;
}

double GraphWidget::edgeWeight(int u, int v) const
{
    QPointF diff = vertexPositions[u] - vertexPositions[v];
    return qSqrt(diff.x() * diff.x() + diff.y() * diff.y());
}

QVector<int> GraphWidget::findShortestPath(int from, int to)
{
    if (from < 1 || from > numVertices || to < 1 || to > numVertices)
        return QVector<int>();

    int start = from - 1;
    int end = to - 1;

    const double INF = std::numeric_limits<double>::max();
    QVector<double> dist(numVertices, INF);
    QVector<int> prev(numVertices, -1);
    QVector<bool> visited(numVertices, false);

    dist[start] = 0;
    for (int iter = 0; iter < numVertices; ++iter)
    {
        int u = -1;
        double minDist = INF;
        for (int i = 0; i < numVertices; ++i)
        {
            if (!visited[i] && dist[i] < minDist)
            {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        for (const auto &edge : edges)
        {
            int a = edge.first - 1;
            int b = edge.second - 1;

            int neighbor = -1;
            if (a == u) neighbor = b;
            else if (b == u) neighbor = a;

            if (neighbor != -1 && !visited[neighbor])
            {
                double weight = edgeWeight(u, neighbor);
                if (dist[u] + weight < dist[neighbor])
                {
                    dist[neighbor] = dist[u] + weight;
                    prev[neighbor] = u;
                }
            }
        }
    }

    if (dist[end] == INF) return QVector<int>();

    QVector<int> path;
    int current = end;
    while (current != -1)
    {
        path.prepend(current + 1);
        current = prev[current];
    }

    return path;
}

void GraphWidget::startCarAnimation(const QVector<int> &path)
{
    if (path.size() < 2) return;

    highlightedPath = path;
    currentSegmentIndex = 0;
    carPosition = vertexPositions[path[0] - 1];
    carAngle = 0;
    carMoving = true;
    animationTimer->start();
    update();
}

void GraphWidget::stopCarAnimation()
{
    animationTimer->stop();
    carMoving = false;
    update();
}

void GraphWidget::onAnimationTick()
{
    if (!carMoving || currentSegmentIndex + 1 >= highlightedPath.size())
    {
        animationTimer->stop();
        carMoving = false;
        update();
        return;
    }

    QPointF target = vertexPositions[highlightedPath[currentSegmentIndex + 1] - 1];
    QPointF diff = target - carPosition;
    double distance = qSqrt(diff.x() * diff.x() + diff.y() * diff.y());

    carAngle = qRadiansToDegrees(qAtan2(-diff.y(), diff.x()));

    if (distance <= carSpeed)
    {
        carPosition = target;
        currentSegmentIndex++;
    }
    else
    {
        double dx = diff.x() / distance * carSpeed;
        double dy = diff.y() / distance * carSpeed;
        carPosition.setX(carPosition.x() + dx);
        carPosition.setY(carPosition.y() + dy);
    }

    update();
}

void GraphWidget::drawCar(QPainter &painter, const QPointF &pos, double angle)
{
    painter.save();
    painter.translate(pos);
    painter.rotate(-angle);

    double carLength = 28;
    double carWidth = 14;

    painter.setBrush(QColor(0, 0, 0, 80));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(QRectF(-carLength/2 + 2, -carWidth/2 + 2, carLength, carWidth), 4, 4);

    painter.setBrush(QColor(220, 50, 50));
    painter.setPen(QPen(Qt::black, 1));
    painter.drawRoundedRect(QRectF(-carLength/2, -carWidth/2, carLength, carWidth), 4, 4);

    painter.setBrush(QColor(150, 200, 255));
    painter.drawRoundedRect(QRectF(-carLength/6, -carWidth/2 + 2, carLength/3, carWidth - 4), 2, 2);

    painter.setBrush(QColor(255, 255, 150));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(QRectF(carLength/2 - 4, -carWidth/2 + 2, 3, 3));
    painter.drawEllipse(QRectF(carLength/2 - 4, carWidth/2 - 5, 3, 3));

    painter.setBrush(Qt::black);
    painter.drawEllipse(QRectF(-carLength/2 + 2, -carWidth/2 - 2, 6, 4));
    painter.drawEllipse(QRectF(-carLength/2 + 2, carWidth/2 - 2, 6, 4));
    painter.drawEllipse(QRectF(carLength/2 - 8, -carWidth/2 - 2, 6, 4));
    painter.drawEllipse(QRectF(carLength/2 - 8, carWidth/2 - 2, 6, 4));

    painter.restore();
}

void GraphWidget::mousePressEvent(QMouseEvent *event)
{
    draggedVertex = vertexAt(event->pos());
    if (draggedVertex != -1)
    {
        setCursor(Qt::ClosedHandCursor);
        stopCarAnimation();
    }
}

void GraphWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (draggedVertex != -1)
    {
        double vRadius = vertexRadius();
        QPointF newPos = event->pos();
        newPos.setX(qBound(vRadius, newPos.x(), width() - vRadius));
        newPos.setY(qBound(vRadius, newPos.y(), height() - vRadius));

        vertexPositions[draggedVertex] = newPos;
        update();
    }
    else
    {
        int hovered = vertexAt(event->pos());
        setCursor(hovered != -1 ? Qt::OpenHandCursor : Qt::ArrowCursor);
    }
}

void GraphWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (draggedVertex != -1)
    {
        draggedVertex = -1;
        setCursor(Qt::ArrowCursor);
    }
}

void GraphWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), QColor(30, 30, 40));

    if (numVertices <= 0)
    {
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "Граф не загружен.\nЗагрузите файл.");
        return;
    }

    double vRadius = vertexRadius();

    QPen edgePen(QColor(150, 150, 180), 2);
    painter.setPen(edgePen);

    auto isHighlightedEdge = [&](int u, int v) -> bool
    {
        for (int i = 0; i + 1 < highlightedPath.size(); ++i)
        {
            int a = highlightedPath[i], b = highlightedPath[i + 1];
            if ((a == u && b == v) || (a == v && b == u))
                return true;
        }
        return false;
    };

    for (const auto &edge : edges)
    {
        int u = edge.first - 1;
        int v = edge.second - 1;
        if (u < 0 || u >= numVertices || v < 0 || v >= numVertices) continue;

        QPointF p1 = vertexPositions[u];
        QPointF p2 = vertexPositions[v];

        if (isHighlightedEdge(u + 1, v + 1))
        {
            QPen hlPen(QColor(0, 220, 80), 4);
            painter.setPen(hlPen);
        }
        else
        {
            painter.setPen(edgePen);
        }
        painter.drawLine(p1, p2);

        if (!isHighlightedEdge(u + 1, v + 1))
        {
            double weight = edgeWeight(u, v);
            QPointF mid = (p1 + p2) / 2.0;
            painter.setPen(QColor(200, 200, 200));
            QFont smallFont("Arial", 8);
            painter.setFont(smallFont);
            painter.drawText(mid, QString::number(qRound(weight)));
        }
    }

    for (int i = 0; i < numVertices; ++i)
    {
        QPointF pos = vertexPositions[i];
        QRectF circleRect(pos.x() - vRadius, pos.y() - vRadius, vRadius * 2, vRadius * 2);

        bool inPath = highlightedPath.contains(i + 1);

        QColor fillColor = inPath ? QColor(0, 200, 60) : QColor(60, 80, 160);
        painter.setPen(QPen(Qt::white, 2));
        painter.setBrush(fillColor);
        painter.drawEllipse(circleRect);

        painter.setPen(Qt::white);
        int fontSize = qMax(8, static_cast<int>(vRadius * 0.9));
        QFont font("Arial", fontSize, QFont::Bold);
        painter.setFont(font);
        painter.drawText(circleRect, Qt::AlignCenter, QString::number(i + 1));
    }

    if (carMoving || currentSegmentIndex > 0)
    {
        drawCar(painter, carPosition, carAngle);
    }
}
