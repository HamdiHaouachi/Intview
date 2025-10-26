#include "PatternCallSet.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <unordered_set>

/**
 * Implementation of PatternCallSet for managing and querying PatternCall objects.
 *  - splitCSVLine: function to split a CSV line by commas.
 */
static std::vector<std::string> splitCSVLine(const std::string& line) {
    std::vector<std::string> result;
    std::istringstream ss(line);
    std::string item;
    while (std::getline(ss, item, ',')) {
        result.push_back(item);
    }
    return result;
}

PatternCallSet::PatternCallSet() = default;

void PatternCallSet::loadFromFile(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + filePath);
    }

    std::string line;
    bool first = true;
    std::vector<PatternCall> loadedCalls;

    while (std::getline(file, line)) {
        if (first) {
            first = false; // Skip header
            continue;
        }
        auto parts = splitCSVLine(line);
        if (parts.size() != 4) continue; // skip malformed lines

        int id = std::stoi(parts[0]);
        std::string name = parts[1];
        std::string patternFile = parts[2];
        bool called = (parts[3] == "true");

        loadedCalls.emplace_back(id, name, patternFile, called);
    }
    file.close();

    // Check for duplicate ids
    std::unordered_set<int> idSet;
    for (const auto& call : loadedCalls) {
        if (!idSet.insert(call.id).second) {
            throw std::invalid_argument("Duplicate id found: " + std::to_string(call.id));
        }
    }

    patternCalls_ = std::move(loadedCalls);
    rebuildIndices_();
}

void PatternCallSet::saveToFile(const std::string& filePath) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::ofstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + filePath);
    }
    // Write header
    file << "id,name,patternFile,called\n";
    for (const auto& call : patternCalls_) {
        file << call.id << ","
             << call.name << ","
             << call.patternFile << ","
             << (call.called ? "true" : "false") << "\n";
    }
    file.close();
}

void PatternCallSet::add(const PatternCall& patternCall) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (idIndex_.find(patternCall.id) != idIndex_.end()) {
        throw std::invalid_argument("Duplicate id: " + std::to_string(patternCall.id));
    }
    patternCalls_.emplace_back(patternCall);
    rebuildIndices_();
}

std::optional<const PatternCall*> PatternCallSet::getById(int id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = idIndex_.find(id);
    if (it != idIndex_.end()) {
        return it->second;
    }
    return std::nullopt;
}

PatternCallSet::PatternCallList PatternCallSet::listByName(const std::string& name) const {
    std::lock_guard<std::mutex> lock(mutex_);
    PatternCallList result;
    auto range = nameIndex_.equal_range(name);
    for (auto it = range.first; it != range.second; ++it) {
        result.push_back(it->second);
    }
    return result;
}

PatternCallSet::PatternCallList PatternCallSet::listByPatternFile(const std::string& patternFile) const {
    std::lock_guard<std::mutex> lock(mutex_);
    PatternCallList result;
    auto range = fileIndex_.equal_range(patternFile);
    for (auto it = range.first; it != range.second; ++it) {
        result.push_back(it->second);
    }
    return result;
}

PatternCallSet::PatternCallList PatternCallSet::listSkipped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    PatternCallList result;
    for (const auto& call : patternCalls_) {
        if (!call.called) {
            result.push_back(&call);
        }
    }
    return result;
}

PatternCallSet::PatternCallList PatternCallSet::listNotSkipped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    PatternCallList result;
    for (const auto& call : patternCalls_) {
        if (call.called) {
            result.push_back(&call);
        }
    }
    return result;
}

size_t PatternCallSet::size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return patternCalls_.size();
}

void PatternCallSet::rebuildIndices_() {
    idIndex_.clear();
    nameIndex_.clear();
    fileIndex_.clear();

    for (const auto& call : patternCalls_) {
        const PatternCall* ptr = &call;
        idIndex_[ptr->id] = ptr;
        nameIndex_.emplace(ptr->name, ptr);
        fileIndex_.emplace(ptr->patternFile, ptr);
    }
}