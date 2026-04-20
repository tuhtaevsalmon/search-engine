#include "search_server.h"
#include <sstream>
#include <algorithm>
#include <map>
#include <set>
#include <cctype>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input) {
    std::vector<std::vector<RelativeIndex>> results;

    for (const auto& query : queries_input) {
        std::vector<RelativeIndex> query_results;
        
        std::vector<std::string> query_words;
        std::stringstream ss(query);
        std::string word;
        
        while (ss >> word) {
            std::string clean_word;
            for (char c : word) {
                if (std::isalpha(c)) {
                    clean_word += std::tolower(c);
                }
            }
            if (!clean_word.empty()) {
                query_words.push_back(clean_word);
            }
        }
        
        if (query_words.empty()) {
            results.push_back(query_results);
            continue;
        }
        
        std::sort(query_words.begin(), query_words.end(), 
                  [this](const std::string& a, const std::string& b) {
                      auto entries_a = _index.get_word_count(a);
                      auto entries_b = _index.get_word_count(b);
                      
                      size_t freq_a = 0, freq_b = 0;
                      for (const auto& e : entries_a) freq_a += e.count;
                      for (const auto& e : entries_b) freq_b += e.count;
                      
                      return freq_a < freq_b;
                  });
        
        std::set<size_t> relevant_docs;
        auto first_word_entries = _index.get_word_count(query_words[0]);
        
        for (const auto& entry : first_word_entries) {
            relevant_docs.insert(entry.doc_id);
        }
        
        for (size_t i = 1; i < query_words.size(); ++i) {
            auto word_entries = _index.get_word_count(query_words[i]);
            std::set<size_t> word_docs;
            
            for (const auto& entry : word_entries) {
                word_docs.insert(entry.doc_id);
            }
            
            std::set<size_t> intersection;
            std::set_intersection(relevant_docs.begin(), relevant_docs.end(),
                                 word_docs.begin(), word_docs.end(),
                                 std::inserter(intersection, intersection.begin()));
            relevant_docs = intersection;
        }
        
        if (relevant_docs.empty()) {
            results.push_back(query_results);
            continue;
        }
        
        std::map<size_t, float> doc_relevance;
        float max_relevance = 0.0f;
        
        for (size_t doc_id : relevant_docs) {
            float absolute_relevance = 0.0f;
            
            for (const auto& query_word : query_words) {
                auto entries = _index.get_word_count(query_word);
                for (const auto& entry : entries) {
                    if (entry.doc_id == doc_id) {
                        absolute_relevance += entry.count;
                        break;
                    }
                }
            }
            
            doc_relevance[doc_id] = absolute_relevance;
            if (absolute_relevance > max_relevance) {
                max_relevance = absolute_relevance;
            }
        }
        
        for (const auto& [doc_id, abs_rel] : doc_relevance) {
            float relative_relevance = abs_rel / max_relevance;
            query_results.push_back({doc_id, relative_relevance});
        }
        
        std::sort(query_results.begin(), query_results.end(),
                 [](const RelativeIndex& a, const RelativeIndex& b) {
                     if (std::abs(a.rank - b.rank) > 1e-6) {
                         return a.rank > b.rank;
                     }
                     return a.doc_id < b.doc_id;
                 });
        
        results.push_back(query_results);
    }

    return results;
}
