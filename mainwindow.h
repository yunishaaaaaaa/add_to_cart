#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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

private slots:
    void on_AddToCartButton_clicked();

    void on_Deductbuttion_clicked();

    void on_checkoutButton_clicked();

private:
    Ui::MainWindow *ui;
    double cartTotal = 0.0;
};
#endif // MAINWINDOW_H
