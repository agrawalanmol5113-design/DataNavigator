#include "indexer.hpp"
#include <sstream>
#include <algorithm>
#include <cctype>

// --- 1. Tokenize: Clean and split the raw text ---
std::vector<std::string> BM25Indexer::tokenize(const std::string& text) {
    std::vector<std::string> tokens;
    std::string cleaned_text = text;

    // Convert to lowercase and replace punctuation with spaces
    for (char& c : cleaned_text) {
        if (std::ispunct(c)) {
            c = ' ';
        } else {
            c = std::tolower(c);
        }
    }

    // Split the cleaned string into individual words
    std::stringstream ss(cleaned_text);
    std::string word;
    while (ss >> word) {
        if (!word.empty()) {
            tokens.push_back(word);
        }
    }

    return tokens;
}

// --- 2. Add Listing: Ingest data into the Inverted Index ---
void BM25Indexer::addListing(const Listing& listing) {
    // 1. Break the description down into clean words
    std::vector<std::string> tokens = tokenize(listing.searchable_text);
    
    // 2. Track the total length of this document (for BM25 normalization later)
    doc_lengths[listing.id] = tokens.size();
    total_documents++;

    // 3. Count how many times each word appears in THIS specific listing
    std::unordered_map<std::string, int> local_term_frequency;
    for (const std::string& token : tokens) {
        local_term_frequency[token]++;
    }

    // 4. Update the massive global inverted index
    for (const auto& [term, freq] : local_term_frequency) {
        // Map: Term -> Listing ID -> Frequency
        inverted_index[term][listing.id] = freq;
        
        // Track how many unique documents contain this term (for IDF later)
        doc_frequencies[term]++;
    }
}