#include "DataStorage.h"
#include <fstream>
#include <iomanip>
#include <string>
#include <utility>

namespace Store {

DataStorage::DataStorage(std::string fileName) : fileName_(std::move(fileName)) {}

bool DataStorage::load(std::vector<Product>& products,
                       std::vector<Receipt>& receipts) const {
    std::ifstream in(fileName_);
    if (!in) return false;

    std::string tag;
    int productCount = 0;
    if (!(in >> tag >> productCount) || tag != "PRODUCTS" || productCount < 0)
        return false;

    std::vector<Product> loadedProducts;
    for (int i = 0; i < productCount; ++i) {
        int id = 0;
        int price = 0;
        int stock = 0;
        std::string name;
        if (!(in >> id >> std::quoted(name) >> price >> stock)) return false;
        try {
            loadedProducts.push_back(Product(id, name, price, stock));
        } catch (...) {
            return false;
        }
    }

    int receiptCount = 0;
    if (!(in >> tag >> receiptCount) || tag != "RECEIPTS" || receiptCount < 0)
        return false;

    std::vector<Receipt> loadedReceipts;
    for (int i = 0; i < receiptCount; ++i) {
        Receipt r;
        int lineCount = 0;
        if (!(in >> r.subtotalCents >> r.discountPercent >> r.discountCents
                 >> r.totalCents >> std::quoted(r.paymentName)
                 >> r.changeCents >> std::quoted(r.dateTime) >> lineCount))
            return false;
        if (lineCount < 0) return false;
        for (int j = 0; j < lineCount; ++j) {
            ReceiptLine line;
            if (!(in >> std::quoted(line.name) >> line.quantity
                     >> line.unitPriceCents >> line.lineTotalCents))
                return false;
            r.lines.push_back(line);
        }
        loadedReceipts.push_back(r);
    }

    products = std::move(loadedProducts);
    receipts = std::move(loadedReceipts);
    return true;
}

bool DataStorage::save(const std::vector<Product>& products,
                       const std::vector<Receipt>& receipts) const {
    std::ofstream out(fileName_, std::ios::trunc);
    if (!out) return false;

    out << "PRODUCTS " << products.size() << "\n";
    for (std::size_t i = 0; i < products.size(); ++i) {
        const Product& p = products[i];
        out << p.id() << ' ' << std::quoted(p.name()) << ' '
            << p.priceCents() << ' ' << p.stock() << "\n";
    }

    out << "RECEIPTS " << receipts.size() << "\n";
    for (std::size_t i = 0; i < receipts.size(); ++i) {
        const Receipt& r = receipts[i];
        out << r.subtotalCents << ' ' << r.discountPercent << ' '
            << r.discountCents << ' ' << r.totalCents << ' '
            << std::quoted(r.paymentName) << ' ' << r.changeCents << ' '
            << std::quoted(r.dateTime) << ' ' << r.lines.size() << "\n";
        for (std::size_t j = 0; j < r.lines.size(); ++j) {
            const ReceiptLine& line = r.lines[j];
            out << std::quoted(line.name) << ' ' << line.quantity << ' '
                << line.unitPriceCents << ' ' << line.lineTotalCents << "\n";
        }
    }
    return static_cast<bool>(out);
}

}