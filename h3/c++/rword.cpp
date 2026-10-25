#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

string reverseWords(string s) {
    stringstream ss(s);
    string word;
    vector<string> words;
    while (ss >> word) words.push_back(word);  

    int l = 0, r = (int)words.size() - 1;
    while (l < r) swap(words[l++], words[r--]);

    string ans;
    for (int i = 0; i < (int)words.size(); ++i) {
        if (i) ans += " ";
        ans += words[i];
    }
    return ans;
}

int main() {
    string s;
    getline(cin, s);
    cout << reverseWords(s) << endl;
}