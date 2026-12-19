#include "canvaswidget.h"
#include <QPainter>
#include <QRandomGenerator>

CanvasWidget::CanvasWidget(QWidget *parent)
    : QWidget(parent),
    currentColor(Qt::black),
    currentStyle(Line), // По умолчанию — линия
    isDrawing(false),
    penSize(8)
{
    setAttribute(Qt::WA_StaticContents);
    canvas = QPixmap(800, 600);
    canvas.fill(Qt::white);
}

void CanvasWidget::setPenStyle(PenStyle style)
{
    currentStyle = style;
}

void CanvasWidget::clearCanvas()
{
    canvas.fill(Qt::white);
    update();
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    QRect dirtyRect = event->rect();
    painter.drawPixmap(dirtyRect, canvas, dirtyRect);
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    // 1) Начало рисования при нажатии левой кнопки мыши
    if (event->button() == Qt::LeftButton) {
        lastPoint = event->pos();
        isDrawing = true;
        drawTo(event->pos()); // Ставим точку/фигуру сразу при клике
    }
    // 2) Смена цвета при щелчке правой кнопкой мыши
    else if (event->button() == Qt::RightButton) {
        changeColor();
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    // Рисуем только если зажата левая кнопка
    if ((event->buttons() & Qt::LeftButton) && isDrawing) {
        drawTo(event->pos());
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isDrawing) {
        drawTo(event->pos());
        isDrawing = false;
    }
}

void CanvasWidget::resizeEvent(QResizeEvent *event)
{
    // Сохраняем рисунок при увеличении окна
    if (width() > canvas.width() || height() > canvas.height()) {
        int newWidth = qMax(width() + 128, canvas.width());
        int newHeight = qMax(height() + 128, canvas.height());
        QPixmap newCanvas(newWidth, newHeight);
        newCanvas.fill(Qt::white);
        QPainter painter(&newCanvas);
        painter.drawPixmap(QPoint(0, 0), canvas);
        canvas = newCanvas;
    }
    QWidget::resizeEvent(event);
}

void CanvasWidget::drawTo(const QPoint &endPoint)
{
    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 3) Выбор стиля пера
    switch (currentStyle) {
    case Line: {
        QPen pen(currentColor, penSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        painter.setPen(pen);
        painter.drawLine(lastPoint, endPoint);
        break;
    }
    case Circles: {
        painter.setPen(Qt::NoPen);
        painter.setBrush(currentColor);
        painter.drawEllipse(endPoint, penSize, penSize);
        break;
    }
    case Squares: {
        painter.setPen(Qt::NoPen);
        painter.setBrush(currentColor);
        QRect rect(endPoint.x() - penSize, endPoint.y() - penSize, penSize * 2, penSize * 2);
        painter.drawRect(rect);
        break;
    }
    }

    lastPoint = endPoint;
    update(); // Обновляем экран
}

void CanvasWidget::changeColor()
{
    // Генерируем случайный яркий цвет
    int r = QRandomGenerator::global()->bounded(256);
    int g = QRandomGenerator::global()->bounded(256);
    int b = QRandomGenerator::global()->bounded(256);
    currentColor = QColor(r, g, b);
}
