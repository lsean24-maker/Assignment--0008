#include <iostream>
#include "code.h"
using namespace std;

int main() {
    string url = "   HTTPS://Example.com/Path Here ";
    cout << canonicalizeURL(url) << endl;

    Summary s = summarizeString("https://example.com");
    cout << s.length << " " << s.startsWithHttp << " " << s.levenshteinDist << endl;

    string para = "the password is secret and the code is hidden.";
    vector<string> sens = {"secret", "hidden"};
    cout << redactSensitiveInfo(para, sens) << " " << para << endl;

    cout << summarizeText("This is the first sentence. Here is one with lots of vowels. And this is the last.") << endl;

    string title = " Hello World! ";
    cout << buildSemanticURL(title) << endl;
}
