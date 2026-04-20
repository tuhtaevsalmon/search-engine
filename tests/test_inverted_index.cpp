#include <gtest/gtest.h>
#include "inverted_index.h"
#include <vector>

void test_inverted_index_functionality(const std::vector<std::string>& docs,
                                       const std::vector<std::string>& requests,
                                       const std::vector<std::vector<Entry>>& expected) {
    std::vector<std::vector<Entry>> result;
    InvertedIndex idx;
    idx.update_document_base(docs);
    
    for (const auto& request : requests) {
        std::vector<Entry> word_count = idx.get_word_count(request);
        result.push_back(word_count);
    }
    
    ASSERT_EQ(result, expected);
}

TEST(TestCaseInvertedIndex, TestBasic) {
    const std::vector<std::string> docs = {
        "london is the capital of great britain",
        "big ben is the nickname for the great bell of the striking clock"
    };
    
    const std::vector<std::string> requests = {"london", "the"};
    
    const std::vector<std::vector<Entry>> expected = {
        {{0, 1}},
        {{0, 1}, {1, 3}}
    };
    
    test_inverted_index_functionality(docs, requests, expected);
}

TEST(TestCaseInvertedIndex, TestBasic2) {
    const std::vector<std::string> docs = {
        "milk milk milk milk water water water",
        "milk water water",
        "milk milk milk milk milk water water water water water",
        "americano cappuccino"
    };
    
    const std::vector<std::string> requests = {"milk", "water", "cappuccino"};
    
    const std::vector<std::vector<Entry>> expected = {
        {{0, 4}, {1, 1}, {2, 5}},
        {{0, 3}, {1, 2}, {2, 5}},
        {{3, 1}}
    };
    
    test_inverted_index_functionality(docs, requests, expected);
}

TEST(TestCaseInvertedIndex, TestInvertedIndexMissingWord) {
    const std::vector<std::string> docs = {
        "abcdefghijkl",
        "statement"
    };
    
    const std::vector<std::string> requests = {"m", "statement"};
    
    const std::vector<std::vector<Entry>> expected = {
        {},
        {{1, 1}}
    };
    
    test_inverted_index_functionality(docs, requests, expected);
}
