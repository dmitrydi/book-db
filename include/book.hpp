#pragma once

#include <algorithm>
#include <array>
#include <format>
#include <stdexcept>
#include <string_view>
#include <unordered_map>

namespace bookdb {

using namespace std::string_view_literals;

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

constexpr std::array<std::string_view, 5> kNames{"Fiction"sv, "NonFiction"sv, "SciFi"sv, "Biography"sv, "Mystery"sv};

// Ваш код для constexpr преобразования строк в enum::Genre и наоборот здесь

constexpr Genre GenreFromString(std::string_view s) {
    auto it = std::find(kNames.begin(), kNames.end(), s);
    if (it == kNames.end()) {
        return Genre::Unknown;
    }
    return static_cast<Genre>(std::distance(kNames.begin(), it));
}

struct Book {
    // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в другом контейнере
    std::string_view author;
    std::string title;

    int year;
    Genre genre;
    double rating;
    int read_count;

    // Ваш код для конструкторов здесь
    constexpr Book(std::string_view author_v, std::string title_v, int year_v, Genre genre_v, double rating_v,
                   int read_count_v)
        : author(author_v), title(std::move(title_v)), year(year_v), genre(genre_v), rating(rating_v),
          read_count(read_count_v) {}

    constexpr Book(std::string_view author_v, std::string title_v, int year_v, std::string_view genre_v,
                   double rating_v, int read_count_v)
        : author(author_v), title(std::move(title_v)), year(year_v), genre(GenreFromString(genre_v)), rating(rating_v),
          read_count(read_count_v) {}
};
}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

// Ваш код для std::formatter<Book> здесь

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book &b, FormatContext &fc) const {
        // auto str = std::format("{}", b.genre);
        return format_to(fc.out(), "{} by {}, genre {}", b.title, b.author, b.genre);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
