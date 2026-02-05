#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <mutex>

double bankBalance = 0.0;
std::mutex vaultLock;

void deposit(double amount) {
    double temp = bankBalance;
    temp = temp + amount;

    std::this_thread::sleep_for(std::chrono::microseconds(1));
    std::lock_guard<std::mutex> guard(vaultLock);

    bankBalance = temp;
}

int main() {
    std::vector<std::thread> customers;
    std::cout << "Bank opening... Initial balance: $" << bankBalance << std::endl;


    for (int i = 0; i < 1000; i++) {
        customers.push_back(std::thread(deposit, 1.0));
    }

    for (auto &t : customers) {
        t.join();
    }

    std::cout << "Bank Closing. Total Balance: $" << bankBalance << std::endl;
    std::cout << "Expected Balance: $1000.00" << std::endl;

    return 0;
}