#include "TradingPlatform.h"
#include <iostream>
#include <limits>
#include <windows.h>

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(1251);

    std::cout << "ТОРГОВАЯ ПЛОЩАДКА - СИСТЕМА ЗАКАЗОВ" << std::endl;
    std::cout << "___________________________________" << std::endl;

    //Запрос на скидку.
    double S, p;
    std::cout << "\nВведите порог суммы для скидки S: ";
    std::cin >> S;
    std::cout << "Введите процент скидки p: ";
    std::cin >> p;

    //Создание площадки.
    TradingPlatform platform(S, p);

    std::cout << "\n--- Загрузка данных ---" << std::endl;
    platform.loadProducts("products.csv");
    platform.loadCustomers("customers.csv");
    platform.loadPurchases("purchases.csv");

    // Обработка продаж
    std::cout << "\n--- Обработка заказов ---" << std::endl;
    platform.processAllSales();

    std::cout << "\n===============" << std::endl;
    std::cout << "РЕЗУЛЬТАТЫ РАБОТЫ" << std::endl;
    std::cout << "=================" << std::endl;

    //Выручка, категории.
    platform.printBestCategory();

    //Покупатели.
    platform.printWaitingQueue();

    //Список товаров.
    platform.printReservedProducts();

    platform.printAllMessages(false);
    std::cout << "\n--- ПОВТОРНЫЕ СООБЩЕНИЯ ---" << std::endl;
    //Повторение, сообщение.
    platform.printAllMessages(true);

    std::cout << "\nПрограмма завершена." << std::endl;
    return 0;
}