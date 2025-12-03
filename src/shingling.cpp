#include "shingling.h"
#include <sstream>
#include <algorithm>

std::vector<std::string> shingling::split_into_words(const std::string& text) {
    std::vector<std::string> words;
    std::istringstream iss(text);
    std::string word;
    
    while (iss >> word) {
        words.push_back(word);
    }
    
    return words;
}

std::unordered_set<std::string> shingling::generate_shingles_from_words(const std::vector<std::string>& words, int k) {
    std::unordered_set<std::string> shingles;
    
    if (k <= 0 || words.size() < static_cast<size_t>(k)) {
        return shingles;
    }
    
    for (size_t i = 0; i <= words.size() - static_cast<size_t>(k); ++i) {
        std::string shingle;
        
        for (int j = 0; j < k; ++j) {
            if (j > 0) {
                shingle += ' ';
            }
            shingle += words[i + static_cast<size_t>(j)];
        }
        
        shingles.insert(shingle);
    }
    
    return shingles;
}

std::unordered_set<std::string> shingling::generate_shingles(const std::string& text, int k) {
    std::vector<std::string> words = split_into_words(text);
    return generate_shingles_from_words(words, k);
}