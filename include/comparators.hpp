#pragma once

#include "book.hpp"

namespace bookdb::comp {

struct LessByAuthor {
    bool operator()(const Book &lhs, const Book &rhs) const { return lhs.author < rhs.author; }
};

}  // namespace bookdb::comp