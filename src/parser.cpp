#include "parser.h"

#include <sstream>

std::vector<std::string> Parser::parse(const std::string& data) {
    std::vector<std::string> tokens;
    std::stringstream ss(data);
    std::string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}
