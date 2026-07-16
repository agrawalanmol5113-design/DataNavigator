#ifndef INDEXER_HPP
#define INDEXER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include <cmath>

// Moving our Listing struct here so the whole project can use it
struct Listing {
    std::string id;
    std::string description;
    std::string searchable_text;
};

class BM25Indexer {
private:
    // --- The Core BM25 Tuning Parameters ---
    // k1 controls term frequency saturation (standard default is 1.5)
    double k1 = 1.5;
    // b controls document length normalization (standard default is 0.75)
    double b = 0.75;
    
    double average_doc_length = 0.0;
    size_t total_documents = 0;

    // --- The Inverted Index ---
    // Maps a Term -> (Listing ID -> Term Frequency in that specific listing)
    std::unordered_map<std::string, std::unordered_map<std::string, int>> inverted_index;
    
    // Maps a Listing ID -> Total number of words in that listing
    std::unordered_map<std::string, int> doc_lengths;
    
    // Maps a Term -> Number of unique listings that contain this term (for IDF)
    std::unordered_map<std::string, int> doc_frequencies;

    // Helper function to split sentences into individual words
    std::vector<std::string> tokenize(const std::string& text);

public:
    BM25Indexer() = default;

    // 1. Ingest a single listing into our memory maps
    void addListing(const Listing& listing);

    // 2. Finalize the index (calculate average document length once all data is loaded)
    void buildIndex();

    // 3. Search and return the top K matching Listing IDs with their BM25 scores
    std::vector<std::pair<std::string, double>> search(const std::string& query, int top_k = 5);
};

#endif // INDEXER_HPP