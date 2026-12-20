
// Partner 3 - Predictive Text Engine
//   It has two main functions of my part:
//     1. completePrefix : finishes a half-typed word, e.g. "qu" -> queen, quick
//     2. backoffScore   : gives a score to a possible next word, e.g. after
//                         "the queen" how likely is "said"?
//   The text and table in main() are a tiny hand-made model,that i used for testing
//   until the real tokenizer (Partner 1) and model (Partner 2) are ready.


#include <algorithm>   // lower_bound (binary search), sort, unique
#include <iostream>  )
#include <map>         // map (the counting table)
#include <sstream>     // istringstream (cuts a string into words)
#include <string>      
#include <vector>      


// THE COUNTING TABLE
// A map of maps.
//     table["queen"]["said"] = 2   means "said" came right after "queen" 2 times.
// The row name is either 1 word ("queen") or 2 words joined by a space
// ("the queen"). Two kinds of rows let us look at a short OR a longer context.
// 'using Table = ...' is only a short name so we don't repeat the long type.

using Table = std::map<std::string, std::map<std::string, int>>;


// buildTable basically fills the notebook from the list of words.
// For every word, it adds one tally to:
//   - the row of the 1 word before it
//   - the row of the 2 words before it
// Example: at "said" in "the queen said":
//   table["queen"]["said"]++   and   table["the queen"]["said"]++
// Time: O(n log V) with std::map (n = number of words, V = different words),
// because each map lookup costs O(log size).

Table buildTable(const std::vector<std::string>& words) {
    Table table;
    for (size_t i = 0; i < words.size(); ++i) {
        // i >= 1 means "there is at least 1 word before this one"
        if (i >= 1) table[words[i - 1]][words[i]]++;
        // i >= 2 means "there are at least 2 words before this one"
        if (i >= 2) table[words[i - 2] + " " + words[i - 1]][words[i]]++;
    }
    return table;
}


// buildVocab: makes the list of different words, sorted A to Z.
// completePrefix NEEDS a sorted list, because binary search only works on
// sorted data.
//   copy the words
//   sort them, so equal words sit side by side
//   std::unique packs the different words at the front and tells us
//           where they end (it removes only NEIGHBOUR repeats, that is why we
//           sort first). erase then cuts off the leftover junk at the end.
// O(n log n) for the sort.

std::vector<std::string> buildVocab(const std::vector<std::string>& words) {
    std::vector<std::string> vocab = words;
    std::sort(vocab.begin(), vocab.end());                               // sort A to Z
    vocab.erase(std::unique(vocab.begin(), vocab.end()), vocab.end());
    return vocab;
}


// rowTotal: adds up all the counts in one row of the table.
// Needed for the score formula:  score = count / total.
// Example: row "said" = {goodbye: 1, hello: 2}  ->  total = 3.
// Time: O(k), k = number of different words in that row.

int rowTotal(const std::map<std::string, int>& row) {
    int total = 0;                                  // running total starts at 0
    for (const auto& item : row) total += item.second;   // item.second = the count... item.first is the word (goodbye).
                                                         //item.second is the count(1).
    return total;
}


// FUNCTION 1: completePrefix
// Input : vocab  = sorted list of known words
//         prefix = letters typed so far, e.g. "qu"
// Output: every known word that starts with the prefix
//

//  - The list is SORTED, so all words with the same prefix sit in ONE block.
//  - lower_bound is a binary search: it halves the search area each step,
//    so finding the start costs O(log n), not O(n).
//  - Then we walk right through the block of m matches: O(m).
//  - Total: O(log V + m).

std::vector<std::string> completePrefix(const std::vector<std::string>& vocab,
    const std::string& prefix) {
    std::vector<std::string> result;   // the answer list we fill and return

    // STEP 1: binary search.
    // 'it' is  pointing at the FIRST word that is not smaller
    // than the prefix. Example: prefix "qu" -> points on "queen".
    auto it = std::lower_bound(vocab.begin(), vocab.end(), prefix);

    while (it != vocab.end() && it->compare(0, prefix.size(), prefix) == 0) {
        result.push_back(*it);   // *it = the word under the finger; store it
        ++it;                    // move the finger to the next word
    }
    // The loop stops at the first word that does not match. Because the list
    // is sorted, no later word can match either.

    return result;
}

// FUNCTION 2: backoffScore
// Input : table = the counting notebook
//         w1, w2 = the two previous words (w2 is the most recent)
//         word   = the candidate next word we want to score

//
// working of ("backoff")
//   1. Try the longer context (last 2 words). If seen, score = count / total.
//   2. If not seen, BACK OFF to the shorter context (last 1 word) and
//      multiply by a penalty of 0.4, because less context = weaker evidence.
//   3. If still nothing, score = 0.
//

//  - 0.4 is a tunable constant from the stupid backoff method. Any number
//    between 0 and 1 follows the same idea (I tried 0.3 and 0.7 as well).
//  - Time: O(log V) per lookup with std::map, plus O(k) for rowTotal.
// =====================================================================
double backoffScore(const Table& table,
    const std::string& w1, const std::string& w2,
    const std::string& word) {
    const double PENALTY = 0.4;   // the backoff penalty

    // TRY 1: the last TWO words as the context (row name "w1 w2").
    auto row2 = table.find(w1 + " " + w2);      // find the row; end() = not found
    if (row2 != table.end()) {                  // the row exists
        auto cell = row2->second.find(word);    // look for our word inside the row
        if (cell != row2->second.end())         // the word exists in that row
            // score = count / total  (static_cast makes it a decimal division)
            return static_cast<double>(cell->second) / rowTotal(row2->second);
    }

    // TRY 2 (BACKOFF): only the last ONE word as the context (row name "w2").
    auto row1 = table.find(w2);
    if (row1 != table.end()) {
        auto cell = row1->second.find(word);
        if (cell != row1->second.end())
            // same formula, but multiplied by the penalty
            return PENALTY * cell->second / rowTotal(row1->second);
    }

    return 0.0;   // TRY 3: nothing found, score 0
}

//test the functions... not the real model 
int main() {
    //supposed string
    std::string text = "the queen said hello the queen said goodbye the quick fox said hello";

    // Cut the text into words. 'in >> w' reads one word at a time (stops at a space).
    std::vector<std::string> words;
    std::istringstream in(text);
    std::string w;
    while (in >> w) words.push_back(w);

    Table table = buildTable(words);                    // the counting notebook
    std::vector<std::string> vocab = buildVocab(words); // sorted list of different words

    // ---- Test function 1 ----
    // Expected: qu -> queen quick | th -> the | s -> said | z -> no matches
    std::cout << "=== Function 1: completePrefix ===\n";
    for (std::string prefix : {"qu", "th", "s", "z"}) {
        std::cout << "'" << prefix << "' ->";
        std::vector<std::string> found = completePrefix(vocab, prefix);
        if (found.empty()) std::cout << " (no matches)";
        for (const auto& f : found) std::cout << " " << f;
        std::cout << "\n";
    }

    // ---- Test function 2 ----
    // Expected: 1, 0.4, 0, 0.5, 0.266667
    std::cout << "\n=== Function 2: backoffScore ===\n";
    // "the queen" was followed by "said" 2 of 2 times -> 2/2 = 1
    std::cout << "the queen -> said     : " << backoffScore(table, "the", "queen", "said") << "\n";
    // "purple queen" never seen -> back off to "queen": 2/2 * 0.4 = 0.4
    std::cout << "purple queen -> said  : " << backoffScore(table, "purple", "queen", "said") << "\n";
    // "hello" never followed "the queen" or "queen" -> 0
    std::cout << "the queen -> hello    : " << backoffScore(table, "the", "queen", "hello") << "\n";
    // "queen said" was followed by hello 1 of 2 times -> 0.5
    std::cout << "queen said -> hello   : " << backoffScore(table, "queen", "said", "hello") << "\n";
    // "purple said" never seen -> back off to "said": 2/3 * 0.4 = 0.266667
    std::cout << "purple said -> hello  : " << backoffScore(table, "purple", "said", "hello") << "\n";
}