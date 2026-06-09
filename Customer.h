#pragma once
#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>
#include <utility>

//Структура хранения позиции в заказе.

struct OrderItem {
    std::string article; //Артикул товара.
    int quantity; //Количество.
};

//Покупатель.

class Customer {
private:
    std::string m_fullName; ///ФИО покупателя.
    std::string m_cardNumber; //Номер карты.
    double m_balance; //Остаток средств на счету.

    std::vector<OrderItem> m_currentOrder; //Текущий заказ покупателя.
    std::vector<std::string> m_messages; //Отправленные сообщения.

public:
    Customer();
    Customer(const std::string& fullName, const std::string& cardNumber, double balance);

    std::string getFullName() const;
    std::string getCardNumber() const;
    double getBalance() const;

    //Операции.
    void setBalance(double balance);
    void addToBalance(double amount);

    //Управление заказом.
    void addOrderItem(const std::string& article, int quantity);
    std::vector<std::pair<std::string, int>> getOrder() const;
    void clearOrder();
    bool hasOrder() const;

    //Управление сообщениями.
    void addMessage(const std::string& message);
    bool hasMessages() const;
    void printMessages(bool repeat = false) const;
};

#endif