#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>

using namespace Store;

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Автоматизированная касса");
    resize(900, 650);

    products_.push_back(Product(1, "Хлеб",   8500, 30));
    products_.push_back(Product(2, "Молоко", 11200, 25));
    products_.push_back(Product(3, "Яблоки", 15900, 40));
    products_.push_back(Product(4, "Кофе",   45900, 12));
    products_.push_back(Product(5, "Сыр",    32900, 15));

    QWidget* central = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(central);

    QVBoxLayout* leftLayout = new QVBoxLayout();
    productsTable_ = new QTableWidget(0, 4, this);
    productsTable_->setHorizontalHeaderLabels({"ID", "Название", "Цена", "Остаток"});
    productsTable_->horizontalHeader()->setStretchLastSection(true);
    productsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    productsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    leftLayout->addWidget(new QLabel("Каталог товаров"));
    leftLayout->addWidget(productsTable_);

    QHBoxLayout* addLayout = new QHBoxLayout();
    quantityEdit_ = new QLineEdit(this);
    quantityEdit_->setPlaceholderText("Кол-во");
    quantityEdit_->setFixedWidth(80);
    QPushButton* addBtn = new QPushButton("Добавить в корзину", this);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAddToCart);
    addLayout->addWidget(quantityEdit_);
    addLayout->addWidget(addBtn);
    leftLayout->addLayout(addLayout);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    cartTable_ = new QTableWidget(0, 3, this);
    cartTable_->setHorizontalHeaderLabels({"Товар", "Кол-во", "Сумма"});
    cartTable_->horizontalHeader()->setStretchLastSection(true);
    cartTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    cartTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    rightLayout->addWidget(new QLabel("Корзина"));
    rightLayout->addWidget(cartTable_);

    QPushButton* removeBtn = new QPushButton("Удалить из корзины", this);
    connect(removeBtn, &QPushButton::clicked, this, &MainWindow::onRemoveFromCart);
    rightLayout->addWidget(removeBtn);

    subtotalLabel_ = new QLabel("Подытог: 0.00", this);
    totalLabel_ = new QLabel("ИТОГО: 0.00", this);
    rightLayout->addWidget(subtotalLabel_);
    rightLayout->addWidget(totalLabel_);

    QHBoxLayout* discountLayout = new QHBoxLayout();
    discountLayout->addWidget(new QLabel("Скидка, %:"));
    discountEdit_ = new QLineEdit(this);
    discountEdit_->setPlaceholderText("0");
    discountEdit_->setFixedWidth(50);
    discountLayout->addWidget(discountEdit_);
    discountLayout->addStretch();
    rightLayout->addLayout(discountLayout);

    QHBoxLayout* paymentLayout = new QHBoxLayout();
    paymentLayout->addWidget(new QLabel("Оплата:"));
    paymentCombo_ = new QComboBox(this);
    paymentCombo_->addItems({"Наличные", "Карта"});
    paymentLayout->addWidget(paymentCombo_);
    paymentLayout->addWidget(new QLabel("Наличные, коп:"));
    cashEdit_ = new QLineEdit(this);
    cashEdit_->setPlaceholderText("0");
    cashEdit_->setFixedWidth(100);
    paymentLayout->addWidget(cashEdit_);
    rightLayout->addLayout(paymentLayout);

    QPushButton* checkoutBtn = new QPushButton("Оформить покупку", this);
    connect(checkoutBtn, &QPushButton::clicked, this, &MainWindow::onCheckout);
    rightLayout->addWidget(checkoutBtn);

    receiptView_ = new QTextEdit(this);
    receiptView_->setReadOnly(true);
    receiptView_->setPlaceholderText("Чек появится здесь...");
    rightLayout->addWidget(new QLabel("Чек"));
    rightLayout->addWidget(receiptView_);

    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addLayout(rightLayout, 1);
    setCentralWidget(central);

    refreshProducts();
    refreshCart();
}

void MainWindow::refreshProducts() {
    productsTable_->setRowCount(static_cast<int>(products_.size()));
    for (int i = 0; i < static_cast<int>(products_.size()); ++i) {
        const Product& p = products_[i];
        productsTable_->setItem(i, 0, new QTableWidgetItem(QString::number(p.id())));
        productsTable_->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(p.name())));
        productsTable_->setItem(i, 2, new QTableWidgetItem(QString::number(p.priceCents() / 100.0, 'f', 2)));
        productsTable_->setItem(i, 3, new QTableWidgetItem(QString::number(p.stock())));
    }
}

void MainWindow::refreshCart() {
    cartTable_->setRowCount(0);
    const std::map<int, int>& items = cart_.items();
    std::map<int, int>::const_iterator it = items.begin();
    for (; it != items.end(); ++it) {
        const Product* p = nullptr;
        for (std::size_t i = 0; i < products_.size(); ++i) {
            if (products_[i].id() == it->first) { p = &products_[i]; break; }
        }
        if (p == nullptr) continue;

        const int row = cartTable_->rowCount();
        cartTable_->insertRow(row);
        cartTable_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(p->name())));
        cartTable_->setItem(row, 1, new QTableWidgetItem(QString::number(it->second)));
        cartTable_->setItem(row, 2, new QTableWidgetItem(QString::number(p->priceCents() * it->second / 100.0, 'f', 2)));
    }

    const int sub = cart_.subtotalCents(products_);
    subtotalLabel_->setText(QString("Подытог: %1").arg(QString::number(sub / 100.0, 'f', 2)));

    bool ok = false;
    const int d = discountEdit_->text().toInt(&ok);
    const int discount = ok ? d : 0;
    const int total = sub - sub * discount / 100;
    totalLabel_->setText(QString("ИТОГО: %1").arg(QString::number(total / 100.0, 'f', 2)));
}

void MainWindow::onAddToCart() {
    const int row = productsTable_->currentRow();
    if (row < 0 || row >= static_cast<int>(products_.size())) {
        QMessageBox::warning(this, "Ошибка", "Выберите товар в каталоге.");
        return;
    }
    bool ok = false;
    const int qty = quantityEdit_->text().toInt(&ok);
    if (!ok || qty <= 0) {
        QMessageBox::warning(this, "Ошибка", "Введите корректное количество.");
        return;
    }
    try {
        cart_.add(products_[row], qty);
        refreshCart();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка", QString::fromUtf8(e.what()));
    }
}

void MainWindow::onRemoveFromCart() {
    const int row = cartTable_->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Ошибка", "Выберите строку в корзине.");
        return;
    }
    const std::map<int, int>& items = cart_.items();
    if (row >= static_cast<int>(items.size())) return;

    std::map<int, int>::const_iterator it = items.begin();
    std::advance(it, row);
    cart_.remove(it->first);
    refreshCart();
}

void MainWindow::onCheckout() {
    if (cart_.empty()) {
        QMessageBox::warning(this, "Ошибка", "Корзина пуста.");
        return;
    }
    bool ok = false;
    const int discount = discountEdit_->text().toInt(&ok);
    const int d = ok ? discount : 0;

    CashPayment cash;
    CardPayment card;
   const PaymentMethod* method = (paymentCombo_->currentIndex() == 0)
    ? static_cast<const PaymentMethod*>(&cash)
    : static_cast<const PaymentMethod*>(&card);
    int cashGiven = 0;
    if (paymentCombo_->currentIndex() == 0) {
        cashGiven = cashEdit_->text().toInt(&ok);
        if (!ok) cashGiven = 0;
    }

    try {
        Receipt r = checkoutService_.checkout(cart_, products_, d, *method, cashGiven);
        receiptView_->setPlainText(QString::fromStdString(receiptToText(r)));
        refreshCart();
        refreshProducts();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка оплаты", QString::fromUtf8(e.what()));
    }
}