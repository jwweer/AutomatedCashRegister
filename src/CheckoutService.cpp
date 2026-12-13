#include "CheckoutService.h"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace Store {

static std::string currentDateTime() {
    const std::time_t now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::ostringstream out;
    out << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

Receipt CheckoutService::checkout(Cart& cart, std::vector<Product>& products,
                                  int discountPercent,
                                  const PaymentMethod& payment,
                                  int cashGivenCents) const {
    if (cart.empty())
        throw std::runtime_error("Корзина пуста");
    if (discountPercent < 0 || discountPercent > 100)
        throw std::invalid_argument("Скидка должна быть от 0 до 100");

    Receipt receipt;
    receipt.discountPercent = discountPercent;

    const std::map<int, int>& cartItems = cart.items();
    std::map<int, int>::const_iterator item = cartItems.begin();
    for (; item != cartItems.end(); ++item) {
        std::vector<Product>::iterator it = products.begin();
        for (; it != products.end(); ++it) {
            if (it->id() == item->first) break;
        }
        if (it == products.end())
            throw std::runtime_error("Товар не найден");
        if (item->second > it->stock())
            throw std::runtime_error("Недостаточно товара на складе");

        ReceiptLine line;
        line.name = it->name();
        line.quantity = item->second;
        line.unitPriceCents = it->priceCents();

        const long long lineTotal =
            static_cast<long long>(it->priceCents()) * item->second;
        if (lineTotal > 2147483647LL ||
            static_cast<long long>(receipt.subtotalCents) + lineTotal > 2147483647LL)
            throw std::overflow_error("Сумма чека слишком велика");

        line.lineTotalCents = static_cast<int>(lineTotal);
        receipt.subtotalCents += line.lineTotalCents;
        receipt.lines.push_back(line);
    }

    receipt.discountCents = static_cast<int>(
        static_cast<long long>(receipt.subtotalCents) * discountPercent / 100);
    receipt.totalCents = receipt.subtotalCents - receipt.discountCents;

    if (!payment.pay(receipt.totalCents, cashGivenCents))
        throw std::runtime_error("Оплата не прошла");

    receipt.paymentName = payment.name();
    receipt.changeCents = payment.changeCents(receipt.totalCents, cashGivenCents);
    receipt.dateTime = currentDateTime();

    item = cartItems.begin();
    for (; item != cartItems.end(); ++item) {
        std::vector<Product>::iterator it = products.begin();
        for (; it != products.end(); ++it) {
            if (it->id() == item->first) break;
        }
        it->reduceStock(item->second);
    }
    cart.clear();
    return receipt;
}

std::string formatMoney(int cents) {
    std::ostringstream out;
    out << cents / 100 << '.'
        << std::setw(2) << std::setfill('0') << cents % 100;
    return out.str();
}

std::string receiptToText(const Receipt& receipt) {
    std::ostringstream out;
    out << "ЧЕК\n" << receipt.dateTime << "\n";
    out << "--------------------------------\n";
    for (std::size_t i = 0; i < receipt.lines.size(); ++i) {
        const ReceiptLine& line = receipt.lines[i];
        out << line.name << " x" << line.quantity << "  "
            << formatMoney(line.lineTotalCents) << "\n";
    }
    out << "--------------------------------\n";
    out << "Подытог: " << formatMoney(receipt.subtotalCents) << "\n";
    out << "Скидка (" << receipt.discountPercent << "%): -"
        << formatMoney(receipt.discountCents) << "\n";
    out << "ИТОГО: " << formatMoney(receipt.totalCents) << "\n";
    out << "Оплата: " << receipt.paymentName << "\n";
    out << "Сдача: " << formatMoney(receipt.changeCents) << "\n";
    return out.str();
}

}