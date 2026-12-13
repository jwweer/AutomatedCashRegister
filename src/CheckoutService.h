#pragma once
#include "Cart.h"
#include "PaymentMethod.h"
#include <string>
#include <vector>

namespace Store {

/**
 * @brief Одна строка в чеке.
 */
struct ReceiptLine {
    std::string name;
    int quantity = 0;
    int unitPriceCents = 0;
    int lineTotalCents = 0;
};

/**
 * @brief Сохранённый чек.
 */
struct Receipt {
    std::vector<ReceiptLine> lines;
    int subtotalCents = 0;
    int discountPercent = 0;
    int discountCents = 0;
    int totalCents = 0;
    std::string paymentName;
    int changeCents = 0;
    std::string dateTime;
};

/**
 * @brief Сервис оформления покупки.
 *
 * Проверяет корзину, считает скидку, вызывает оплату,
 * уменьшает остатки и формирует чек.
 * Транзакционный: при ошибке корзина и остатки не меняются.
 */
class CheckoutService {
public:
    /**
     * @brief Оформить покупку.
     * @param cart Корзина; после успеха очищается.
     * @param products Каталог; остатки уменьшаются после успешной оплаты.
     * @param discountPercent Скидка 0..100.
     * @param payment Способ оплаты.
     * @param cashGivenCents Получено наличных (для карты игнорируется).
     * @return Чек.
     * @throws std::runtime_error Если корзина пуста, товара нет,
     *         не хватает остатка или оплата не прошла.
     * @throws std::invalid_argument Если скидка вне 0..100.
     * @throws std::overflow_error Если сумма слишком велика.
     */
    Receipt checkout(Cart& cart, std::vector<Product>& products,
                     int discountPercent, const PaymentMethod& payment,
                     int cashGivenCents) const;
};

/**
 * @brief Отформатировать копейки как "12.34".
 */
std::string formatMoney(int cents);

/**
 * @brief Превратить чек в текст для вывода.
 */
std::string receiptToText(const Receipt& receipt);

}