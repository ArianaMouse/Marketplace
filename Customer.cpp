#include "Customer.h"
#include <iostream>
#include <algorithm>

Customer::Customer() : m_fullName(""), m_cardNumber(""), m_balance(0.0) {}

Customer::Customer(const std::string& fullName, const std::string& cardNumber, double balance)
    : m_fullName(fullName)
    , m_cardNumber(cardNumber)
    , m_balance(balance) {
}

std::string Customer::getFullName() const {
    return m_fullName;
}

std::string Customer::getCardNumber() const {
    return m_cardNumber;
}

double Customer::getBalance() const {
    return m_balance;
}

void Customer::setBalance(double balance) {
    m_balance = balance;
}

void Customer::addToBalance(double amount) {
    m_balance += amount;
}

void Customer::addOrderItem(const std::string& article, int quantity) {
    m_currentOrder.push_back({ article, quantity });
}

std::vector<std::pair<std::string, int>> Customer::getOrder() const {
    std::vector<std::pair<std::string, int>> result;
    for (const auto& item : m_currentOrder) {
        result.emplace_back(item.article, item.quantity);
    }
    return result;
}

void Customer::clearOrder() {
    m_currentOrder.clear();
}

bool Customer::hasOrder() const {
    return !m_currentOrder.empty();
}

void Customer::addMessage(const std::string& message) {
    m_messages.push_back(message);
}

bool Customer::hasMessages() const {
    return !m_messages.empty();
}

void Customer::printMessages(bool repeat) const {
    for (const auto& msg : m_messages) {
        if (repeat) {
            std::cout << "[Повторное] " << msg << std::endl;
        }
        else {
            std::cout << msg << std::endl;
        }
    }
}