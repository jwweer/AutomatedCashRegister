#include "Cart.h"
#include "CheckoutService.h"
#include "DataStorage.h"
#include "PaymentMethod.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

using namespace Store;

int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= minValue && value <= maxValue)
            return value;

        std::cout << "Некорректное значение. Попробуйте снова.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void showProducts(const std::vector<Product>& products) {
    std::cout << "\nКАТАЛОГ ТОВАРОВ\n";
    std::cout << "ID   НАЗВАНИЕ             ЦЕНА       ОСТАТОК\n";
    for (std::size_t i = 0; i < products.size(); ++i) {
        const Product& p = products[i];
        std::cout << p.id() << "    " << p.name();
        const int padding = 20 - static_cast<int>(p.name().size());
        for (int k = 0; k < padding; ++k) std::cout << ' ';
        std::cout << formatMoney(p.priceCents()) << "    "
                  << p.stock() << '\n';
    }
}

void showCart(const Cart& cart, const std::vector<Product>& products) {
    std::cout << "\nКОРЗИНА\n";
    if (cart.empty()) {
        std::cout << "Корзина пуста.\n";
        return;
    }

    const std::map<int, int>& items = cart.items();
    std::map<int, int>::const_iterator item = items.begin();
    for (; item != items.end(); ++item) {
        std::vector<Product>::const_iterator it = products.begin();
        for (; it != products.end(); ++it) {
            if (it->id() == item->first) break;
        }
        if (it != products.end()) {
            std::cout << it->name() << " x" << item->second << " = "
                      << formatMoney(it->priceCents() * item->second) << '\n';
        }
    }
    std::cout << "Подытог: "
              << formatMoney(cart.subtotalCents(products)) << '\n';
}

void showMenu() {
    std::cout << "\n=== АВТОМАТИЗИРОВАННАЯ КАССА ===\n"
              << "1. Показать товары\n"
              << "2. Добавить товар в корзину\n"
              << "3. Удалить товар из корзины\n"
              << "4. Показать корзину\n"
              << "5. Оформить покупку\n"
              << "6. Показать сохранённые чеки\n"
              << "0. Выход\n";
}

int main() {
    std::vector<Product> products;
    std::vector<Receipt> receipts;
    DataStorage storage("store_data.dat");

    if (!storage.load(products, receipts) || products.empty()) {
        products.clear();
        products.push_back(Product(1, "Хлеб",   8500, 30));
        products.push_back(Product(2, "Молоко", 11200, 25));
        products.push_back(Product(3, "Яблоки", 15900, 40));
        products.push_back(Product(4, "Кофе",   45900, 12));
        products.push_back(Product(5, "Сыр",    32900, 15));
        storage.save(products, receipts);
    }

    Cart cart;
    CheckoutService checkoutService;
    bool running = true;

    while (running) {
        showMenu();
        const int choice = readInt("Выбор: ", 0, 6);

        try {
            if (choice == 1) {
                showProducts(products);
            } else if (choice == 2) {
                const int id = readInt("ID товара: ", 1, 1000000);

                std::vector<Product>::iterator it = products.begin();
                for (; it != products.end(); ++it) {
                    if (it->id() == id) break;
                }
                if (it == products.end()) {
                    std::cout << "Товар не найден.\n";
                    continue;
                }
                const int quantity = readInt("Количество: ", 1, 1000000);
                cart.add(*it, quantity);
                std::cout << "Товар добавлен.\n";
            } else if (choice == 3) {
                showCart(cart, products);
                const int id = readInt("ID товара для удаления: ", 1, 1000000);
                cart.remove(id);
                std::cout << "Товар удалён из корзины (если был).\n";
            } else if (choice == 4) {
                showCart(cart, products);
            } else if (choice == 5) {
                if (cart.empty()) {
                    std::cout << "Корзина пуста.\n";
                    continue;
                }

                showCart(cart, products);
                const int discount = readInt("Скидка (0-100%): ", 0, 100);
                const int paymentChoice = readInt(
                    "Оплата: 1 - наличные, 2 - карта, 3 - смешанная: ", 1, 3);

                CashPayment cash;
                CardPayment card;
                std::unique_ptr<PaymentMethod> mixed;
                const PaymentMethod* method = nullptr;
                int cashGiven = 0;

                if (paymentChoice == 1) {
                    method = &cash;
                    cashGiven = readInt("Получено наличных (в копейках): ", 0, 1000000000);
                } else if (paymentChoice == 2) {
                    method = &card;
                } else {
                    const int subtotal = cart.subtotalCents(products);
                    const int estimatedTotal = subtotal - subtotal * discount / 100;
                    const int cardPart = readInt(
                        "Сумма по карте (в копейках): ", 0, estimatedTotal);
                    cashGiven = readInt(
                        "Получено наличных (в копейках): ", 0, 1000000000);
                    mixed.reset(new MixedPayment(cardPart));
                    method = mixed.get();
                }

                Receipt receipt = checkoutService.checkout(
                    cart, products, discount, *method, cashGiven);
                receipts.push_back(receipt);
                storage.save(products, receipts);
                std::cout << "\n" << receiptToText(receipt) << '\n';
            } else if (choice == 6) {
                if (receipts.empty()) {
                    std::cout << "Сохранённых чеков нет.\n";
                } else {
                    for (std::size_t i = 0; i < receipts.size(); ++i) {
                        std::cout << "\nЧек #" << i + 1 << "\n"
                                  << receiptToText(receipts[i]) << '\n';
                    }
                }
            } else {
                storage.save(products, receipts);
                running = false;
            }
        } catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }

    std::cout << "Данные сохранены. До свидания!\n";
    return 0;
}