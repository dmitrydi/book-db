#pragma once

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"
#include <initializer_list>
#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    // Type aliases
    using BookIterator = BookContainer::iterator;

    // Ваш код здесь

    using AuthorContainer = std::unordered_map<std::string, std::unordered_set<size_t>>; /* Ваш код здесь */
    ;

    BookDatabase() = default;
    BookDatabase(std::initializer_list<Book> b) {
        for (auto &bk : b) {
            PushBack(std::move(bk));
        }
    }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    template <typename B>
    void PushBack(B &&book) {
        auto ins_it = authors_.try_emplace(std::string(book.author), std::unordered_set<size_t>{});
        bookdb::Book a_book(ins_it.first->first, std::move(book.title), book.year, book.genre, book.rating,
                            book.read_count);
        books_.push_back(std::move(a_book));
        ins_it.first->second.insert(books_.size() - 1);
    }

    // Standard container interface methods

    // Ваш код здесь

    auto size() const { return books_.size(); }

    BookIterator begin() { return books_.begin(); }
    BookIterator end() { return books_.end(); }

    auto &GetBooks() { return books_; }
    const auto &GetBooks() const { return books_; }
    auto &GetAuthors() { return authors_; }
    const auto &GetAuthors() const { return authors_; }

private:
    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {

        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.GetAuthors()) {
            format_to(fc.out(), "- {}\n", author);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
