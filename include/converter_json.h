#pragma once

#include <string>
#include <vector>

class ConverterJSON {
public:
    ConverterJSON() = default;

    std::vector<std::string> get_text_documents();

    int get_responses_limit();

    std::vector<std::string> get_requests();

    void put_answers(const std::vector<std::vector<std::pair<int, float>>>& answers);

private:
    static const std::string CONFIG_FILE;
    static const std::string REQUESTS_FILE;
    static const std::string ANSWERS_FILE;
};
