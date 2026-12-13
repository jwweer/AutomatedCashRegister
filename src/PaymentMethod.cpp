#include "PaymentMethod.h"
#include <stdexcept>

namespace Store {

bool CashPayment::pay(int total, int cash) const {
    return total >= 0 && cash >= total;
}

std::string CashPayment::name() const { return "Наличные"; }

int CashPayment::changeCents(int total, int cash) const {
    return cash >= total ? cash - total : 0;
}

bool CardPayment::pay(int total, int) const {
    return total >= 0;
}

std::string CardPayment::name() const { return "Карта (имитация)"; }

int CardPayment::changeCents(int, int) const { return 0; }

MixedPayment::MixedPayment(int cardPartCents) : cardPartCents_(cardPartCents) {
    if (cardPartCents_ < 0)
        throw std::invalid_argument("Часть по карте не может быть отрицательной");
}

bool MixedPayment::pay(int total, int cash) const {
    return total >= 0 && cardPartCents_ <= total &&
           cash >= total - cardPartCents_;
}

std::string MixedPayment::name() const { return "Смешанная"; }

int MixedPayment::changeCents(int total, int cash) const {
    if (cardPartCents_ > total) return 0;
    const int cashPart = total - cardPartCents_;
    return cash >= cashPart ? cash - cashPart : 0;
}

}