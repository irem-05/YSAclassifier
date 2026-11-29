#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMouseEvent>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QGraphicsItem>
#include <QGraphicsLineItem>
#include <QPen>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("points.db");

    if (!db.open())
    {
        qDebug() << "Database error:" << db.lastError().text();
    }
    else
    {
        QSqlQuery query;
        query.exec(
            "CREATE TABLE IF NOT EXISTS points ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "x1 REAL,"
            "x2 REAL,"
            "label INTEGER)"
            );
    }

    QGraphicsScene *scene = new QGraphicsScene(this);

    scene->setSceneRect(-400, -300, 800, 600);

    scene->addLine(-400, 0, 400, 0);   // X ekseni
    scene->addLine(0, -300, 0, 300);   // Y ekseni

    ui->graphicsView->setScene(scene);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->graphicsView->viewport()->installEventFilter(this);
}
int MainWindow::activation(double net)
{
    if (net >= 0)
        return 1;
    else
        return 0;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->graphicsView->viewport() &&
        event->type() == QEvent::MouseButtonPress)
    {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent *>(event);

        if (mouseEvent->button() == Qt::LeftButton)
        {
            QPointF scenePos =
                ui->graphicsView->mapToScene(mouseEvent->pos());

            QGraphicsScene *scene = ui->graphicsView->scene();
            int label = 0;

            if (ui->radioButton->isChecked())
                label = 1;
            else if (ui->radioButton_2->isChecked())
                label = 2;

            points.append({scenePos.x(), scenePos.y(), label});
            QSqlQuery query;
            query.prepare("INSERT INTO points (x1, x2, label) VALUES (:x1, :x2, :label)");

            query.bindValue(":x1", scenePos.x());
            query.bindValue(":x2", scenePos.y());
            query.bindValue(":label", label);

            query.exec();

            qDebug() << "X1:" << scenePos.x()
                     << "X2:" << scenePos.y()
                     << "Class:" << label;

            if (ui->radioButton->isChecked())
            {
                scene->addEllipse(
                    scenePos.x() - 5,
                    scenePos.y() - 5,
                    10,
                    10,
                    QPen(Qt::red),
                    QBrush(Qt::red)
                    );
            }
            else if (ui->radioButton_2->isChecked())
            {
                scene->addEllipse(
                    scenePos.x() - 5,
                    scenePos.y() - 5,
                    10,
                    10,
                    QPen(Qt::blue),
                    QBrush(Qt::blue)
                    );
            }

            return true;
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_pushButton_2_clicked()
{   for (int epoch = 0; epoch < 1000; epoch++)
    {
        for (const DataPoint &point : points)
        {
            // Girdileri normalize et
            double x = point.x1 / 400.0;
            double y = point.x2 / 300.0;

            // Hedef sınıf
            double target = (point.label == 1) ? 1.0 : 0.0;

            // Net girdi
            double net = w1 * x + w2 * y + b;

            // Sigmoid aktivasyon fonksiyonu
            double output = 1.0 / (1.0 + std::exp(-net));

            // Delta Rule: hata ve sigmoid türevi
            double error = target - output;
            double delta = error * output * (1.0 - output);

            // Ağırlıkları ve bias değerini güncelle
            w1 += learningRate * delta * x;
            w2 += learningRate * delta * y;
            b  += learningRate * delta;
        }
    }
    double loss = 0.0;
    int correct = 0;
    if(points.isEmpty())
        return;
    for (const DataPoint &point : points)
    {
        double x = point.x1 / 400.0;
        double y = point.x2 / 300.0;
        double target = (point.label == 1) ? 1.0 : 0.0;

        double net = w1 * x + w2 * y + b;
        double output = 1.0 / (1.0 + std::exp(-net));

        double epsilon = 1e-12;

        loss += -(target * std::log(output + epsilon)
                  + (1.0 - target) * std::log(1.0 - output + epsilon));

        int predicted = (output >= 0.5) ? 1 : 0;

        if (predicted == static_cast<int>(target))
            correct++;
    }

    loss /= points.size();
    double accuracy = 100.0 * correct / points.size();
    ui->labelEpochValue->setText("Epoch: 1000");

    ui->labelLossValue->setText(
        QString("Loss: %1").arg(loss, 0, 'f', 4));

    ui->labelAccuracyValue->setText(
        QString("Accuracy: %1%").arg(accuracy, 0, 'f', 1));

    ui->labelW1Value->setText(
        QString("w1: %1").arg(w1, 0, 'f', 4));

    ui->labelW2Value->setText(
        QString("w2: %1").arg(w2, 0, 'f', 4));

    ui->labelBiasValue->setText(
        QString("Bias: %1").arg(b, 0, 'f', 4));

    qDebug() << "w1:" << w1
             << "w2:" << w2
             << "b:" << b;


    QGraphicsScene *scene = ui->graphicsView->scene();

    // Önce eski karar doğrusunu sil
    for (QGraphicsItem *item : scene->items())
    {
        if (item->data(0).toString() == "decisionBoundary")
        {
            scene->removeItem(item);
            delete item;
        }
    }

    // Yeni karar doğrusunu çiz
    if (w2 != 0)
    {
        double x1 = -400;
        double x2 = 400;

        double y1 = -300.0 * (w1 * (x1 / 400.0) + b) / w2;
        double y2 = -300.0 * (w1 * (x2 / 400.0) + b) / w2;

        QGraphicsLineItem *line =
            scene->addLine(x1, y1, x2, y2, QPen(Qt::black, 2));

        line->setData(0, "decisionBoundary");
    }
    else if (w1 != 0)
    {
        // w2 sıfırsa karar doğrusu dikey olabilir
        double x = -b / w1;

        QGraphicsLineItem *line =
            scene->addLine(x, -300, x, 300, QPen(Qt::black, 2));

        line->setData(0, "decisionBoundary");
    }
}


void MainWindow::on_pushButton_clicked()
{
    points.clear();

    ui->graphicsView->scene()->clear();

    QGraphicsScene *scene = ui->graphicsView->scene();

    scene->setSceneRect(-400, -300, 800, 600);

    scene->addLine(-400, 0, 400, 0);
    scene->addLine(0, -300, 0, 300);

    QSqlQuery query;
    query.exec("DELETE FROM points");
}

