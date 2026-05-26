#include <iostream>

#include "../include/orderbook.h"
#include <iostream>

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    OrderBook book;

    for (size_t i{0}; i < 100; i++) {
        book.addOrder(Order{static_cast<Price>(110 + (i % 10)), i, static_cast<Quantity>(i), static_cast<UserID>(99 + i)});
    }

    std::cout << book << "\n";

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}