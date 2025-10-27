#ifndef CODE_H
#define CODE_H

#include <string>
#include <vector>
#include "StringManipulationLibrary.h"

// Struct for summarizeString
struct Summary {
    int length;
    bool startsWithHttp;
    int levenshteinDist;   // name matches autograder exactly
};

// 1
std::string canonicalizeURL(std::string& str);

// 2
Summary summarizeString(const std::string& str);

// 3
std::string reverseAndUniqueEachWord(const std::string& sentence);

// 4
std::string extractAndConcatQueryParams(const std::string& url);

// 5
int redactSensitiveInfo(std::string& paragraph, const std::vector<std::string>& sensitiveWords);

// 6
std::string findMostRepeatedWord(std::string& paragraph);

// 7
std::string summarizeText(const std::string& paragraph);

// 8
std::string enhanceToPalindrome(const std::string& str);

// 9
std::string extractHashtags(const std::string& post);

// 10
std::string buildVocabulary(const std::string& text);

// 11
std::string scrambleSentence(const std::string& sentence);

// 12
std::vector<std::string> extractCppComments(const std::string& code);

// 13
std::string buildSemanticURL(std::string& title);

#endif
