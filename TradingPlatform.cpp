#include "TradingPlatform.h"
#include "Clothing.h"
#include "Electronics.h"
#include "Book.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <numeric>
#include <cctype>   //isdigit

//Оставляет в строке только цифры, точку и минус (убирает \r, пробелы и т.д.). Для csv.
static std::string trimNumber(const std::string & s) {
    std::string result;
    for (char c : s) {
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' || c == '-') {
            result += c;
        }
    }
    return result;
}

TradingPlatform::TradingPlatform(double discountThreshold, double discountPercent)
    : m_discountThreshold(discountThreshold)
    , m_discountPercent(discountPercent) {
}

double TradingPlatform::calculateTotalCost(const std::vector<std::pair<std::string, int>>& items) const {
    double total = 0.0;
    for (const auto& item : items) {
        std::string article = item.first;
        int quantity = item.second;
        auto it = m_products.find(article);
        if (it != m_products.end()) {
            total += it->second->getPrice() * quantity;
        }
    }
    return total;
}

double TradingPlatform::applyDiscount(double totalCost) const {
    if (totalCost > m_discountThreshold) {
        return totalCost * (1.0 - m_discountPercent / 100.0);
    }
    return totalCost;
}

//Накопление реальной выручки.
void TradingPlatform::addRevenue(const std::vector<std::pair<std::string, int>>& items, double paidAmount) {
    if (items.empty() || paidAmount <= 0) return;

    double totalCost = calculateTotalCost(items);
    if (totalCost <= 0) return;

    //paidAmount распределяем пропорционально стоимости товаров в корзине.
    for (const auto& item : items) {
        std::string article = item.first;
        int quantity = item.second;
        auto it = m_products.find(article);
        if (it != m_products.end()) {
            double itemCost = it->second->getPrice() * quantity;
            double ratio = itemCost / totalCost;
            double revenueForItem = paidAmount * ratio;
            std::string category = it->second->getCategory();
            m_soldRevenueByCategory[category] += revenueForItem;
        }
    }
}

void TradingPlatform::loadProducts(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return;
    }

    std::string line;

    int lineNum = 0;
    while (std::getline(file, line)) {
        lineNum++;

        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string category;
        std::getline(ss, category, ',');

        if (category == "Clothes") {
            std::string art, name, size, color, priceStr, qtyStr;
            std::getline(ss, art, ',');
            std::getline(ss, name, ',');
            std::getline(ss, size, ',');
            std::getline(ss, color, ',');
            std::getline(ss, priceStr, ',');
            std::getline(ss, qtyStr, ',');

            //Очистка от символов \r.
            std::string cleanPrice = trimNumber(priceStr);
            std::string cleanQty = trimNumber(qtyStr);

            try {
                double price = std::stod(cleanPrice);
                int qty = std::stoi(cleanQty);
                m_products[art] = std::make_unique<Clothing>(
                    art, name, size, color, price, qty
                );
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка при загрузке одежды " << art << ": " << e.what() << std::endl;
            }
        }
        else if (category == "Electronics") {
            std::string art, name, model, manufacturer, priceStr, qtyStr;
            std::getline(ss, art, ',');
            std::getline(ss, name, ',');
            std::getline(ss, model, ',');
            std::getline(ss, manufacturer, ',');
            std::getline(ss, priceStr, ',');
            std::getline(ss, qtyStr, ',');

            std::string cleanPrice = trimNumber(priceStr);
            std::string cleanQty = trimNumber(qtyStr);

            try {
                double price = std::stod(cleanPrice);
                int qty = std::stoi(cleanQty);
                m_products[art] = std::make_unique<Electronics>(
                    art, name, model, manufacturer, price, qty
                );
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка при загрузке электроники " << art << ": " << e.what() << std::endl;
            }
        }
        else if (category == "Books") {
            std::string art, author, title, publisher, priceStr, qtyStr;
            std::getline(ss, art, ',');
            std::getline(ss, author, ',');
            std::getline(ss, title, ',');
            std::getline(ss, priceStr, ',');
            std::getline(ss, publisher, ',');
            std::getline(ss, qtyStr, ',');

            std::string cleanPrice = trimNumber(priceStr);
            std::string cleanQty = trimNumber(qtyStr);

            try {
                double price = std::stod(cleanPrice);
                int qty = std::stoi(cleanQty);
                m_products[art] = std::make_unique<Book>(
                    art, author, title, publisher, price, qty
                );
            }
            catch (const std::exception& e) {
                std::cerr << "Ошибка при загрузке книги " << art << ": " << e.what() << std::endl;
            }
        }
    }
    file.close();
    std::cout << "Загружено товаров: " << m_products.size() << std::endl;
}

void TradingPlatform::loadCustomers(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string fullName, cardNumber, balanceStr;
        std::getline(ss, fullName, ',');
        std::getline(ss, cardNumber, ',');
        std::getline(ss, balanceStr, ',');

        std::string cleanBalance = trimNumber(balanceStr);
        double balance = 0.0;
        try {
            balance = std::stod(cleanBalance);
        }
        catch (...) {
            std::cerr << "Ошибка преобразования баланса для " << fullName << std::endl;
        }

        m_customers.emplace(
            std::piecewise_construct,
            std::forward_as_tuple(cardNumber),
            std::forward_as_tuple(fullName, cardNumber, balance)
        );
    }
    file.close();
    std::cout << "Загружено покупателей: " << m_customers.size() << std::endl;
}

void TradingPlatform::loadPurchases(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
        return;
    }

    std::string line;
    //Пропускной пункт для заголовков.
    std::getline(file, line);

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string orderId, cardNumber, article, qtyStr;
        std::getline(ss, orderId, ',');
        std::getline(ss, cardNumber, ',');
        std::getline(ss, article, ',');
        std::getline(ss, qtyStr, ',');

        std::string cleanQty = trimNumber(qtyStr);
        int qty = 0;
        try {
            qty = std::stoi(cleanQty);
        }
        catch (...) {
            std::cerr << "Ошибка количества в заказе " << orderId << std::endl;
            continue;
        }

        auto it = m_customers.find(cardNumber);
        if (it != m_customers.end()) {
            it->second.addOrderItem(article, qty);
        }
    }
    file.close();
    std::cout << "Заказы загружены" << std::endl;
}

void TradingPlatform::processAllSales() {
    std::vector<std::string> customersWithOrders;
    for (const auto& pair : m_customers) {
        const std::string& card = pair.first;
        const Customer& customer = pair.second;
        if (customer.hasOrder()) {
            customersWithOrders.push_back(card);
        }
    }

    for (const auto& card : customersWithOrders) {
        Customer& customer = m_customers[card];
        auto order = customer.getOrder();

        if (order.empty()) continue;

        std::vector<std::pair<std::string, int>> availableItems;
        for (const auto& item : order) {
            std::string article = item.first;
            int quantity = item.second;
            auto prodIt = m_products.find(article);
            if (prodIt != m_products.end() && prodIt->second->getQuantity() >= quantity) {
                availableItems.emplace_back(article, quantity);
            }
            else {
                std::string msg = "Товар с артикулом " + article + " отсутствует на складе в нужном количестве. Позиция удалена.";
                customer.addMessage(msg);
            }
        }

        if (availableItems.empty()) {
            customer.clearOrder();
            continue;
        }

        double totalCost = calculateTotalCost(availableItems);
        double finalCost = applyDiscount(totalCost);
        double discount = totalCost - finalCost;

        if (customer.getBalance() >= finalCost) {
            //Полная оплата.
            customer.setBalance(customer.getBalance() - finalCost);
            for (const auto& item : availableItems) {
                m_products[item.first]->reduceQuantity(item.second);
            }
            //Выручка (оплачена сумма finalCost).
            addRevenue(availableItems, finalCost);

            std::string msg = "Заказ успешно оплачен. Сумма: " + std::to_string(finalCost);
            if (discount > 0) {
                msg += " (скидка: " + std::to_string(discount) + ")";
            }
            customer.addMessage(msg);
            customer.clearOrder();
        }
        else {
            //Отсутствие средств.
            std::sort(availableItems.begin(), availableItems.end(),
                [this](const auto& a, const auto& b) {
                    double costA = m_products[a.first]->getPrice() * a.second;
                    double costB = m_products[b.first]->getPrice() * b.second;
                    return costA < costB;
                });

            std::vector<std::pair<std::string, int>> affordableItems;
            double remainingBudget = customer.getBalance();

            for (const auto& item : availableItems) {
                double itemCost = m_products[item.first]->getPrice() * item.second;
                if (itemCost <= remainingBudget) {
                    affordableItems.emplace_back(item.first, item.second);
                    remainingBudget -= itemCost;
                }
                else {
                    std::string msg = "Товар " + item.first + " удален из заказа из-за недостатка средств.";
                    customer.addMessage(msg);
                }
            }

            if (!affordableItems.empty()) {
                double paidAmount = calculateTotalCost(affordableItems);
                customer.setBalance(customer.getBalance() - paidAmount);
                for (const auto& item : affordableItems) {
                    m_products[item.first]->reduceQuantity(item.second);
                }
                //Выручка (оплачена сумма paidAmount).
                addRevenue(affordableItems, paidAmount);

                std::string msg = "Частичная оплата на сумму " + std::to_string(paidAmount);
                customer.addMessage(msg);

                if (affordableItems.size() < availableItems.size()) {
                    m_waitingQueue.push_back(card);
                    for (const auto& item : availableItems) {
                        bool wasPaid = false;
                        for (const auto& paid : affordableItems) {
                            if (paid.first == item.first && paid.second == item.second) {
                                wasPaid = true;
                                break;
                            }
                        }
                        if (!wasPaid) {
                            m_reservedProducts[item.first] += item.second;
                        }
                    }
                }
            }
            else {
                std::string msg = "Недостаточно средств для оплаты даже одного товара.";
                customer.addMessage(msg);
                m_waitingQueue.push_back(card);
                for (const auto& item : availableItems) {
                    m_reservedProducts[item.first] += item.second;
                }
            }
            customer.clearOrder();
        }
    }
}

double TradingPlatform::calculateTotalRevenue() const {
    double revenue = 0.0;
    for (const auto& pair : m_soldRevenueByCategory) {
        revenue += pair.second;
    }
    return revenue;
}

std::map<std::string, double> TradingPlatform::calculateRevenueByCategory() const {
    //Возвращаем реальную выручку по категориям.
    return m_soldRevenueByCategory;
}

void TradingPlatform::printBestCategory() const {
    auto revenueByCat = calculateRevenueByCategory();
    if (revenueByCat.empty()) {
        std::cout << "\nНет данных для анализа выручки." << std::endl;
        return;
    }

    std::string bestCategory;
    double maxRevenue = 0.0;

    for (const auto& pair : revenueByCat) {
        std::cout << "Категория \"" << pair.first << "\": выручка = " << pair.second << std::endl;
        if (pair.second > maxRevenue) {
            maxRevenue = pair.second;
            bestCategory = pair.first;
        }
    }

    std::cout << "\n++Категория с наибольшей выручкой++" << std::endl;
    std::cout << bestCategory << ": " << maxRevenue << std::endl;
}

void TradingPlatform::printWaitingQueue() const {
    std::cout << "\n++Очередь покупателей++" << std::endl;
    if (m_waitingQueue.empty()) {
        std::cout << "Очередь пуста." << std::endl;
        return;
    }

    for (const auto& card : m_waitingQueue) {
        auto it = m_customers.find(card);
        if (it != m_customers.end()) {
            std::cout << "- " << it->second.getFullName() << " (карта: " << card << ")" << std::endl;
        }
    }
}

void TradingPlatform::printReservedProducts() const {
    std::cout << "\n++Товары в резерве++" << std::endl;
    if (m_reservedProducts.empty()) {
        std::cout << "Нет зарезервированных товаров." << std::endl;
        return;
    }

    for (const auto& pair : m_reservedProducts) {
        auto it = m_products.find(pair.first);
        if (it != m_products.end()) {
            std::cout << "- Артикул: " << pair.first
                << ", категория: " << it->second->getCategory()
                << ", зарезервировано: " << pair.second << std::endl;
        }
    }
}

void TradingPlatform::printAllMessages(bool repeat) const {
    std::cout << "\n+Сообщения покупателям+" << std::endl;
    for (const auto& pair : m_customers) {
        const Customer& customer = pair.second;
        if (customer.hasMessages()) {
            std::cout << "\nПокупатель: " << customer.getFullName() << std::endl;
            customer.printMessages(repeat);
        }
    }
}

const std::map<std::string, Customer>& TradingPlatform::getCustomers() const {
    return m_customers;
}