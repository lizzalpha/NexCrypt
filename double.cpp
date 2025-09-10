#include <iostream>
#include <string>
using namespace std;

// Undo the reversed alphabet substitution
string reverse_substitution(const string& text) {
    string result = text;
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string rev = "ZYXWVUTSRQPONMLKJIHGFEDCBA";

    for (char &c : result) {
        if (isalpha(c)) {
            size_t pos = rev.find(toupper(c));
            if (pos != string::npos) {
                c = isupper(c) ? alphabet[pos] : tolower(alphabet[pos]);
            }
        }
    }
    return result;
}

// Undo Caesar shift (brute-force all possibilities)
string caesar_decrypt(const string& text, int shift) {
    string result = text;
    for (char &c : result) {
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            c = base + (c - base - shift + 26) % 26;
        }
    }
    return result;
}

int main() {
    string encrypted_message;
    cout << "Enter encrypted message: ";
    cin >> encrypted_message;

    // Step 1: reverse substitution
    string after_sub = reverse_substitution(encrypted_message);

    cout << "\nTrying all Caesar shifts (1–25):\n";
    for (int shift = 1; shift <= 25; shift++) {
        string candidate = caesar_decrypt(after_sub, shift);
        cout << "Shift " << shift << " → " << candidate << endl;
    }

    return 0;
}