#include "converter_json.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <stdexcept>

using json = nlohmann::json;

const std::string ConverterJSON::CONFIG_FILE = "config.json";
const std::string ConverterJSON::REQUESTS_FILE = "requests.json";
const std::string ConverterJSON::ANSWERS_FILE = "answers.json";

std::vector<std::string> ConverterJSON::get_text_documents() {
    std::vector<std::string> documents;
    
    std::ifstream config_file(CONFIG_FILE);
    if (!config_file.is_open()) {
        throw std::runtime_error("config file is missing");
    }

    json config;
    try {
        config_file >> config;
    } catch (const std::exception& e) {
        throw std::runtime_error("config file is empty");
    }

    if (!config.contains("config")) {
        throw std::runtime_error("config file is empty");
    }

    if (!config["config"].contains("version")) {
        throw std::runtime_error("config.json has incorrect file version");
    }

    std::string version = config["config"]["version"];
    if (version != "0.1") {
        throw std::runtime_error("config.json has incorrect file version");
    }

    if (!config.contains("files")) {
        return documents;
    }

    auto files = config["files"];
    for (const auto& file_path : files) {
        std::string path = file_path.get<std::string>();
        std::ifstream file(path);
        if (!file.is_open()) {
            std::cerr << "Error: Unable to open file " << path << std::endl;
            continue;
        }

        try {
            std::string content((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());
            
            if (file.fail() && !file.eof()) {
                std::cerr << "Error: Failed to read file " << path << std::endl;
                continue;
            }
            
            content.erase(std::remove(content.begin(), content.end(), '\n'), content.end());
            content.erase(std::remove(content.begin(), content.end(), '\r'), content.end());
            
            documents.push_back(content);
        } catch (const std::exception& e) {
            std::cerr << "Error: Exception while reading file " << path << ": " << e.what() << std::endl;
        }
        
        file.close();
    }

    return documents;
}

int ConverterJSON::get_responses_limit() {
    std::ifstream config_file(CONFIG_FILE);
    if (!config_file.is_open()) {
        throw std::runtime_error("config file is missing");
    }

    json config;
    config_file >> config;

    if (config["config"].contains("max_responses")) {
        return config["config"]["max_responses"].get<int>();
    }

    return 5;
}

std::vector<std::string> ConverterJSON::get_requests() {
    std::vector<std::string> requests;

    std::ifstream requests_file(REQUESTS_FILE);
    if (!requests_file.is_open()) {
        std::cerr << "Warning: Unable to open requests.json. No requests will be processed." << std::endl;
        return requests;
    }

    json data;
    try {
        requests_file >> data;
    } catch (const std::exception& e) {
        std::cerr << "Warning: Failed to parse requests.json: " << e.what() << std::endl;
        return requests;
    }

    if (requests_file.fail() && !requests_file.eof()) {
        std::cerr << "Warning: Error reading requests.json" << std::endl;
        return requests;
    }

    try {
        if (data.contains("requests")) {
            for (const auto& request : data["requests"]) {
                requests.push_back(request.get<std::string>());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Warning: Error parsing requests field: " << e.what() << std::endl;
    }

    requests_file.close();
    return requests;
}

void ConverterJSON::put_answers(const std::vector<std::vector<std::pair<int, float>>>& answers) {
    json result;
    result["answers"] = json::object();

    for (size_t i = 0; i < answers.size(); ++i) {
        std::string request_id = "request" + std::string(3 - std::to_string(i + 1).length(), '0') + std::to_string(i + 1);
        
        if (answers[i].empty()) {
            result["answers"][request_id]["result"] = "false";
        } else {
            result["answers"][request_id]["result"] = "true";
            result["answers"][request_id]["relevance"] = json::array();

            for (const auto& [doc_id, rank] : answers[i]) {
                json relevance_entry;
                relevance_entry["docid"] = doc_id;
                relevance_entry["rank"] = rank;
                result["answers"][request_id]["relevance"].push_back(relevance_entry);
            }
        }
    }

    // Open file with error checking
    std::ofstream answers_file(ANSWERS_FILE);
    if (!answers_file.is_open()) {
        throw std::runtime_error("Unable to open answers.json for writing. Check file permissions and disk space.");
    }

    // Write with error checking
    try {
        answers_file << result.dump(4);
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("Error writing to answers.json: ") + e.what());
    }

    // Check write operation
    if (!answers_file.good()) {
        throw std::runtime_error("Error writing to answers.json. Check disk space and file permissions.");
    }

    answers_file.flush();
    if (!answers_file.good()) {
        throw std::runtime_error("Error flushing data to answers.json. Check disk space.");
    }

    answers_file.close();
    if (answers_file.fail()) {
        throw std::runtime_error("Error closing answers.json file.");
    }
}
