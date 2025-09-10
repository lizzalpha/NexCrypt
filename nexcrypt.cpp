#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <algorithm>
#include <memory>
#include <iomanip>
#include <limits>
#include <fstream>
#include <sstream>
#include <chrono>
#include <map>
#include <cmath>
#include <random>

using namespace std;

// Forward declaration
void clearScreen();
int get_valid_integer_input(const string& prompt, int min, int max);

// Helper function to get current timestamp
string getCurrentTimestamp() {
    auto now = chrono::system_clock::now();
    time_t now_c = chrono::system_clock::to_time_t(now);
    stringstream ss;
    ss << put_time(localtime(&now_c), "%Y-%m-%d %X");
    return ss.str();
}

// User data structure to handle persistence
class User {
public:
    string username;
    string password;
    int easy_score = 0;
    int medium_score = 0;
    int hard_score = 0;
    int total_score = 0;
    int login_count = 0;
    string last_login_time;

    // Default constructor for creating new users
    User(const string& user, const string& pass)
        : username(user), password(pass), easy_score(0), medium_score(0), hard_score(0), total_score(0), login_count(1), last_login_time(getCurrentTimestamp()) {}
    
    // Constructor for loading from file
    User(const string& user, const string& pass, int easy, int medium, int hard, int total, int loginc, const string& last_login)
        : username(user), password(pass), easy_score(easy), medium_score(medium), hard_score(hard), total_score(total), login_count(loginc), last_login_time(last_login) {}
};

// Global variables for the current user and all users
User* current_user = nullptr;
vector<User> all_users;

// File I/O functions
void save_users_to_file() {
    ofstream file("users.txt");
    if (!file.is_open()) {
        cout << "Error: Could not save user data.\n";
        return;
    }
    for (const auto& user : all_users) {
        file << user.username << "|" << user.password << "|"
             << user.easy_score << "|" << user.medium_score << "|"
             << user.hard_score << "|" << user.total_score << "|"
             << user.login_count << "|" << user.last_login_time << "\n";
    }
    file.close();
}

void load_users_from_file() {
    all_users.clear();
    ifstream file("users.txt");
    if (!file.is_open()) {
        return; // File doesn't exist, will be created on first save
    }
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string user, pass, easy_s, medium_s, hard_s, total_s, login_c, last_login_t;
        getline(ss, user, '|');
        getline(ss, pass, '|');
        getline(ss, easy_s, '|');
        getline(ss, medium_s, '|');
        getline(ss, hard_s, '|');
        getline(ss, total_s, '|');
        getline(ss, login_c, '|');
        getline(ss, last_login_t);
        all_users.emplace_back(user, pass, stoi(easy_s), stoi(medium_s), stoi(hard_s), stoi(total_s), stoi(login_c), last_login_t);
    }
    file.close();
}

// Base class for all games
class Game {
public:
    virtual bool play(int& score) = 0;
    virtual string getName() const = 0;
    virtual ~Game() {}
};

// Easy: Caesar Cipher
class CaesarCipher : public Game {
private:
    string original_message;
    string encrypted_message;
    int shift;
    const string messages[3] = {"EASYFLAG", "SIMPLECODE", "BASICPUZZLE"};

    string encrypt(const string& message, int shift) {
        string result = message;
        for (char& c : result) {
            if (isalpha(c)) {
                char base = isupper(c) ? 'A' : 'a';
                c = base + (c - base + shift) % 26;
            }
        }
        return result;
    }

    string decrypt(const string& message, int shift) {
        return encrypt(message, 26 - (shift % 26));
    }

public:
    CaesarCipher() {
        srand(static_cast<unsigned>(time(nullptr)));
        original_message = messages[rand() % 3];
        shift = rand() % 10 + 1; // Smaller shift for easy
        encrypted_message = encrypt(original_message, shift);
    }

    string getName() const override { return "Caesar Cipher"; }

    bool play(int& score) override {
        int attempts = 0;
        const int max_attempts = 6;
        string flag = "flag{" + original_message + "}";

        cout << "\nEasy: Caesar Cipher Challenge\n";
        cout << "Encrypted message: " << encrypted_message << "\n";
        cout << "Guess the shift (1-10) to find the flag (format: flag{message}).\n";
        cout << "You have " << max_attempts << " attempts.\n";

        while (attempts < max_attempts) {
            cout << "\nAttempt " << attempts + 1 << "/" << max_attempts << "\n";
            string input;
            cout << "Enter your guess for the shift (1-10) or type 'back' to exit: ";
            getline(cin, input);

            if (input == "back") {
                return false;
            }

            int guess;
            try {
                guess = stoi(input);
            } catch (...) {
                cout << "Invalid input! Enter a number between 1 and 10 or 'back'.\n";
                continue;
            }

            if (guess < 1 || guess > 10) {
                cout << "Invalid shift! Enter a number between 1 and 10.\n";
                continue;
            }

            string attempt = decrypt(encrypted_message, guess);
            cout << "Decrypted message: " << attempt << "\n";
            
            cout << "Enter the flag: ";
            string input_flag;
            getline(cin, input_flag);

            if (input_flag == flag) {
                cout << "Correct! You got the flag: " << flag << "\n";
                cout << "You earned 10 points!\n";
                score += 10;
                return true;
            } else {
                cout << "Wrong! Next try!\n";
                attempts++;
                if (attempts < max_attempts) {
                    size_t reveal_pos = rand() % original_message.length();
                    cout << "Hint: The letter at position " << reveal_pos + 1 
                         << " is '" << original_message[reveal_pos] << "'.\n";
                } else {
                    cout << "Game Over! The flag was: " << flag << "\n";
                    return false;
                }
            }
        }
        return false;
    }
};

// Easy: Base64 Flag Hunt
class Base64FlagHunt : public Game {
private:
    string original_message;
    string encoded_message;
    string binary_string;
    map<string, string> challenges = {
        {"BASE64ISFUN", "QkFTRTY0SVNGVU4="},
        {"CRYPTOISCOOL", "Q1JZUFRPSVNDT09M"},
        {"ENCODEANDDECODE", "RU5DT0RFQU5EREVDT0RF"}
    };

    string text_to_binary(const string& text) {
        string binary;
        for (char c : text) {
            string binary_char;
            for (int i = 7; i >= 0; --i) {
                binary_char += ((c >> i) & 1) ? '1' : '0';
            }
            binary += binary_char + " ";
        }
        return binary;
    }

public:
    Base64FlagHunt() {
        srand(static_cast<unsigned>(time(nullptr)));
        auto it = challenges.begin();
        advance(it, rand() % challenges.size());
        original_message = it->first;
        encoded_message = it->second;
        binary_string = text_to_binary(original_message);
    }

    string getName() const override { return "Base64 Flag Hunt"; }

    bool play(int& score) override {
        int attempts = 0;
        const int max_attempts = 6;
        string flag = "flag{" + original_message + "}";

        cout << "\nEasy: Base64 Flag Hunt\n";
        cout << "The flag is hidden in a Base64 string that encodes a message. Decode the Base64 to get a binary string, then convert the binary to ASCII text.\n";
        cout << "Encoded message (Base64): " << encoded_message << "\n";
        cout << "You have " << max_attempts << " attempts.\n";

        while (attempts < max_attempts) {
            cout << "\nAttempt " << attempts + 1 << "/" << max_attempts << "\n";
            cout << "Enter the decoded flag (format: flag{message}) or type 'back' to exit: ";
            string guess;
            getline(cin, guess);

            if (guess == "back") {
                return false;
            }

            if (guess == flag) {
                cout << "Correct! You got the flag: " << flag << "\n";
                cout << "You earned 10 points!\n";
                score += 10;
                return true;
            } else {
                cout << "Wrong! Next try!\n";
                attempts++;
                if (attempts < max_attempts) {
                    size_t reveal_pos = rand() % original_message.length();
                    cout << "Hint: The letter at position " << reveal_pos + 1 
                         << " is '" << original_message[reveal_pos] << "'.\n";
                } else {
                    cout << "Game Over! The flag was: " << flag << "\n";
                    return false;
                }
            }
        }
        return false;
    }
};

// Medium: brute force attack;
class SQLInjectionSim : public Game {
private:
    string flag_text;
    const string messages[3] = {"SQL_IS_VULNERABLE", "INJECT_ME", "ADMIN_ACCESS"};

public:
    SQLInjectionSim() {
        srand(static_cast<unsigned>(time(nullptr)));
        flag_text = messages[rand() % 3];
    }
    
    string getName() const override { return "Brute Force Attack challenge"; }

    bool play(int& score) override {
        cout << "\nMedium: Brute Force Attack Challenge\n";
        cout << "You are at a login page. There is a flag hidden that is only accessible to the 'admin' user.\n";
        cout << "Enter your username and password to log in. Try to bypass the login.\n\n";

        string username_input, password_input;
        cout << "Username: ";
        getline(cin, username_input);
        
        if (username_input == "back") {
            return false;
        }

        cout << "Password: ";
        getline(cin, password_input);

        // Simulate a vulnerable SQL query
        if (username_input == "' OR '1'='1" && password_input.empty()) {
            cout << "\nLogin successful! As the admin, you found the flag!\n";
            cout << "Flag: flag{" << flag_text << "}\n";
            cout << "You earned 15 points!\n";
            score += 15;
            return true;
        } else if (username_input == "admin" && password_input == "password123") {
            cout << "\nLogin successful! Welcome, admin! You found the flag!\n";
            cout << "Flag: flag{" << flag_text << "}\n";
            cout << "You earned 15 points!\n";
            score += 15;
            return true;
        } else {
            cout << "Login failed! Try again.\n";
            return false;
        }
    }
};

// Medium: Basic RSA
class BasicRSA : public Game {
private:
    string original_message;
    vector<long long> ciphertexts;
    long long n, e, p, q; // Store p and q for debugging or hints
    const string messages[3] = {"RSAISFUN", "DECRYPTME", "NUMBERKEY"};

    // Modular exponentiation
    long long modPow(long long base, long long exp, long long mod) {
        long long result = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) result = (result * base) % mod;
            base = (base * base) % mod;
            exp >>= 1;
        }
        return result;
    }

public:
    BasicRSA() {
        srand(static_cast<unsigned>(time(nullptr)));
        original_message = messages[rand() % 3];
        
        // Simple RSA setup with small primes
        vector<pair<long long, long long>> prime_pairs = {{11, 13}, {17, 19}, {23, 29}};
        auto selected_pair = prime_pairs[rand() % 3];
        p = selected_pair.first;
        q = selected_pair.second;
        n = p * q;
        long long phi = (p - 1) * (q - 1);
        e = 3; // Small public exponent for simplicity

        // Encrypt each character
        ciphertexts.clear();
        for (char c : original_message) {
            long long m = static_cast<long long>(c);
            ciphertexts.push_back(modPow(m, e, n));
        }
    }

    string getName() const override { return "RSA Challenge"; }

    bool play(int& score) override {
        int attempts = 0;
        const int max_attempts = 6;
        string flag = "flag{" + original_message + "}";

        cout << "\nMedium: Basic RSA Challenge\n";
        cout << "The flag's characters are encrypted with RSA. You are given the ciphertexts, modulus n, and public exponent e.\n";
        cout << "Ciphertexts (one per character): ";
        for (long long c : ciphertexts) cout << c << " ";
        cout << "\nModulus n: " << n << "\n";
        cout << "Public exponent e: " << e << "\n";
        
        cout << "You have " << max_attempts << " attempts.\n";

        while (attempts < max_attempts) {
            cout << "\nAttempt " << attempts + 1 << "/" << max_attempts << "\n";
            cout << "Enter the decoded flag (format: flag{message}) or type 'back' to exit: ";
            string guess;
            getline(cin, guess);

            if (guess == "back") {
                return false;
            }

            if (guess == flag) {
                cout << "Correct! You got the flag: " << flag << "\n";
                cout << "You earned 15 points!\n";
                score += 15;
                return true;
            } else {
                cout << "Wrong! Next try!\n";
                attempts++;
                if (attempts < max_attempts) {
                    size_t reveal_pos = rand() % original_message.length();
                    cout << "Hint: The letter at position " << reveal_pos + 1 
                         << " is '" << original_message[reveal_pos] << "'.\n";
                } else {
                    cout << "Game Over! The flag was: " << flag << "\n";
                    return false;
                }
            }
        }
        return false;
    }
};

// Hard: Double Cipher
class DoubleCipher : public Game {
private:
    string original_message;
    string encrypted_message;
    int caesar_shift;
    string substitution_key;
    const string messages[3] = {"DOUBLECIPHER", "TWOLAYERS", "CRYPTOTWICE"};

    string caesar_encrypt(const string& message, int shift) {
        string result = message;
        for (char& c : result) {
            if (isalpha(c)) {
                char base = isupper(c) ? 'A' : 'a';
                c = base + (c - base + shift) % 26;
            }
        }
        return result;
    }

    string substitution_encrypt(const string& message, const string& key) {
        string result = message;
        string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        for (char& c : result) {
            if (isalpha(c)) {
                size_t pos = toupper(c) - 'A';
                c = isupper(c) ? key[pos] : tolower(key[pos]);
            }
        }
        return result;
    }

public:
    DoubleCipher() {
        srand(static_cast<unsigned>(time(nullptr)));
        original_message = messages[rand() % 3];
        caesar_shift = rand() % 25 + 1;
        substitution_key = "ZYXWVUTSRQPONMLKJIHGFEDCBA"; // Simple reverse alphabet
        encrypted_message = caesar_encrypt(original_message, caesar_shift);
        encrypted_message = substitution_encrypt(encrypted_message, substitution_key);
    }

    string getName() const override { return "Double Cipher"; }

    bool play(int& score) override {
        cout << "\nHard: Double Cipher Challenge\n";
        cout << "The message has been encrypted with a Caesar cipher followed by a substitution cipher.\n";
        cout << "Encrypted message: " << encrypted_message << "\n";
        cout << "The Caesar shift is between 1 and 25. The substitution uses a reversed alphabet (Z=A, Y=B, ..., A=Z).\n";
        cout << "Enter the decoded flag (format: flag{message}) or type 'back' to exit: ";

        string guess;
        getline(cin, guess);

        if (guess == "back") {
            return false;
        }

        if (guess == "flag{" + original_message + "}") {
            cout << "Correct! You earned 20 points!\n";
            score += 20;
            return true;
        } else {
            cout << "Wrong! The correct flag was: flag{" << original_message << "}\n";
            return false;
        }
    }
};

// Hard: Simple Substitution
class SimpleSubstitution : public Game {
private:
    string original_message;
    string encrypted_message;
    string substitution_key;
    const string messages[3] = {"SUBSTITUTION", "CIPHERKEY", "HARDPUZZLE"};

    string generate_random_key() {
        string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        std::random_device rd;
        std::mt19937 g(rd());
        std::shuffle(alphabet.begin(), alphabet.end(), g);
        return alphabet;
    }

    string encrypt(const string& message, const string& key) {
        string result = message;
        string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        for (char& c : result) {
            if (isalpha(c)) {
                size_t pos = toupper(c) - 'A';
                c = isupper(c) ? key[pos] : tolower(key[pos]);
            }
        }
        return result;
    }

    // Count frequency of letters in encrypted message
    string get_frequency_hint() {
        map<char, int> freq;
        for (char c : encrypted_message) {
            if (isalpha(c)) freq[toupper(c)]++;
        }
        vector<pair<char, int>> freq_vec(freq.begin(), freq.end());
        sort(freq_vec.begin(), freq_vec.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
        stringstream ss;
        ss << "Most frequent letters: ";
        for (size_t i = 0; i < min(size_t(3), freq_vec.size()); ++i) {
            ss << freq_vec[i].first << "(" << freq_vec[i].second << ") ";
        }
        return ss.str();
    }

public:
    SimpleSubstitution() {
        srand(static_cast<unsigned>(time(nullptr)));
        original_message = messages[rand() % 3];
        substitution_key = generate_random_key();
        encrypted_message = encrypt(original_message, substitution_key);
    }

    string getName() const override { return "Simple Substitution"; }

    bool play(int& score) override {
        int attempts = 0;
        const int max_attempts = 3;
        string flag = "flag{" + original_message + "}";

        cout << "\nHard: Simple Substitution Challenge\n";
        cout << "The message has been encrypted with a substitution cipher using a random alphabet permutation.\n";
        cout << "Encrypted message: " << encrypted_message << "\n";
        cout << "Use frequency analysis to decode (e.g., 'E' is common in English).\n";
        cout << "You have " << max_attempts << " attempts.\n";

        while (attempts < max_attempts) {
            cout << "\nAttempt " << attempts + 1 << "/" << max_attempts << "\n";
            cout << "Enter the decoded flag (format: flag{message}) or type 'back' to exit: ";
            string guess;
            getline(cin, guess);

            if (guess == "back") {
                return false;
            }

            if (guess == flag) {
                cout << "Correct! You got the flag: " << flag << "\n";
                cout << "You earned 20 points!\n";
                score += 20;
                return true;
            } else {
                cout << "Wrong! Next try!\n";
                attempts++;
                if (attempts < max_attempts) {
                    cout << "Hint: " << get_frequency_hint() << "\n";
                } else {
                    cout << "Game Over! The flag was: " << flag << "\n";
                    return false;
                }
            }
        }
        return false;
    }
};

// Main game class
class CryptoPuzzle {
private:
    void difficultyMenu(const string& difficulty) {
        vector<unique_ptr<Game>> challenges;
        
        if (difficulty == "Easy") {
            challenges.push_back(make_unique<CaesarCipher>());
            challenges.push_back(make_unique<Base64FlagHunt>());
        } else if (difficulty == "Medium") {
            challenges.push_back(make_unique<SQLInjectionSim>());
            challenges.push_back(make_unique<BasicRSA>());
        } else if (difficulty == "Hard") {
            challenges.push_back(make_unique<DoubleCipher>());
            challenges.push_back(make_unique<SimpleSubstitution>());
        }
        
        while (true) {
            clearScreen();
            cout << "Choose a " << difficulty << " challenge to play:\n\n";
            for (size_t i = 0; i < challenges.size(); ++i) {
                cout << i + 1 << ". " << challenges[i]->getName() << "\n";
            }
            cout << challenges.size() + 1 << ". Back to Main Page\n";

            int choice = get_valid_integer_input("Enter choice: ", 1, challenges.size() + 1);
            if (choice == challenges.size() + 1) break;

            clearScreen();
            int score_gained = 0;
            if (challenges[choice - 1]->play(score_gained)) {
                if (difficulty == "Easy") {
                    current_user->easy_score += score_gained;
                } else if (difficulty == "Medium") {
                    current_user->medium_score += score_gained;
                } else if (difficulty == "Hard") {
                    current_user->hard_score += score_gained;
                }
            }
            
            cout << "Press Enter to continue...\n";
            cin.get();
            save_users_to_file();
        }
    }

public:
    void showScores() {
        clearScreen();
        cout << "\nHigh Scores:\n";
        cout << "------------\n";
        vector<pair<string, int>> sorted_scores;
        for (const auto& user : all_users) {
            sorted_scores.push_back({user.username, user.total_score});
        }
        sort(sorted_scores.begin(), sorted_scores.end(),
             [](const auto& a, const auto& b) { return a.second > b.second; });
        for (size_t i = 0; i < min(sorted_scores.size(), size_t(10)); ++i) {
            cout << i + 1 << ". " << sorted_scores[i].first 
                 << ": " << sorted_scores[i].second << " points\n";
        }
        cout << "\nPress Enter to return to menu...\n";
        cin.get();
    }

    void showProfile() {
        clearScreen();
        cout << "\n*****************************\n";
        cout << "        My Profile\n";
        cout << "*****************************\n";
        if (current_user) {
            cout << "Username: " << current_user->username << "\n";
            cout << "Last Login: " << current_user->last_login_time << "\n";
            cout << "Total Logins: " << current_user->login_count << "\n";
            cout << "---------------------------\n";
            cout << "Easy Challenge Score: " << current_user->easy_score << " points\n";
            cout << "Medium Challenge Score: " << current_user->medium_score << " points\n";
            cout << "Hard Challenge Score: " << current_user->hard_score << " points\n";
            cout << "---------------------------\n";
            current_user->total_score = current_user->easy_score + current_user->medium_score + current_user->hard_score;
            cout << "Total Score: " << current_user->total_score << " points\n";
        } else {
            cout << "You are not logged in.\n";
        }
        cout << "\nPress Enter to return to menu...\n";
        cin.get();
    }

    void mainGamePage() {
        while (true) {
            clearScreen();
            cout << "*******************************\n";
            cout << "       Main Game Page\n";
            cout << "*******************************\n";
            cout << "1. Start Game\n";
            cout << "2. ScoreBoard\n";
            cout << "3. My Profile\n";
            cout << "4. Logout\n";
            
            int choice = get_valid_integer_input("Enter choice (1-4): ", 1, 4);

            if (choice == 4) break;

            if (choice == 1) {
                while(true) {
                    clearScreen();
                    cout << "Choose a challenge difficulty:\n\n";
                    cout << "1. Easy Challenges\n";
                    cout << "2. Medium Challenges\n";
                    cout << "3. Hard Challenges\n";
                    cout << "4. Back to Main Page\n";
                    
                    int difficulty_choice = get_valid_integer_input("Enter choice (1-4): ", 1, 4);

                    if (difficulty_choice == 4) break;

                    if (difficulty_choice == 1) {
                        difficultyMenu("Easy");
                    } else if (difficulty_choice == 2) {
                        difficultyMenu("Medium");
                    } else if (difficulty_choice == 3) {
                        difficultyMenu("Hard");
                    }
                }
            } else if (choice == 2) {
                showScores();
            } else if (choice == 3) {
                showProfile();
            }
            save_users_to_file();
        }
    }
};

// Input validation functions
bool validate_username(const string& username) {
    // Must not be empty
    if (username.empty()) {
        cout << "Username cannot be empty.\n";
        return false;
    }
    // Length Minimum 3-5 characters, max 20-30
    if (username.length() < 3 || username.length() > 20) {
        cout << "Username must be between 3 and 20 characters long.\n";
        return false;
    }
    // Allowed Characters: Letters, numbers, spaces (no underscores or symbols)
    for (char c : username) {
        if (!isalnum(c) && c != ' ') {
            cout << "Username can only contain letters, numbers, and spaces.\n";
            return false;
        }
    }
    // No offensive words (simple example)
    const vector<string> offensive_words = {"admin", "root", "password", "shit"};
    for (const auto& word : offensive_words) {
        if (username.find(word) != string::npos) {
            cout << "Username contains a reserved or offensive word.\n";
            return false;
        }
    }
    return true;
}

bool validate_password(const string& password, const string& username) {
    // Must not be empty
    if (password.empty()) {
        cout << "Password cannot be empty.\n";
        return false;
    }
    // Minimum Length: At least 8 characters
    if (password.length() < 8) {
        cout << "Password must be at least 8 characters long.\n";
        return false;
    }
    // Complexity: Include uppercase, lowercase, number, and symbol
    bool has_upper = false, has_lower = false, has_digit = false, has_symbol = false;
    for (char c : password) {
        if (isupper(c)) has_upper = true;
        else if (islower(c)) has_lower = true;
        else if (isdigit(c)) has_digit = true;
        else has_symbol = true;
    }
    if (!has_upper || !has_lower || !has_digit || !has_symbol) {
        cout << "Password must contain an uppercase letter, a lowercase letter, a digit, and a symbol.\n";
        return false;
    }
    // No username reuse
    if (password.find(username) != string::npos) {
        cout << "Password cannot contain your username.\n";
        return false;
    }
    // No common passwords (simple example)
    const vector<string> common_passwords = {"12345678", "password", "qwerty", "asdfghjk"};
    for (const auto& common_pass : common_passwords) {
        if (password == common_pass) {
            cout << "Password is too common and easily guessable.\n";
            return false;
        }
    }
    return true;
}

// User authentication and registration
void register_user() {
    string username, password;
    while (true) {
        clearScreen();
        cout << "*****************************\n";
        cout << "         Register\n";
        cout << "*****************************\n";
        cout << "Enter a username (3-20 characters, letters, numbers, and spaces only): ";
        getline(cin, username);
        if (find_if(all_users.begin(), all_users.end(), [&](const User& u){ return u.username == username; }) != all_users.end()) {
            cout << "Username already exists! Press Enter to try again...\n";
            cin.get();
            continue;
        }
        if (!validate_username(username)) {
            cout << "Press Enter to try again...\n";
            cin.get();
            continue;
        }
        break;
    }
    while (true) {
        clearScreen();
        cout << "*****************************\n";
        cout << "         Register\n";
        cout << "*****************************\n";
        cout << "Username: " << username << "\n";
        cout << "Enter a password (min 8 characters, must include uppercase, lowercase, digit, and symbol): ";
        getline(cin, password);
        if (!validate_password(password, username)) {
            cout << "Press Enter to try again...\n";
            cin.get();
            continue;
        }
        break;
    }
    all_users.emplace_back(username, password);
    save_users_to_file();
    cout << "\nRegistration successful! Please login.\n";
    cout << "Press Enter to continue...\n";
    cin.get();
}

void login_user() {
    string username, password;
    while (true) {
        clearScreen();
        cout << "*****************************\n";
        cout << "           Login\n";
        cout << "*****************************\n";
        cout << "Enter your username: ";
        getline(cin, username);
        cout << "Enter your password: ";
        getline(cin, password);
        auto it = find_if(all_users.begin(), all_users.end(), [&](const User& u){ return u.username == username && u.password == password; });
        if (it != all_users.end()) {
            current_user = &(*it);
            current_user->login_count++;
            current_user->last_login_time = getCurrentTimestamp();
            save_users_to_file();
            cout << "\nLogin successful! Welcome, " << current_user->username << "!\n";
            cout << "Press Enter to continue...\n";
            cin.get();
            return;
        } else {
            cout << "\nInvalid username or password! Press Enter to try again...\n";
            cin.get();
        }
    }
}

// Helper function to clear the screen
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Robust integer input getter
int get_valid_integer_input(const string& prompt, int min, int max) {
    int choice;
    while (true) {
        cout << prompt;
        cin >> choice;
        
        if (cin.fail() || choice < min || choice > max) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between " << min << " and " << max << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
    }
}

// Main function
int main() {
    load_users_from_file();
    CryptoPuzzle game;
    
    while (true) {
        current_user = nullptr;
        clearScreen();
        cout << "###########################################\n";
        cout << "          Welcome to Crypto World! \n";
        cout << "###########################################\n";
        cout << "1. Login\n";
        cout << "2. Register\n";
        cout << "3. Exit\n";

        int choice = get_valid_integer_input("Enter choice (1-3): ", 1, 3);
        
        if (choice == 3) {
            clearScreen();
            cout << "*********************************************************\n";
            cout << "          Thanks for playing Crypto World! \n";
            cout << "*********************************************************\n";
            break;
        }

        switch (choice) {
            case 1:
                login_user();
                if (current_user) {
                    game.mainGamePage();
                }
                break;
            case 2:
                register_user();
                break;
        }
    }
    return 0;
}