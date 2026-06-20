#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_AddToCartButton_clicked()
{
    QString itemName = ui->dishComboBox->currentText();
    double itemPrice = 0.0;

    if (itemName == "Momo") {
        itemPrice = 120;
    } else if (itemName == "Pizza") {
        itemPrice = 790;
    } else if (itemName == "Pasta") {
        itemPrice = 620;
    }

    int qty = ui->qtySpinBox->value();
    double lineTotal = itemPrice * qty;

    QString line = QString("%1 x%2 - Rs%3")
                       .arg(itemName)
                       .arg(qty)
                       .arg(lineTotal, 0, 'f', 0);

    ui->cartlistWidget->addItem(line);

    cartTotal += lineTotal;
    ui->totalLabel->setText(QString("Total: Rsr%1").arg(cartTotal, 0, 'f', 0));
}


void MainWindow::on_Deductbuttion_clicked()
{
    int row = ui->cartlistWidget->currentRow();

    if (row < 0) {
        QMessageBox::information(this, "No selection", "Please select an item to remove.");
        return;
    }

    delete ui->cartlistWidget->takeItem(row);

    // Recalculate total from what's left in the list
    cartTotal = 0.0;
    for (int i = 0; i < ui->cartlistWidget->count(); ++i) {
        QString text = ui->cartlistWidget->item(i)->text();
        QStringList parts = text.split("Rs");
        if (parts.size() == 2) {
            cartTotal += parts[1].toDouble();
        }
    }

    ui->totalLabel->setText(QString("Total: Rs%1").arg(cartTotal, 0, 'f', 0));
}


void MainWindow::on_checkoutButton_clicked()
{
    if (ui->cartlistWidget->count() == 0) {
        QMessageBox::information(this, "Empty cart", "Cart is empty, nothing to checkout.");
        return;
    }

    QMessageBox::information(this, "Order placed",
                             QString("Order total: Rs%1\nThank you!").arg(cartTotal, 0, 'f', 0));

    ui->cartlistWidget->clear();
    cartTotal = 0.0;
    ui->totalLabel->setText("Total: Rs0");
}

