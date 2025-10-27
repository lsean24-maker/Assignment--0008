#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "code.h"








TEST_CASE("Test01: canonicalizeURL Test", "[5 points]") {
    std::string url1 = "  HTTP://www.Example.com/page ";
    REQUIRE(canonicalizeURL(url1) == "http%3A%2F%2Fwww.example.com%2Fpage");

    std::string url2 = "https://GoOgle.com";
    REQUIRE(canonicalizeURL(url2) == "https%3A%2F%2Fgoogle.com");
}

TEST_CASE("Test02: summarizeString Test", "[5 points]") {
    Summary summary1 = summarizeString("httpExample");
    REQUIRE(summary1.length == 11);
    REQUIRE(summary1.startsWithHttp == true);
    REQUIRE(summary1.levenshteinDist == 5);

    Summary summary = summarizeString("test string");
    REQUIRE(summary.length == 11);
    REQUIRE(summary.startsWithHttp == false);
    REQUIRE(summary.levenshteinDist == 10);
}

TEST_CASE("Test03: reverseAndUniqueEachWord Test", "[5 points]") {
    REQUIRE(reverseAndUniqueEachWord("hello world") == "oleh dlrow");
    REQUIRE(reverseAndUniqueEachWord("apple juice") == "elpa eciuj");
    REQUIRE(reverseAndUniqueEachWord("apple banana") == "elpa nab");
}

TEST_CASE("Test04: extractAndConcatQueryParams Test", "[5 points]") {
    REQUIRE(extractAndConcatQueryParams("http://example.com?name=John&age=30") == "John30");
    REQUIRE(extractAndConcatQueryParams("http://test.com?id=5&code=A123") == "5A123");
}

TEST_CASE("Test05: redactSensitiveInfo Test", "[5 points]") {
    std::string paragraph = "Sensitive information about John and password.";
    std::vector<std::string> words = { "John", "password" };
    REQUIRE(redactSensitiveInfo(paragraph, words) == 2);
    REQUIRE(paragraph == "Sensitive information about REDACTED and REDACTED.");
}

TEST_CASE("Test06: findMostRepeatedWord Test", "[5 points]") {
    std::string paragraph = "apple orange apple banana apple";
    REQUIRE(findMostRepeatedWord(paragraph) == "apple");

    paragraph = "cat dog cat mouse dog";
    REQUIRE(findMostRepeatedWord(paragraph) == "cat");  // Assuming "cat" comes first in case of tie
}

TEST_CASE("Test07: summarizeText Test", "[10 points]") {
    std::string paragraph = "This is the first sentence. Here is one with lots of vowels. Another one. One more. And this is the last.";
    REQUIRE(summarizeText(paragraph) == "This is the first sentence. Here is one with lots of vowels. And this is the last.");
}

TEST_CASE("Test08: Palindrome Enhancer", "[10 points]") {
    std::string input = "race";
    std::string result = enhanceToPalindrome(input);
    REQUIRE(result == "Racecar");

    input = "madam";
    result = enhanceToPalindrome(input);
    REQUIRE(result == "Madam");
}

TEST_CASE("Test09: Hashtag Extractor", "[10 points]") {
    std::string post = "Check this out #cool #awesome #fun";
    std::string result = extractHashtags(post);
    REQUIRE(result == "#cool,#awesome,#fun");

    post = "No hashtags here";
    result = extractHashtags(post);
    REQUIRE(result == "");
}

TEST_CASE("Test10: Vocabulary Builder", "[10 points]") {
    std::string text = "apple banana orange banana apple";
    std::string result = buildVocabulary(text);
    REQUIRE(result == "apple,banana,orange");
}

TEST_CASE("Test11: Sentence Scrambler", "[10 points]") {
    std::string sentence = "hello world";
    std::string result = scrambleSentence(sentence);
    REQUIRE(result != "hello world");  // Result should be scrambled but same word structure

    sentence = "test case";
    result = scrambleSentence(sentence);
    REQUIRE(result != "test case");
}

TEST_CASE("Test12: Code Comment Extractor", "[10 points]") {
    std::string code = "// This is a comment\nint main() { /* Another comment */ return 0; }";
    std::vector<std::string> result = extractCppComments(code);
    REQUIRE(result.size() == 2);
    REQUIRE(result[0] == "// This is a comment");
    REQUIRE(result[1] == "/* Another comment */");
}


TEST_CASE("Test 13: Semantic URL Builder", "[10 points]") {
    std::string title = "My Awesome Web Page";
    std::string result = buildSemanticURL(title);
    REQUIRE(result == "my-awesome-web-page");  // First part: lowercase and hyphenated

    title = "C++ Programming Tips & Tricks";
    result = buildSemanticURL(title);
    REQUIRE(result == "c%2B%2B-programming-tips-%26-tricks");  // Includes URL encoding for '++' and '&'

    title = "  Hello World! ";
    result = buildSemanticURL(title);
    REQUIRE(result == "hello-world%21");  // URL encoded for '!', trimmed spaces
}