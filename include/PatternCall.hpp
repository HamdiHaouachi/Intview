#pragma once

#include <string>

/**
 * Class Represents an immutable Pattern Call tuple.
 *
 * Fields:
 *   - id: Unique integer identifier.
 *   - name: User-defined name for the pattern call.
 *   - patternFile: Project-relative path to the pattern file.
 *   - called: Flag indicating whether the pattern should be called.
 *
 * All members are const to guarantee immutability.
 */
class PatternCall {
public:
    const int id;
    const std::string name;
    const std::string patternFile;
    const bool called;

    PatternCall(int id,
                std::string name,
                std::string patternFile,
                bool called)
        : id(id),
          name(std::move(name)),
          patternFile(std::move(patternFile)),
          called(called)
    {}

    ~PatternCall() = default;

    PatternCall(const PatternCall&) = default;
    PatternCall(PatternCall&&) = default;
    PatternCall& operator=(const PatternCall&) = delete;
    PatternCall& operator=(PatternCall&&) = delete;
};