#pragma once

#include <string>
#include <vector>
#include <cstddef>
#include "inverted_index.h"

struct RelativeIndex {
    size_t doc_id{};
    float rank{};

    bool operator==(const RelativeIndex& other) const {
        return (doc_id == other.doc_id && 
                (rank - other.rank < 1e-6 && other.rank - rank < 1e-6));
    }
};

class SearchServer {
public:
    explicit SearchServer(const InvertedIndex& idx) : _index(idx) {}

    std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string>& queries_input);

private:
    const InvertedIndex& _index;
};
