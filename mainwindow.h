#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QEvent>
#include <QVector>
#include <QSqlDatabase>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

struct DataPoint
    {
        double x1;
        double x2;
        int label;
    };

QVector<DataPoint> points;

private slots:
    void on_pushButton_2_clicked();

    void on_pushButton_clicked();

private:
    QSqlDatabase db;
    Ui::MainWindow *ui;
    double w1 = 0.0;
    double w2 = 0.0;
    double b = 0.0;
    double learningRate = 0.1;

    int activation(double net);

};
#endif // MAINWINDOW_H
