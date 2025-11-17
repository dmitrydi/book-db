#include <gtest/gtest.h>

#include "book.hpp"

TEST(TestBook, TestFormat) {
    bookdb::Book b("Tolstoy", "War and Peace", 1856, bookdb::Genre::Fiction, 5.0, 123000);
    std::cout << std::format("{}", b) << std::endl;
}

TEST(TestComponentName, SimpleCheck) { EXPECT_EQ(1 + 1, 2); }
