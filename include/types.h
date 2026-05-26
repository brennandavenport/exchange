//
// Created by Brennan Davenport on 5/24/26.
//

#ifndef EXCHANGE_TYPES_H
#define EXCHANGE_TYPES_H

#include <cstdint>
#include <bitset>


using Price = int64_t;
using OrderID = uint64_t;
using Quantity = uint32_t;
using UserID = uint32_t;


enum StatusFlag {
    Status,
    GoodTillCancel,
    FillOrKill,
    ImmediateOrCancel,
    Buy,
    Market,
    Limit,
    MaxFlags,
};

/**
 * @brief Order struct used inside orderbook
 *
 * @details This order is alligned to be excalty 32bytes
 */
struct Order {
    Price price;       // 64
    OrderID oid;    // 64
    Quantity qty;   // 32
    UserID uid;     // 32
    std::bitset<MaxFlags> flags; //
};


static_assert(sizeof(Order) == 32, "Order must be size of 32 bytes");

#endif //EXCHANGE_TYPES_H