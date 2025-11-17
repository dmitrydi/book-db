#include <gtest/gtest.h>
#include <print>

#include "book.hpp"
#include "book_database.hpp"

TEST(TestBook, TestFormat) {
    bookdb::Book b("Tolstoy", "War and Peace", 1856, bookdb::Genre::Fiction, 5.0, 123000);
    std::cout << std::format("{}", b) << std::endl;
}

TEST(TestBook, TestBookDb) {
    bookdb::BookDatabase db;
    {
        std::string author_name("Leo Tolstoy");
        db.PushBack(bookdb::Book{author_name, "War", 123, bookdb::Genre::Biography, 1.0, 100});
    }
    for (const auto &author : db.GetAuthors()) {
        std::print("{}\n", author.first);
    }
}
