//
// Created by Brennan Davenport on 5/24/26.
//

#include "orderbook.h"

OrderBook::OrderBook() : numOfAsks_(0), numOfBids_(0), ticker_("DEFAULT") {}

uint32_t OrderBook::getNumOfAsks() const {
    return numOfAsks_;
}

uint32_t OrderBook::getNumOfBids() const {
    return numOfBids_;
}

const std::array<char, 8>& OrderBook::getTicker() const {
    return ticker_;
}

const Levels& OrderBook::getBids() const {
    return bids_;
}

const Levels& OrderBook::getAsks() const {
    return asks_;
}

template <typename Compare>
void OrderBook::__addOrder(const Order& order, Levels& level, Compare comp) {
    auto it = std::lower_bound(level.begin(), level.end(), order.price,
        [comp] (const auto& element, const Price price) {
            return comp(element.first, price);
        });
    if (it != level.end() && it->first == order.price) [[likely]] {
        it->second.push_back(order);
    } else {
        level.insert(it, {order.price, Queue{order}});
    }
}

void OrderBook::addOrder(const Order& order) {
    if (order.flags.test(Buy)) {
        numOfBids_++;
        __addOrder(order, bids_, std::less<>());
    } else { //sell
        numOfAsks_++;
        __addOrder(order, asks_, std::greater<>());
    }
}

Levels::reverse_iterator OrderBook::getBestBid() {
    return bids_.rbegin();
}

Levels::reverse_iterator OrderBook::getBestAsk() {
    return asks_.rbegin();
}

Levels::const_reverse_iterator OrderBook::getBestBid() const {
    return bids_.crbegin();
}

Levels::const_reverse_iterator OrderBook::getBestAsk() const {
    return asks_.crbegin();
}

bool OrderBook::empty() const {
    return numOfAsks_ == 0 && numOfBids_ == 0;
}

uint64_t OrderBook::size() const {
    return static_cast<uint64_t>(numOfAsks_) + static_cast<uint64_t>(numOfBids_);
}


template <typename Iterator>
void OrderBook::__printLevels(std::ostream& os, Iterator begin, Iterator end) {
    os << "-------------------------------------\n";
    os << std::left << std::setw(15) << "Price" << " | " << "Quantities\n";
    os << "-------------------------------------\n";

    for (auto it = begin;it != end; it++) {
        os << std::left << std::setw(15) << it->first << " | {";
        bool first{true};
        for (const auto& item : it->second) {
            if (!first) os << ", ";
            os << item.qty <<"(oid:" << item.oid << ")";
            first = false;
        }
        os << "}\n";
    }
    os << '\n';
}

std::ostream& operator<<(std::ostream& os, const OrderBook& o) {
    os << "Ticker: ";
    for (const auto& c: o.ticker_) {
        os << c;
    }
    os << ", Size: " << o.size();
    os << "\n";

    os << "Asks: levels=" << o.asks_.size() << ", numOfAsks=" << o.numOfAsks_ << "\n";
    OrderBook::__printLevels(os, o.asks_.begin(), o.asks_.end());


    os << "Bids: levels=" << o.bids_.size() << ", numOfBids=" << o.numOfBids_ << "\n";
    OrderBook::__printLevels(os, o.bids_.rbegin(), o.bids_.rend());

    return os;
}