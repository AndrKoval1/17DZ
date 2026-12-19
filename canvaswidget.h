#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QPoint>
#include <QColor>
#include <QMouseEvent>
#include <QPaintEvent>
#include <QResizeEvent>

class CanvasWidget : public QWidget
{
    Q_OBJECT
public:
    enum PenStyle {
        Line,
        Circles,
        Squares
    };

    explicit CanvasWidget(QWidget *parent = nullptr);

    void setPenStyle(PenStyle style);
    void clearCanvas();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void drawTo(const QPoint &endPoint);
    void changeColor();

    QPixmap canvas;       // Буфер изображения
    QPoint lastPoint;     // Предыдущая координата мыши
    QColor currentColor;  // Текущий цвет пера
    PenStyle currentStyle;// Текущий стиль пера
    bool isDrawing;       // Флаг зажатой левой кнопки
    int penSize;          // Толщина/размер фигуры
};

#endif // CANVASWIDGET_H