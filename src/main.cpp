#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>
#include "indexer.hpp"

using json = nlohmann::json;

int main() {
    std::ifstream file("data/clean_listings.json");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open data/clean_listings.json" << std::endl;
        return 1;
    }

    json data;
    file >> data;

    std::vector<Listing> listings;
    for (const auto& item : data) {
        listings.push_back({
            item.value("id", "N/A"), 
            item.value("description", "N/A"), 
            item.value("Searchable_Text", "N/A")
        });
    }

    std::cout << "Successfully loaded " << listings.size() << " listings into memory." << std::endl;

    // --- NEW: Feed the data into the BM25 Engine ---
    std::cout << "Building BM25 Index. This might take a second..." << std::endl;
    
    BM25Indexer indexer;
    for (const auto& listing : listings) {
        indexer.addListing(listing);
    }

    std::cout << "Inverted Index successfully built in memory!" << std::endl;

    return 0;
}