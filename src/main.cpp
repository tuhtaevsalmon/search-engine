#include <iostream>
#include <vector>
#include "converter_json.h"
#include "inverted_index.h"
#include "search_server.h"

int main() {
    try {
        std::cout << "Starting search engine..." << std::endl;
        
        ConverterJSON converter;
        std::cout << "Loading documents..." << std::endl;
        std::vector<std::string> documents = converter.get_text_documents();
        std::cout << "Loaded " << documents.size() << " documents" << std::endl;
        
        std::cout << "Building inverted index..." << std::endl;
        InvertedIndex index;
        index.update_document_base(documents);
        std::cout << "Index built successfully" << std::endl;
        
        std::cout << "Loading requests..." << std::endl;
        std::vector<std::string> requests = converter.get_requests();
        std::cout << "Loaded " << requests.size() << " requests" << std::endl;
        
        std::cout << "Processing search requests..." << std::endl;
        SearchServer server(index);
        std::vector<std::vector<RelativeIndex>> search_results = server.search(requests);
        
        std::cout << "Saving results..." << std::endl;
        std::vector<std::vector<std::pair<int, float>>> answers;
        
        int max_responses = converter.get_responses_limit();
        
        for (const auto& result : search_results) {
            std::vector<std::pair<int, float>> query_answer;
            int count = 0;
            for (const auto& item : result) {
                if (count >= max_responses) break;
                query_answer.push_back({static_cast<int>(item.doc_id), item.rank});
                count++;
            }
            answers.push_back(query_answer);
        }
        
        converter.put_answers(answers);
        std::cout << "Results saved to answers.json" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
