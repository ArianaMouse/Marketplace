#include "Electronics.h"

Electronics::Electronics(const std::string& article, const std::string& name,
    const std::string& model, const std::string& manufacturer,
    double price, int quantity)
    : Product(article, price, quantity)
    , m_name(name)
    , m_model(model)
    , m_manufacturer(manufacturer) {
}

std::string Electronics::getCategory() const {
    return "Electronics";
}

void Electronics::print(std::ostream& os) const {
    os << "Артикул: " << m_article
        << ", Наименование: " << m_name
        << ", Модель: " << m_model
        << ", Производитель: " << m_manufacturer
        << ", Цена: " << m_price
        << ", Кол-во: " << m_quantity;
}