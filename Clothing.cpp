#include "Clothing.h"

Clothing::Clothing(const std::string& article, const std::string& name,
    const std::string& size, const std::string& color,
    double price, int quantity)
    : Product(article, price, quantity)
    , m_name(name)
    , m_size(size)
    , m_color(color) {
}

std::string Clothing::getCategory() const {
    return "Clothing";
}

void Clothing::print(std::ostream& os) const {
    os << "Артикул: " << m_article
        << ", Наименование: " << m_name
        << ", Размер: " << m_size
        << ", Цвет: " << m_color
        << ", Цена: " << m_price
        << ", Кол-во: " << m_quantity;
}