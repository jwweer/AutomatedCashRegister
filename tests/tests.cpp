#include "Product.h"
#include "Cart.h"
#include "CheckoutService.h"
#include "PaymentMethod.h"
#include "DataStorage.h"
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace Store;

static int passed = 0;
static int failed = 0;

#define CHECK(name, expression) do { \
    if (expression) { ++passed; std::cout << "[OK]   " << name << '\n'; } \
    else { ++failed; std::cout << "[FAIL] " << name << '\n'; } \
} while (false)

int main() {
    Product bread(1, "Хлеб", 10000, 10);
    Product milk(2, "Молоко", 20000, 5);
    std::vector<Product> products;
    products.push_back(bread);
    products.push_back(milk);

    Cart cart;
    cart.add(products[0], 2);
    CHECK("корзина добавляет товар", cart.quantity(1) == 2);
    CHECK("подытог корзины", cart.subtotalCents(products) == 20000);
    cart.add(products[0], 1);
    CHECK("корзина объединяет одинаковый товар", cart.quantity(1) == 3);
    cart.remove(1);
    CHECK("корзина удаляет товар", cart.quantity(1) == 0);

    bool invalidQuantity = false;
    try { cart.add(products[0], 0); }
    catch (const std::invalid_argument&) { invalidQuantity = true; }
    CHECK("корзина отклоняет нулевое количество", invalidQuantity);

    bool outOfStock = false;
    try { cart.add(products[1], 6); }
    catch (const std::runtime_error&) { outOfStock = true; }
    CHECK("корзина отклоняет количество больше остатка", outOfStock);

    CashPayment cash;
    CHECK("наличные принимают достаточную сумму", cash.pay(1000, 1200));
    CHECK("наличные отклоняют недостаточную сумму", !cash.pay(1000, 900));
    CHECK("наличные считают сдачу", cash.changeCents(1000, 1200) == 200);

    CardPayment card;
    CHECK("карта принимает оплату", card.pay(1000, 0));
    CHECK("нулевой итог можно оплатить", card.pay(0, 0));

    MixedPayment mixed(400);
    CHECK("смешанная принимает корректные части", mixed.pay(1000, 600));
    CHECK("смешанная отклоняет нехватку наличных", !mixed.pay(1000, 500));
    CHECK("смешанная: сдача при точной сумме", mixed.changeCents(1000, 600) == 0);
    CHECK("смешанная: сдача при избытке наличных", mixed.changeCents(1000, 800) == 200);

    MixedPayment over(1500);
    CHECK("смешанная отклоняет часть по карте больше итога", !over.pay(1000, 0));
    CHECK("смешанная: защита сдачи", over.changeCents(1000, 0) == 0);

    CheckoutService checkout;
    Cart sale;
    sale.add(products[0], 2);
    Receipt receipt = checkout.checkout(sale, products, 10, cash, 20000);
    CHECK("подытог чека", receipt.subtotalCents == 20000);
    CHECK("скидка в чеке", receipt.discountCents == 2000);
    CHECK("итог чека", receipt.totalCents == 18000);
    CHECK("сдача в чеке", receipt.changeCents == 2000);
    CHECK("остаток уменьшился после продажи", products[0].stock() == 8);
    CHECK("корзина очищена после продажи", sale.empty());

    Cart failedSale;
    failedSale.add(products[0], 1);
    bool paymentRejected = false;
    try { checkout.checkout(failedSale, products, 0, cash, 0); }
    catch (const std::runtime_error&) { paymentRejected = true; }
    CHECK("неуспешная оплата отклонена", paymentRejected);
    CHECK("неуспешная оплата сохраняет корзину", !failedSale.empty());
    CHECK("неуспешная оплата сохраняет остаток", products[0].stock() == 8);

    bool emptyRejected = false;
    try { checkout.checkout(sale, products, 0, cash, 0); }
    catch (const std::runtime_error&) { emptyRejected = true; }
    CHECK("пустая корзина отклонена", emptyRejected);

    bool invalidDiscount = false;
    try { checkout.checkout(failedSale, products, 150, cash, 20000); }
    catch (const std::invalid_argument&) { invalidDiscount = true; }
    CHECK("некорректная скидка отклонена", invalidDiscount);

    const std::string fileName = "cashier_test_data.dat";
    DataStorage storage(fileName);
    std::vector<Receipt> receipts;
    receipts.push_back(receipt);
    CHECK("хранилище сохраняет данные", storage.save(products, receipts));

    std::vector<Product> loadedProducts;
    std::vector<Receipt> loadedReceipts;
    CHECK("хранилище загружает данные", storage.load(loadedProducts, loadedReceipts));
    CHECK("хранилище восстанавливает товары",
          loadedProducts.size() == 2 &&
          loadedProducts[0].name() == "Хлеб" &&
          loadedProducts[0].stock() == 8);
    CHECK("хранилище восстанавливает чек",
          loadedReceipts.size() == 1 &&
          loadedReceipts[0].totalCents == 18000);

    std::remove(fileName.c_str());

    std::cout << "\nПройдено: " << passed << ", ошибок: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}