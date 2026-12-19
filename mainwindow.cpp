#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Рисование мышью");
    resize(800, 600);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Панель инструментов
    QHBoxLayout *toolLayout = new QHBoxLayout();
    QLabel *label = new QLabel("Стиль пера:", this);
    QComboBox *styleComboBox = new QComboBox(this);
    styleComboBox->addItem("Линия", CanvasWidget::Line);
    styleComboBox->addItem("Кружки", CanvasWidget::Circles);
    styleComboBox->addItem("Квадратики", CanvasWidget::Squares);

    QPushButton *clearBtn = new QPushButton("Очистить холст", this);
    QLabel *hintLabel = new QLabel("ЛКМ — рисовать | ПКМ — сменить цвет", this);

    toolLayout->addWidget(label);
    toolLayout->addWidget(styleComboBox);
    toolLayout->addWidget(clearBtn);
    toolLayout->addStretch();
    toolLayout->addWidget(hintLabel);

    // Холст для рисования
    canvas = new CanvasWidget(this);

    mainLayout->addLayout(toolLayout);
    mainLayout->addWidget(canvas);
    setCentralWidget(centralWidget);

    // Обработка смены стиля пера
    connect(styleComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this, styleComboBox](int index) {
        CanvasWidget::PenStyle style = static_cast<CanvasWidget::PenStyle>(styleComboBox->itemData(index).toInt());
        canvas->setPenStyle(style);
    });

    // Обработка кнопки очистки
    connect(clearBtn, &QPushButton::clicked, canvas, &CanvasWidget::clearCanvas);
}

MainWindow::~MainWindow() {}