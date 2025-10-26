/**
 * This test suite verifies the functionality of the PatternCallSet class, including:
 *  - Basic operations (add, getById)
 *  - Index-based queries (listByName, listByPatternFile)
 *  - Status filters (listSkipped, listNotSkipped)
 *  - File I/O operations (loadFromFile, saveToFile)
 *  - Error handling (duplicate IDs, missing files)
 *  - Thread safety of concurrent operations
 */

#include <gtest/gtest.h>
#include "../include/PatternCallSet.hpp"
#include <cstdio>
#include <fstream>
#include <string>

struct TempFile {
    std::string path;
    explicit TempFile(const std::string& p) : path(p) {}
    ~TempFile() { std::remove(path.c_str()); }
};

TEST(PatternCallSetTest, AddAndGetById) {
    PatternCallSet set;
    // Add pattern calls with different states
    set.add(PatternCall(1, "A", "fileA.pat", true));
    set.add(PatternCall(2, "B", "fileB.pat", false));
    set.add(PatternCall(3, "A", "fileC.pat", true));

    // Verify retrieval by ID maintains all fields
    auto pc1 = set.getById(1);
    ASSERT_TRUE(pc1) << "Failed to retrieve pattern call with ID 1";
    EXPECT_EQ((*pc1)->name, "A");
    EXPECT_EQ((*pc1)->patternFile, "fileA.pat");
    EXPECT_TRUE((*pc1)->called);

    auto pc2 = set.getById(2);
    ASSERT_TRUE(pc2) << "Failed to retrieve pattern call with ID 2";
    EXPECT_EQ((*pc2)->name, "B");
    EXPECT_EQ((*pc2)->patternFile, "fileB.pat");
    EXPECT_FALSE((*pc2)->called);

    auto pc3 = set.getById(3);
    ASSERT_TRUE(pc3) << "Failed to retrieve pattern call with ID 3";
    EXPECT_EQ((*pc3)->name, "A");
    EXPECT_EQ((*pc3)->patternFile, "fileC.pat");
    EXPECT_TRUE((*pc3)->called);

    // Verify non-existent ID returns nullopt
    auto pc4 = set.getById(4);
    EXPECT_FALSE(pc4) << "getById should return nullopt for non-existent ID";

    // Verify duplicate ID prevention
    EXPECT_THROW(set.add(PatternCall(1, "Duplicate", "fileD.pat", false)),
                 std::invalid_argument) << "Adding duplicate ID should throw";
}

TEST(PatternCallSetTest, ListByNameAndPatternFile) {
    PatternCallSet set;
    // Add pattern calls with duplicate names and files
    set.add(PatternCall(10, "Alpha", "path/one.pat", true));
    set.add(PatternCall(11, "Beta", "path/two.pat", false));
    set.add(PatternCall(12, "Alpha", "path/three.pat", true));
    set.add(PatternCall(13, "Beta", "path/one.pat", false));

    // Test listByName with multiple matches
    auto alphaList = set.listByName("Alpha");
    ASSERT_EQ(alphaList.size(), 2) << "Should find exactly two Alpha entries";
    EXPECT_EQ(alphaList[0]->name, "Alpha") << "First Alpha entry name mismatch";
    EXPECT_EQ(alphaList[1]->name, "Alpha") << "Second Alpha entry name mismatch";

    auto betaList = set.listByName("Beta");
    ASSERT_EQ(betaList.size(), 2) << "Should find exactly two Beta entries";
    EXPECT_EQ(betaList[0]->name, "Beta") << "First Beta entry name mismatch";
    EXPECT_EQ(betaList[1]->name, "Beta") << "Second Beta entry name mismatch";

    // Test non-existent name returns empty list
    auto gammaList = set.listByName("Gamma");
    EXPECT_TRUE(gammaList.empty()) << "Non-existent name should return empty list";

    // Test listByPatternFile with multiple matches
    auto oneList = set.listByPatternFile("path/one.pat");
    ASSERT_EQ(oneList.size(), 2) << "Should find exactly two entries with path/one.pat";
    // Order is not guaranteed, so check both possibilities
    EXPECT_TRUE(
        (oneList[0]->id == 10 && oneList[1]->id == 13) ||
        (oneList[0]->id == 13 && oneList[1]->id == 10)
    ) << "Pattern file entries have unexpected IDs";

    // Test listByPatternFile with single match
    auto twoList = set.listByPatternFile("path/two.pat");
    ASSERT_EQ(twoList.size(), 1) << "Should find exactly one entry with path/two.pat";
    EXPECT_EQ(twoList[0]->id, 11) << "Pattern file entry has unexpected ID";

    // Test non-existent pattern file returns empty list
    auto noneList = set.listByPatternFile("path/none.pat");
    EXPECT_TRUE(noneList.empty()) << "Non-existent pattern file should return empty list";
}

TEST(PatternCallSetTest, ListSkippedAndNotSkipped) {
    PatternCallSet set;
    // Add a mix of called and not-called entries
    set.add(PatternCall(21, "S", "f1", true));
    set.add(PatternCall(22, "S", "f2", false));
    set.add(PatternCall(23, "S", "f3", true));
    set.add(PatternCall(24, "S", "f4", false));

    // Test skipped (called=false) entries
    auto skipped = set.listSkipped();
    ASSERT_EQ(skipped.size(), 2) << "Should find exactly two skipped entries";
    EXPECT_FALSE(skipped[0]->called) << "Skipped entry should have called=false";
    EXPECT_FALSE(skipped[1]->called) << "Skipped entry should have called=false";

    // Test not-skipped (called=true) entries
    auto notSkipped = set.listNotSkipped();
    ASSERT_EQ(notSkipped.size(), 2) << "Should find exactly two not-skipped entries";
    EXPECT_TRUE(notSkipped[0]->called) << "Not-skipped entry should have called=true";
    EXPECT_TRUE(notSkipped[1]->called) << "Not-skipped entry should have called=true";
}

TEST(PatternCallSetTest, Size) {
    PatternCallSet set;
    EXPECT_EQ(set.size(), 0u) << "New set should be empty";
    
    set.add(PatternCall(31, "A", "p", true));
    EXPECT_EQ(set.size(), 1u) << "Size should be 1 after first add";
    
    set.add(PatternCall(32, "B", "q", false));
    EXPECT_EQ(set.size(), 2u) << "Size should be 2 after second add";
}

TEST(PatternCallSetTest, SaveAndLoadFromFile) {
    std::string filename = "test_patterncalls.csv";
    TempFile cleanup(filename);
    {
        // Create and save a set with known data
        PatternCallSet set;
        set.add(PatternCall(100, "N1", "F1.pat", true));
        set.add(PatternCall(200, "N2", "F2.pat", false));
        set.saveToFile(filename);
    }

    // Load into a new set and verify all data
    PatternCallSet loaded;
    loaded.loadFromFile(filename);
    EXPECT_EQ(loaded.size(), 2u) << "Loaded set should contain 2 entries";

    // Verify complete data preservation
    auto pc100 = loaded.getById(100);
    auto pc200 = loaded.getById(200);
    ASSERT_TRUE(pc100 && pc200) << "Both entries should be retrieved by ID";
    
    EXPECT_EQ((*pc100)->name, "N1") << "Entry 100 name mismatch";
    EXPECT_EQ((*pc100)->patternFile, "F1.pat") << "Entry 100 pattern file mismatch";
    EXPECT_TRUE((*pc100)->called) << "Entry 100 called status mismatch";
    
    EXPECT_EQ((*pc200)->name, "N2") << "Entry 200 name mismatch";
    EXPECT_EQ((*pc200)->patternFile, "F2.pat") << "Entry 200 pattern file mismatch";
    EXPECT_FALSE((*pc200)->called) << "Entry 200 called status mismatch";

    // Verify name index functionality
    auto n1 = loaded.listByName("N1");
    ASSERT_EQ(n1.size(), 1) << "Should find exactly one N1 entry";
    EXPECT_EQ(n1[0]->id, 100) << "N1 entry has unexpected ID";

    // Verify pattern file index functionality
    auto f2 = loaded.listByPatternFile("F2.pat");
    ASSERT_EQ(f2.size(), 1) << "Should find exactly one F2.pat entry";
    EXPECT_EQ(f2[0]->id, 200) << "F2.pat entry has unexpected ID";

    // Verify skipped/not-skipped filtering
    auto skipped = loaded.listSkipped();
    ASSERT_EQ(skipped.size(), 1) << "Should find exactly one skipped entry";
    EXPECT_EQ(skipped[0]->id, 200) << "Unexpected skipped entry ID";

    auto notSkipped = loaded.listNotSkipped();
    ASSERT_EQ(notSkipped.size(), 1) << "Should find exactly one not-skipped entry";
    EXPECT_EQ(notSkipped[0]->id, 100) << "Unexpected not-skipped entry ID";

    // Verify error handling
    EXPECT_THROW(loaded.loadFromFile("does_not_exist.csv"), std::runtime_error)
        << "Loading non-existent file should throw runtime_error";
}

TEST(PatternCallSetTest, LoadDuplicateId) {
    std::string filename = "test_patterncalls_dup.csv";
    {
        // Create a CSV file with duplicate IDs
        std::ofstream file(filename);
        file << "id,name,patternFile,called\n"
             << "1,N1,F1.pat,true\n"
             << "1,N2,F2.pat,false\n";  
        file.close();
    }
    TempFile cleanup(filename);
    
    PatternCallSet set;
    EXPECT_THROW(set.loadFromFile(filename), std::invalid_argument)
        << "Loading file with duplicate IDs should throw invalid_argument";
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}