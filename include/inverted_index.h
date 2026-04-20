#pragma once

#include <string>
#include <vector>
#include <map>
#include <cstddef>

struct Entry {
    size_t doc_id{};
    size_t count{};

    bool operator==(const Entry& other) const {
        return (doc_id == other.doc_id && count == other.count);
    }
};

class InvertedIndex {
public:
    InvertedIndex() = default;

    void update_document_base(const std::vector<std::string>& input_docs);

    std::vector<Entry> get_word_count(const std::string& word) const;

private:
    std::vector<std::string> docs;
    std::map<std::string, std::vector<Entry>> freq_dictionary;
};
