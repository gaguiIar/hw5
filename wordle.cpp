#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
void helper_generate_word(const string &in, const string &floating,
                          const set<string> &dict, set<string> &result,
                          string current, int pos, string floatLeft);

// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    set<string> result;
    helper_generate_word(in, floating, dict, result, "", 0, floating);
    return result;
}
// Define any helper functions here
void helper_generate_word(const string &in, const string &floating,
                          const set<string> &dict, set<string> &result,
                          string current, int pos, string floatLeft)
{
    if (pos == (int)in.length()) 
    {
        if (floatLeft.empty() && dict.count(current) > 0) {
            result.insert(current);
        }

        return;
    }

    if (in[pos] != '-') {
        current += in[pos];
        helper_generate_word(in, floating, dict, result, current, pos + 1, floatLeft);
        return;
    }

    for (int i = 0; i < (int)floatLeft.length(); i++) {
        char c = floatLeft[i];
        string newRemaining = floatLeft.substr(0, i) + floatLeft.substr(i + 1);
        helper_generate_word(in, floating, dict, result, current + c, pos + 1, newRemaining);
    }
    
    for (char c = 'a'; c <= 'z'; c++)
    {
        helper_generate_word(in, floating, dict, result, current + c, pos + 1, floatLeft);
    }
}
