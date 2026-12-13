#pragma once
#include <string>

namespace Store {

/**
 * @brief Абстрактный способ оплаты (паттерн Strategy).
 *
 * Наследники реализуют pay(), name(), changeCents().
 * CheckoutService работает с этим интерфейсом и не зависит
 * от конкретного способа оплаты.
 */
class PaymentMethod {
public:
    virtual ~PaymentMethod() = default;

    /**
     * @brief Проверить и провести оплату.
     * @param totalCents Итог к оплате.
     * @param cashGivenCents Получено наличных (для карты игнорируется).
     * @return true, если оплата принята.
     */
    virtual bool pay(int totalCents, int cashGivenCents) const = 0;

    /** @brief Название способа оплаты для чека. */
    virtual std::string name() const = 0;

    /**
     * @brief Сдача. Предполагается, что pay() уже вернул true.
     */
    virtual int changeCents(int totalCents, int cashGivenCents) const = 0;
};

/**
 * @brief Наличные: нужно достаточно денег, возвращает сдачу.
 */
class CashPayment : public PaymentMethod {
public:
    bool pay(int totalCents, int cashGivenCents) const override;
    std::string name() const override;
    int changeCents(int totalCents, int cashGivenCents) const override;
};

/**
 * @brief Карта: имитация, принимается для неотрицательной суммы.
 */
class CardPayment : public PaymentMethod {
public:
    bool pay(int totalCents, int cashGivenCents) const override;
    std::string name() const override;
    int changeCents(int totalCents, int cashGivenCents) const override;
};

/**
 * @brief Смешанная оплата: часть картой, остальное наличными.
 */
class MixedPayment : public PaymentMethod {
public:
    /**
     * @param cardPartCents Сумма по карте, >= 0.
     * @throws std::invalid_argument Если cardPartCents < 0.
     */
    explicit MixedPayment(int cardPartCents);

    bool pay(int totalCents, int cashGivenCents) const override;
    std::string name() const override;
    int changeCents(int totalCents, int cashGivenCents) const override;

private:
    int cardPartCents_;
};

}