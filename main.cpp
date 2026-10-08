#include <iostream>
#include <sstream>
#include <vector>
#include <set>
#include <fstream>
#include <limits>
#include <algorithm>
#include <filesystem>

using namespace std;

//For the fixing typos function to work properly make a "dictionary.txt" file in the cmake-build-debug folder
//and add words in the following format:
//word1
//word2
//word3
//word4
//word5
//You can add words to this dictionary file whenever you want.


// ------------------ Utility Functions ------------------

bool isBlank(const string &s) {
    for (char c : s) {
        if (!isspace(c))
            return false;
    }
    return true;
}

vector<string> splitWords(const string &s) {
    stringstream ss(s);
    vector<string> words;
    string word;

    while (ss >> word) {
        words.push_back(word);
    }
    return words;
}

// ------------------ Feature Functions ------------------

string reverseWords(const string &s) {
    vector<string> words = splitWords(s);
    string result;

    for (int i = words.size() - 1; i >= 0; i--) {
        result += words[i];
        if (i != 0) result += " ";
    }
    return result;
}

int countWords(const string &s) {
    return splitWords(s).size();
}

string removeDuplicateWords(const string &s) {
    vector<string> words = splitWords(s);
    set<string> seen;
    string result;

    int originalCount = words.size();
    int uniqueCount = 0;

    for (const string &w : words) {
        if (seen.insert(w).second) {  // newly inserted
            if (!result.empty()) result += " ";
            result += w;
            uniqueCount++;
        }
    }

    int removed = originalCount - uniqueCount;

    return "Without duplicate words: " + result +
           "\nDuplicate words removed: " + to_string(removed);
}


string checkPalindrome(const string &s) {
    string cleaned;

    // Remove spaces and lowercase
    for (char c : s) {
        if (!isspace(c)) cleaned += tolower(c);
    }

    string reversed = cleaned;
    reverse(reversed.begin(), reversed.end());

    if (cleaned == reversed) {
        return "Palindrome: YES\nPalindrome string: " + cleaned;
    } else {
        return "Palindrome: NO";
    }
}


string reverseCharacters(const string &s) {
    vector<string> words = splitWords(s);
    string result;

    for (int i = 0; i < words.size(); i++) {
        string w = words[i];
        reverse(w.begin(), w.end());

        result += w;
        if (i < words.size() - 1) result += " ";

    }

    return result;
}


void saveToFile(const string &input, const string &result) {
    string filename = "output.txt";
    ofstream file(filename);

    if (!file) {
        cout << "Error: Could not open file.\n";
        return;
    }

    file << "Input: " << input << "\n";
    file << "Output: " << result << "\n";

    file.close();

    std::filesystem::path fullPath = std::filesystem::absolute(filename);
    cout << "Saved to: " << fullPath.string() << "\n\n";
}




// ------------------ Input Handling ------------------

string getValidSentence() {
    string input;

    while (true) {
        cout << "Enter a sentence: ";
        getline(cin, input);

        if (!isBlank(input)) {
            return input;
        }

        cout << "Input was blank. Please try again.\n";
    }
}

//-------------------Reversing Characters and Words-------------------

string reverseWordsAndCharacters(const string &s) {
    vector<string> words = splitWords(s);
    string result;

    // Reverse the order of words
    reverse(words.begin(), words.end());

    // Reverse characters inside each word
    for (int i = 0; i < words.size(); i++) {
        string w = words[i];
        reverse(w.begin(), w.end());

        result += w;
        if (i < words.size() - 1) result += " ";
    }

    return result;
}



//---------------------Fix Typos-----------------------------
int levenshtein(const string &a, const string &b) {
    int n = a.size();
    int m = b.size();

    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i <= n; i++) dp[i][0] = i;
    for (int j = 0; j <= m; j++) dp[0][j] = j;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;

            dp[i][j] = min({
                dp[i - 1][j] + 1,     // deletion
                dp[i][j - 1] + 1,     // insertion
                dp[i - 1][j - 1] + cost // substitution
            });
        }
    }

    return dp[n][m];
}
vector<string> dictionary;

void loadDictionary() {
    ifstream file("dictionary.txt");
    string word;

    while (file >> word) {
        dictionary.push_back(word);
    }
}
//---------------------Fix Word--------------------
string fixWord(const string &word) {
    string bestMatch = word;
    int bestDistance = INT_MAX;

    for (const string &dictWord : dictionary) {
        int dist = levenshtein(word, dictWord);

        if (dist < bestDistance) {
            bestDistance = dist;
            bestMatch = dictWord;
        }
    }

    // Only fix if distance is small (1–2 edits)
    if (bestDistance <= 2) {
        return bestMatch;
    }

    return word; // leave unchanged if too different
}
//-------------------Fix Sentences--------------------------
string fixTypos(const string &s) {
    vector<string> words = splitWords(s);
    string result;
    int fixes = 0;

    for (int i = 0; i < words.size(); i++) {
        string corrected = fixWord(words[i]);

        if (corrected != words[i]) fixes++;

        result += corrected;
        if (i < words.size() - 1) result += " ";
    }

    result += "\nTypos fixed: " + to_string(fixes);
    return result;
}

//---------------Does All Operations----------------


string doAllOperations(const string &s) {
    string result;

    // Reverse words
    string revWords = reverseWords(s);

    // Count words
    int count = countWords(s);

    // Remove duplicates
    string noDup = removeDuplicateWords(s);

    // Palindrome check
    string pal = checkPalindrome(s);

    // Reverse characters (per word)
    string revChars = reverseCharacters(s);

    // Reverse words AND characters
    string revBoth = reverseWordsAndCharacters(s);
    // Fix typos
    string fixedTypos = fixTypos(s);

    // Build final multi‑section output
    result += "=== All Operations ===\n";
    result += "Original Input: " + s + "\n\n";

    result += "1. Reverse Words:\n" + revWords + "\n\n";
    result += "2. Word Count:\n" + to_string(count) + "\n\n";
    result += "3. Remove Duplicate Words:\n" + noDup + "\n\n";
    result += "4. Palindrome Check:\n" + pal + "\n\n";
    result += "5. Reverse Characters:\n" + revChars + "\n\n";
    result += "6. Reverse Words AND Characters:\n" + revBoth + "\n\n";
    result += "7. Fix Typos:\n" + fixedTypos + "\n\n";

    return result;
}




// ------------------ Main Menu ------------------

int main() {
    loadDictionary();
    int choice;

    do {
        cout << "=============================\n";
        cout << "           MAIN MENU\n";
        cout << "=============================\n";
        cout << "1. Reverse words\n";
        cout << "2. Count words\n";
        cout << "3. Remove duplicate words\n";
        cout << "4. Check palindrome\n";
        cout << "5. Reverse characters\n";
        cout << "6. Reverse words AND characters\n";
        cout << "7. Fix typos in sentences/words\n";
        cout << "8. Do all operations\n";
        cout << "9. Save last result to external file\n";
        cout << "10. Exit\n";
        cout << "Choose an option: ";

        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n";

        static string lastResult = "";
        static string lastInput = "";


        switch (choice) {
            case 1: {
                string s = getValidSentence();
                lastInput = s;                // <-- store input
                lastResult = reverseWords(s); // <-- store output
                cout << "Reversed words: " << lastResult << "\n\n";
                break;
            }
            case 2: {
                string s = getValidSentence();
                lastInput = s;
                int count = countWords(s);
                lastResult = "Word count: " + to_string(count);
                cout << lastResult << "\n\n";
                break;
            }
            case 3: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = removeDuplicateWords(s);
                cout << lastResult << "\n\n";
                break;
            }
            case 4: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = checkPalindrome(s);
                cout << lastResult << "\n\n";
                break;
            }
            case 5: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = reverseCharacters(s);
                cout << "Reversed characters: " << lastResult << "\n\n";
                break;
            }

            case 6: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = reverseWordsAndCharacters(s);
                cout << "Reversed words AND characters: " << lastResult << "\n\n";
                break;
            }
            case 7: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = fixTypos(s);
                cout << lastResult << "\n\n";
                break;
            }
            case 8: {
                string s = getValidSentence();
                lastInput = s;
                lastResult = doAllOperations(s);
                cout << lastResult << "\n";
                break;
            }
            case 9: {
                if (lastResult.empty()) {
                    cout << "No result to save yet.\n\n";
                } else {
                    saveToFile(lastInput, lastResult);  // <-- uses remembered input
                }
                break;
            }
            case 10:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n\n";
        }

    } while (choice != 10);

    return 0;
}
