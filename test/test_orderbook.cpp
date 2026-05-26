//
// Created by Brennan Davenport on 5/25/26.
//

#include <gtest/gtest.h>
#include "orderbook.h"

TEST(OrderBookTests, OrderBookEmptyOnCreation) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());
    const auto it = book.getBestBid();
    const Levels& bids = book.getBids();
    EXPECT_TRUE(it == bids.rend());
}

TEST(OrderBookTests, AddOneAskToEmptyBook) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());

    Price price{100};
    book.addOrder( Order{ price, OrderID{1}, Quantity{50}, UserID{999} } );

    EXPECT_EQ(price, book.getBestAsk()->first);
    EXPECT_EQ(1, book.size());
    EXPECT_FALSE(book.empty());
}

TEST(OrderBookTests, AddMultAskToEmptyBook) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());

    Price bestPrice{100};

    book.addOrder( Order{ bestPrice, OrderID{1}, Quantity{50}, UserID{999} } );
    book.addOrder( Order{ Price{120}, OrderID{2}, Quantity{50}, UserID{999} } );
    book.addOrder( Order{ Price{130}, OrderID{3}, Quantity{50}, UserID{999} } );
    book.addOrder( Order{ Price{140}, OrderID{4}, Quantity{50}, UserID{999} } );
    book.addOrder( Order{ Price{150}, OrderID{5}, Quantity{50}, UserID{999} } );

    EXPECT_EQ(bestPrice, book.getBestAsk()->first);
    EXPECT_EQ(5, book.size());
    EXPECT_FALSE(book.empty());
}

TEST(OrderBookTests, AddOneBidToEmptyBook) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());

    Price price{100};
    Order order{price, OrderID{1}, Quantity{50}, UserID{999} };
    order.flags.set(Buy);

    book.addOrder( order );

    EXPECT_EQ(price, book.getBestBid()->first);
    EXPECT_EQ(1, book.size());
    EXPECT_FALSE(book.empty());
}

TEST(OrderBookTests, AddMultBidsToEmptyBook) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());

    Price bestPrice{150};
    std::bitset<MaxFlags> initFlags;
    initFlags.set(Buy);

    book.addOrder( Order{ Price{100}, OrderID{1}, Quantity{50}, UserID{999}, initFlags} );
    book.addOrder( Order{ Price{120}, OrderID{2}, Quantity{50}, UserID{999}, initFlags } );
    book.addOrder( Order{ Price{130}, OrderID{3}, Quantity{50}, UserID{999}, initFlags } );
    book.addOrder( Order{ Price{140}, OrderID{4}, Quantity{50}, UserID{999}, initFlags } );
    book.addOrder( Order{ bestPrice, OrderID{5}, Quantity{50}, UserID{999}, initFlags } );

    EXPECT_EQ(bestPrice, book.getBestBid()->first);
    EXPECT_EQ(5, book.size());
    EXPECT_FALSE(book.empty());
}

TEST(OrderBookTests, AddMultOrdersToEmptyBook) {
    OrderBook book;
    EXPECT_TRUE(book.empty());
    EXPECT_EQ(0, book.size());

    Price bestBidPrice{150};
    Price bestAskPrice{180};
    std::bitset<MaxFlags> initFlags;
    initFlags.set(Buy);

    // bids
    book.addOrder( Order{ Price{100}, OrderID{1}, Quantity{50}, UserID{999}, initFlags} );
    book.addOrder( Order{ Price{120}, OrderID{2}, Quantity{50}, UserID{998}, initFlags } );
    book.addOrder( Order{ Price{130}, OrderID{3}, Quantity{50}, UserID{997}, initFlags } );
    book.addOrder( Order{ Price{140}, OrderID{4}, Quantity{50}, UserID{996}, initFlags } );
    book.addOrder( Order{ bestBidPrice, OrderID{5}, Quantity{50}, UserID{995}, initFlags } );
    //asks
    book.addOrder( Order{ bestAskPrice, OrderID{6}, Quantity{50}, UserID{1999} } );
    book.addOrder( Order{ Price{190}, OrderID{7}, Quantity{50}, UserID{1099} } );
    book.addOrder( Order{ Price{195}, OrderID{8}, Quantity{50}, UserID{9799} } );
    book.addOrder( Order{ Price{193}, OrderID{9}, Quantity{50}, UserID{9989} } );
    book.addOrder( Order{ Price{181}, OrderID{10}, Quantity{50}, UserID{9959} } );
    book.addOrder( Order{ Price{181}, OrderID{12}, Quantity{50}, UserID{9949} } );
    book.addOrder( Order{ Price{179}, OrderID{11}, Quantity{50}, UserID{9359} } );

    EXPECT_EQ(bestBidPrice, book.getBestBid()->first);
    EXPECT_NE(bestAskPrice, book.getBestAsk()->first);
    EXPECT_EQ(Price{179}, book.getBestAsk()->first);
    EXPECT_EQ(12, book.size());
    EXPECT_FALSE(book.empty());

    std::cout << book;
}
