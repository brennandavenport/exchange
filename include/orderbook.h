//
// Created by Brennan Davenport on 5/24/26.
//

#ifndef EXCHANGE_ORDERBOOK_H
#define EXCHANGE_ORDERBOOK_H


#include "types.h"
#include <vector>
#include <deque>
#include <iomanip>
#include <iostream>


using Queue = std::deque<Order>;
using Level = std::pair<Price, Queue>;
using Levels = std::vector<Level>;


class OrderBook {
private:
    uint32_t numOfAsks_;
    uint32_t numOfBids_;
    std::array<char, 8> ticker_;
    Levels bids_;
    Levels asks_;

    /**
     * @brief helper method for operator<<
     * @param os
     * @param begin
     * @param end
     */
    template <typename Iterator>
    static void __printLevels(std::ostream& os, Iterator begin, Iterator end);

    /**
     * @tparam Compare type of comparator
     * @param order order to add to the book
     * @param level either bids_ or asks_
     * @param comp selects between std::less and std::greater
     */
    template <typename Compare>
    void __addOrder(const Order& order, Levels& level, Compare comp);

public:
    [[nodiscard]] uint32_t getNumOfAsks() const;

    [[nodiscard]] uint32_t getNumOfBids() const;

    [[nodiscard]] const std::array<char, 8> & getTicker() const;

    [[nodiscard]] const Levels& getBids() const;

    [[nodiscard]] const Levels& getAsks() const;


    OrderBook();

    /**
     *@brief Adds an order to the orderbook
     *@param order is the order to be added to the orderbook
     */
    void addOrder(const Order& order);

    /**
     * @brief Removes an order from the orderbook, could be nullptr
     * @param oid is the order ID of the order you woludl like to remove
     */
    void removeOrder(OrderID oid);

    /**
     * @brief modifies an existing order on the book
     * @param oid helps identify the order
     * @param newQty new quantity
     */
    void modifyOrder(OrderID oid, Quantity newQty);


    [[nodiscard]] Levels::reverse_iterator getBestBid();

    [[nodiscard]] Levels::reverse_iterator getBestAsk();

    [[nodiscard]] Levels::const_reverse_iterator getBestBid() const;

    [[nodiscard]] Levels::const_reverse_iterator getBestAsk() const;

    /**
     *
     * @return true if the orderbook is empty
     */
    bool empty() const;

    /**
     *
     * @return an unsigned 64 size int to represent size of the orderbook
     */
    uint64_t size() const;

    /**
     * @brief to string method for orderbook
     * @param os consumes os stream
     * @param o accepts orderbook to print
     * @return ostreams object
     */
    friend std::ostream& operator<<(std::ostream& os, const OrderBook& o);
};


#endif //EXCHANGE_ORDERBOOK_H