#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QTextEdit>
#include <QComboBox>
#include <map>
#include <vector>
#include "Product.h"
#include "Cart.h"
#include "CheckoutService.h"
#include "PaymentMethod.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void onAddToCart();
    void onRemoveFromCart();
    void onCheckout();
    void refreshProducts();
    void refreshCart();

private:
    Store::Cart cart_;
    Store::CheckoutService checkoutService_;
    std::vector<Store::Product> products_;

    QTableWidget* productsTable_;
    QTableWidget* cartTable_;
    QLineEdit* quantityEdit_;
    QComboBox* paymentCombo_;
    QLineEdit* discountEdit_;
    QLineEdit* cashEdit_;
    QLabel* subtotalLabel_;
    QLabel* totalLabel_;
    QTextEdit* receiptView_;
};