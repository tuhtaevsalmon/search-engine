#include "inverted_index.h"
#include <sstream>
#include <algorithm>
#include <thread>
#include <mutex>
#include <cctype>

std::mutex freq_dict_mutex;

void index_worker(size_t doc_id, const std::string& doc_content, 
                  std::map<std::string, std::vector<Entry>>& freq_dict) {
    std::map<std::string, size_t> local_freq;
    
    std::stringstream ss(doc_content);
    std::string word;
    
    while (ss >> word) {
        std::string clean_word;
        for (char c : word) {
            if (std::isalpha(c)) {
                clean_word += std::tolower(c);
            }
        }
        
        if (!clean_word.empty()) {
            local_freq[clean_word]++;
        }
    }
    
    {
        std::lock_guard<std::mutex> lock(freq_dict_mutex);
        for (const auto& [word, count] : local_freq) {
            bool found = false;
            for (auto& entry : freq_dict[word]) {
                if (entry.doc_id == doc_id) {
                    entry.count = count;
                    found = true;
                    break;
                }
            }
            if (!found) {
                freq_dict[word].push_back({doc_id, count});
            }
        }
    }
}

void InvertedIndex::update_document_base(const std::vector<std::string>& input_docs) {
    docs = input_docs;
    freq_dictionary.clear();
    
    std::vector<std::thread> threads;
    
    for (size_t i = 0; i < docs.size(); ++i) {
        threads.emplace_back(index_worker, i, std::ref(docs[i]), std::ref(freq_dictionary));
    }
    
    for (auto& thread : threads) {
        thread.join();
    }
}

std::vector<Entry> InvertedIndex::get_word_count(const std::string& word) const {
    std::string clean_word;
    for (char c : word) {
        if (std::isalpha(c)) {
            clean_word += std::tolower(c);
        }
    }
    
    if (freq_dictionary.find(clean_word) != freq_dictionary.end()) {
        auto result = freq_dictionary.at(clean_word);
        // Sort by doc_id to ensure consistent order
        std::sort(result.begin(), result.end(), 
                  [](const Entry& a, const Entry& b) { 
                      return a.doc_id < b.doc_id; 
                  });
        return result;
    }
    
    return {};
}
