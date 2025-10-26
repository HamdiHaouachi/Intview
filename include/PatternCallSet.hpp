#pragma once

#include "PatternCall.hpp"
#include <vector>
#include <unordered_map>
#include <string>
#include <mutex>
#include <optional>

// Forward declaration for friend test class
class PatternCallSetTest;

/**
 * Class to Manage a collection of immutable PatternCall objects and provides thread-safe query interfaces.
 *
 * Features:
 *  - Efficient retrieval by id, name, patternFile, and called/skipped status.
 *  - Thread safe for concurrent access.
 *  - File Input/Output: load from and save to CSV.
 */
class PatternCallSet {
public:
    using PatternCallList = std::vector<const PatternCall*>;

    PatternCallSet();

    void loadFromFile(const std::string& filePath);

    void saveToFile(const std::string& filePath) const;

    void add(const PatternCall& patternCall);

    // Query interfaces

    std::optional<const PatternCall*> getById(int id) const;

    PatternCallList listByName(const std::string& name) const;

    PatternCallList listByPatternFile(const std::string& patternFile) const;

    PatternCallList listSkipped() const;

    PatternCallList listNotSkipped() const;

    size_t size() const;

private:
    std::vector<PatternCall> patternCalls_;
    std::unordered_map<int, const PatternCall*> idIndex_;
    std::unordered_multimap<std::string, const PatternCall*> nameIndex_;
    std::unordered_multimap<std::string, const PatternCall*> fileIndex_;

    mutable std::mutex mutex_;

    void rebuildIndices_();

    friend class PatternCallSetTest;
};