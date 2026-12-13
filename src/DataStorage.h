#pragma once
#include "CheckoutService.h"
#include <string>
#include <vector>

namespace Store {

/**
 * @brief Сохраняет и загружает товары и чеки в простой текстовый файл.
 *
 * Формат: PRODUCTS N, затем N строк; RECEIPTS M, затем M блоков.
 */
class DataStorage {
public:
    /**
     * @param fileName Путь к файлу данных.
     */
    explicit DataStorage(std::string fileName);

    /**
     * @brief Загрузить товары и чеки.
     * @return false, если файла нет или он повреждён.
     */
    bool load(std::vector<Product>& products,
              std::vector<Receipt>& receipts) const;

    /**
     * @brief Сохранить товары и чеки.
     * @return false при ошибке записи.
     */
    bool save(const std::vector<Product>& products,
              const std::vector<Receipt>& receipts) const;

private:
    std::string fileName_;
};

}