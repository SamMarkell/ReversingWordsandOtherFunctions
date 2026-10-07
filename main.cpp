#include <iostream>
#include <sstream>
#include <vector>
#include <set>
#include <fstream>
#include <limits>
#include <algorithm>
#include <filesystem>

using namespace std;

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

    // Build final multi‑section output
    result += "=== All Operations ===\n";
    result += "Original Input: " + s + "\n\n";

    result += "1. Reverse Words:\n" + revWords + "\n\n";
    result += "2. Word Count:\n" + to_string(count) + "\n\n";
    result += "3. Remove Duplicate Words:\n" + noDup + "\n\n";
    result += "4. Palindrome Check:\n" + pal + "\n\n";
    result += "5. Reverse Characters:\n" + revChars + "\n\n";
    result += "6. Reverse Words AND Characters:\n" + revBoth + "\n\n";

    return result;
}



// ------------------ Main Menu ------------------

int main() {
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
        cout << "7. Do all operations\n";
        cout << "8. Save last result to external file\n";
        cout << "9. Exit\n";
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
                lastResult = doAllOperations(s);
                cout << lastResult << "\n";
                break;
            }
            case 8: {
                if (lastResult.empty()) {
                    cout << "No result to save yet.\n\n";
                } else {
                    saveToFile(lastInput, lastResult);  // <-- uses remembered input
                }
                break;
            }
            case 9:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice. Please try again.\n\n";
        }

    } while (choice != 9);

    return 0;
}
