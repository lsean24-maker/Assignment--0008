#include "code.h"
#include <algorithm>
#include <cctype>
#include <map>
#include <random>
#include <set>

using namespace std;

// 1. Canonicalize URL
string canonicalizeURL(string& str) {
    trim(str);
    str = toLowerCase(str);
    urlEncode(str);
    return str;
}

// 2. Summarize String
Summary summarizeString(const string& str) {
    Summary s;
    s.length = static_cast<int>(str.size());
    s.startsWithHttp = startsWith(str, "http");
    s.levenshteinDist = levenshteinDistance(str, "example");
    return s;
}

// 3. Reverse and Unique Each Word
string reverseAndUniqueEachWord(const string& sentence) {
    vector<string> words = split(sentence, ' ');
    for (auto& w : words) {
        removeDuplicates(&w);
        reverse(&w);
    }
    return join(words, " ");
}

// 4. Extract and Concat Query Params
string extractAndConcatQueryParams(const string& url) {
    vector<string> parts = split(url, '?');
    if (parts.size() < 2) return "";
    vector<string> queries = split(parts[1], '&');
    string result;
    for (auto& q : queries) {
        vector<string> pair = split(q, '=');
        if (pair.size() == 2) result += pair[1];
    }
    return result;
}

// 5. Redact Sensitive Info
int redactSensitiveInfo(string& paragraph, const vector<string>& sensitiveWords) {
    vector<string> words = split(paragraph, ' ');
    int count = 0;
    for (auto& w : words) {
        string clean = w;
        while (!clean.empty() && ispunct(clean.back()))
            clean.pop_back();

        for (auto& s : sensitiveWords) {
            if (toLowerCase(clean) == toLowerCase(s)) {
                w = "REDACTED";
                count++;
                break;
            }
        }
    }
    paragraph = join(words, " ");
    return count;
}

// 6. Most Repeated Word
string findMostRepeatedWord(string& paragraph) {
    vector<string> words = split(toLowerCase(paragraph), ' ');
    map<string, int> freq;
    for (auto& w : words) freq[w]++;
    string most;
    int maxCount = 0;
    for (auto& [w, c] : freq)
        if (c > maxCount) { most = w; maxCount = c; }
    return most;
}

// 7. Text Summarizer
string summarizeText(const string& paragraph) {
    vector<string> sentences = split(paragraph, '.');
    if (sentences.empty()) return "";
    string first = sentences.front();
    string last = sentences.back();

    int maxV = -1;
    string most;
    for (auto s : sentences) {
        int v = countVowels(s);
        if (v > maxV) { maxV = v; most = s; }
    }
    trim(first);
    trim(most);
    trim(last);
    return first + ". " + most + ". " + last + ".";
}

// 8. Palindrome Enhancer
string enhanceToPalindrome(const string& str) {
    string lower = toLowerCase(str);
    if (isPalindrome(lower))
        return toTitleCase(lower);

    string temp = lower;
    for (size_t i = 0; i < lower.size(); ++i) {
        string suffix = lower.substr(0, i);
        string combined = lower + string(suffix.rbegin(), suffix.rend());
        if (isPalindrome(combined))
            return toTitleCase(combined);
    }
    return toTitleCase(lower + string(lower.rbegin(), lower.rend()));
}

// 9. Hashtag Extractor
string extractHashtags(const string& post) {
    vector<string> tokens = split(post, ' ');
    vector<string> tags;
    for (auto& t : tokens)
        if (!t.empty() && t[0] == '#') tags.push_back(t);
    return join(tags, ",");
}

// 10. Vocabulary Builder
string buildVocabulary(const string& text) {
    vector<string> words = split(toLowerCase(text), ' ');
    set<string> unique(words.begin(), words.end());
    vector<string> sorted(unique.begin(), unique.end());
    sort(sorted.begin(), sorted.end());
    return join(sorted, ",");
}

// 11. Sentence Scrambler
string scrambleSentence(const string& sentence) {
    vector<string> words = split(sentence, ' ');
    random_device rd;
    mt19937 gen(rd());
    for (auto& w : words)
        shuffle(w.begin(), w.end(), gen);
    return join(words, " ");
}

// 12. Code Comment Extractor
vector<string> extractCppComments(const string& code) {
    vector<string> comments;
    vector<int> linePos = findAll(code, "//");
    for (auto i : linePos) {
        size_t end = code.find('\n', i);
        comments.push_back(code.substr(i, end - i));
    }
    vector<int> blockPos = findAll(code, "/*");
    for (auto i : blockPos) {
        size_t end = code.find("*/", i);
        if (end != string::npos)
            comments.push_back(code.substr(i, end + 2 - i));
    }
    return comments;
}

// 13. Semantic URL Builder
string buildSemanticURL(string& title) {
    trim(title);
    title = toLowerCase(title);
    replaceAll(&title, " ", "-");
    urlEncode(title);
    return title;
}





