#pragma once
#ifndef TRADING_PLATFORM_H
#define TRADING_PLATFORM_H

#include <map>
#include <list>
#include <memory>
#include <string>
#include "Product.h"
#include "Customer.h"

//Торговая площадка.

class TradingPlatform {
private:
    //Хранилища данных.
    //Артикул - товар.
    std::map<std::string, std::unique_ptr<Product>> m_products;
    //Карта - покупатель.
    std::map<std::string, Customer> m_customers;

    //Очередь.
    std::list<std::string> m_waitingQueue;

    //Резерв товаров.
    std::map<std::string, int> m_reservedProducts;

    //Реальная выручка по категориям (успешно оплаченные товары).
    std::map<std::string, double> m_soldRevenueByCategory;

    //Параметры скидки.
    double m_discountThreshold;
    double m_discountPercent;

    double calculateTotalCost(const std::vector<std::pair<std::string, int>>& items) const;
    double applyDiscount(double totalCost) const;

    //Вспомогательный метод для накопления выручки.
    void addRevenue(const std::vector<std::pair<std::string, int>>& items, double paidAmount);

public:
    TradingPlatform(double discountThreshold, double discountPercent);

    //Загрузка данных из Csv-файлов.
    void loadProducts(const std::string& filename);
    void loadCustomers(const std::string& filename);
    void loadPurchases(const std::string& filename);

    //Логика продаж.
    void processAllSales();

    //Аналитика и вывод.
    double calculateTotalRevenue() const;
    std::map<std::string, double> calculateRevenueByCategory() const;
    void printBestCategory() const;
    void printWaitingQueue() const;
    void printReservedProducts() const;
    void printAllMessages(bool repeat = false) const;

    const std::map<std::string, Customer>& getCustomers() const;
};

#endif