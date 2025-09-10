#include <iostream>
#include <string>
using namespace std;

// Decrypt using substitution key
string substitution_decrypt(const string& encrypted, const string& key) {
    string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string result = encrypted;

    for (char& c : result) {
        if (isalpha(c)) {
            size_t pos = key.find(toupper(c));
            if (pos != string::npos) {
                c = isupper(c) ? alphabet[pos] : tolower(alphabet[pos]);
            }
        }
    }
    return result;
}

int main() {
    string encrypted_message;
    string key;

    cout << "Enter encrypted message: ";
    cin >> encrypted_message;

    cout << "Enter substitution key (26 letters A–Z shuffled): ";
    cin >> key;

    string decrypted = substitution_decrypt(encrypted_message, key);
    cout << "Decrypted message: " << decrypted << endl;
    cout << "Flag format: flag{" << decrypted << "}" << endl;

    return 0;
}