/**
 * This main demonstrates the PatternCallSet interface for managing pattern call tuples:
 *   - Loads tuples from a CSV file.
 *   - Adds additional tuples (dummy data).
 *   - Supports queries:
 *       1. Retrieve a tuple by unique identifier.
 *       2. List tuples by name.
 *       3. List tuples by pattern file path.
 *       4. List tuples which are skipped (called == false).
 *       5. List tuples which are not skipped (called == true).
 *   - Writes the full tuple set to an output CSV file.
 */

#include "PatternCallSet.hpp"
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>

// Print a single PatternCall as a formatted row.
void printPatternCall(const PatternCall* pc) {
    if (!pc) return;
    std::cout << std::setw(4) << pc->id
              << " | " << std::setw(16) << pc->name
              << " | " << std::setw(32) << pc->patternFile
              << " | called=" << (pc->called ? "true " : "false") << '\n';
}

int main() {
    const std::string inputPath = "data/patterns_input.csv";
    const std::string outputPath = "data/patterns_output.csv";
    PatternCallSet set;

    // --- Load initial tuples from file ---
    std::cout << "[INFO] Loading tuples from '" << inputPath << "'...\n";
    try {
        set.loadFromFile(inputPath);
        std::cout << "[INFO] Loaded " << set.size() << " tuples.\n";
    } catch (const std::exception& ex) {
        std::cerr << "[ERROR] Failed to load tuples: " << ex.what() << '\n';
        return 1;
    }

    // --- Add dummy tuples ---
    std::cout << "[INFO] Adding dummy tuples...\n";
    try {
        set.add(PatternCall(101, "myPattern", "src/patterns/Functional.pat", true));
        set.add(PatternCall(102, "myPattern", "src/patterns/Other.pat", false));
        set.add(PatternCall(103, "otherPattern", "src/patterns/Functional.pat", true));
        set.add(PatternCall(104, "skipPattern", "src/patterns/Skip.pat", false));
        std::cout << "[INFO] Dummy tuples added. Total tuples: " << set.size() << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "[ERROR] Failed to add dummy tuple: " << ex.what() << '\n';
        return 2;
    }

    // --- Query 1: Retrieve by identifier ---
    int queryId = 101;
    std::cout << "\n[QUERY] Retrieve tuple by id = " << queryId << ":\n";
    auto pc_opt = set.getById(queryId);
    if (pc_opt) printPatternCall(*pc_opt);
    else std::cout << "  [RESULT] Not found.\n";

    // --- Query 2: List by name ---
    std::string queryName = "myPattern";
    std::cout << "\n[QUERY] Tuples with name = \"" << queryName << "\":\n";
    auto byName = set.listByName(queryName);
    if (byName.empty()) std::cout << "  [RESULT] None found.\n";
    for (auto* pc : byName) printPatternCall(pc);

    // --- Query 3: List by pattern file path ---
    std::string queryPath = "src/patterns/Functional.pat";
    std::cout << "\n[QUERY] Tuples with pattern file = \"" << queryPath << "\":\n";
    auto byFile = set.listByPatternFile(queryPath);
    if (byFile.empty()) std::cout << "  [RESULT] None found.\n";
    for (auto* pc : byFile) printPatternCall(pc);

    // --- Query 4: List skipped tuples (called == false) ---
    std::cout << "\n[QUERY] Tuples which are skipped (called == false):\n";
    auto skipped = set.listSkipped();
    if (skipped.empty()) std::cout << "  [RESULT] None found.\n";
    for (auto* pc : skipped) printPatternCall(pc);

    // --- Query 5: List not skipped tuples (called == true) ---
    std::cout << "\n[QUERY] Tuples which are not skipped (called == true):\n";
    auto notSkipped = set.listNotSkipped();
    if (notSkipped.empty()) std::cout << "  [RESULT] None found.\n";
    for (auto* pc : notSkipped) printPatternCall(pc);

    // --- Store tuples to output file ---
    std::cout << "\n[INFO] Writing tuples to '" << outputPath << "'...\n";
    try {
        set.saveToFile(outputPath);
        std::cout << "[INFO] Write successful.\n";
    } catch (const std::exception& ex) {
        std::cerr << "[ERROR] Failed to write tuples: " << ex.what() << '\n';
        return 3;
    }

    std::cout << "[INFO] All queries completed. Program finished successfully.\n";
    return 0;
}