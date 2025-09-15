#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

// ---------------------
// Helper functions for trimming whitespace from strings
// ---------------------
static inline string ltrim(const string &s) {
    // Remove whitespace from the start of the string
    size_t i = 0;
    while (i < s.size() && isspace((unsigned char)s[i])) ++i;
    return s.substr(i);
}

static inline string rtrim(const string &s) {
    // Remove whitespace from the end of the string
    if (s.empty()) return s;
    size_t i = s.size() - 1;
    while (i != (size_t)-1 && isspace((unsigned char)s[i])) {
        if (i == 0) return "";
        --i;
    }
    return s.substr(0, i + 1);
}

static inline string trim(const string &s) {
    // Remove whitespace from both ends
    return rtrim(ltrim(s));
}

// ---------------------
// Function declarations
// ---------------------
void addPassword();
void seePassword();
void deletePassword();

// ---------------------
// Main function: Displays menu and handles choice
// ---------------------
int main() {
    cout << "*****************************\n";
    cout << "      Password Manager       \n";
    cout << "*****************************\n\n";

    cout << "Select an option:\n";
    cout << "(1) Add New Password\n";
    cout << "(2) See Passwords\n";
    cout << "(3) Delete a Password\n";
    cout << "(4) Exit\n\n";

    int choice;
    cin >> choice;

    // Execute user choice
    switch(choice) {
        case 1: addPassword(); break;
        case 2: seePassword(); break;
        case 3: deletePassword(); break;
        case 4: 
            cout << "Happy Safeguarding!\n";
            break;
        default:
            cout << "Invalid choice. Exiting.\n";
    }

    return 0;
}

// ---------------------
// Function: Add a new password
// ---------------------
void addPassword() {
    const string db = "db.txt";
    string user, password;

    while (true) {
        cout << "Enter username (or X to cancel): ";
        if (cin.peek() == '\n') cin.ignore(); // Ignore leftover newline
        getline(cin, user);
        user = trim(user);

        if (user.empty()) {
            cout << "Username cannot be empty!\n";
            continue;
        }

        if (user == "X" || user == "x") {
            cout << "Cancelled adding password.\n";
            return;
        }

        // Check if username already exists in db
        bool exists = false;
        ifstream inFile(db);
        if (inFile) {
            string line;
            while (getline(inFile, line)) {
                size_t pos = line.find(':');
                if (pos == string::npos) continue; // skip malformed lines
                string existingUser = trim(line.substr(0, pos));
                if (existingUser == user) {
                    exists = true;
                    break; // no need to check further
                }
            }
        }
        inFile.close();

        if (exists) {
            cout << "Error: username '" << user << "' already exists! Try again.\n";
        } else {
            break; // unique username found
        }
    }

    // Ask for password
    cout << "Enter password: ";
    getline(cin, password);

    // Append new username:password pair to db.txt
    ofstream outFile(db, ios::app);
    if (!outFile) {
        cerr << "Error opening the database!" << endl;
        return;
    }
    outFile << user << ":" << password << '\n';
    outFile.close();

    cout << "Password saved successfully!\n";
}

// ---------------------
// Function: See password(s) for a username
// ---------------------
void seePassword() {
    const string db = "db.txt";
    string targetUser;

    cout << "Enter the username to see the password: ";
    if (cin.peek() == '\n') cin.ignore(); // Ignore leftover newline
    getline(cin, targetUser);
    targetUser = trim(targetUser);

    if (targetUser.empty()) {
        cout << "No username entered!\n";
        return;
    }

    ifstream inFile(db);
    if (!inFile) {
        cerr << "Error: could not open " << db << endl;
        return;
    }

    string line;
    vector<string> matches; // store passwords if multiple entries exist (for safety)
    while (getline(inFile, line)) {
        string s = trim(line);
        if (s.empty()) continue;

        size_t pos = s.find(':');
        if (pos == string::npos) continue; // skip malformed lines

        string user = trim(s.substr(0, pos));
        string pass = trim(s.substr(pos + 1));

        if (user == targetUser) {
            matches.push_back(pass);
        }
    }
    inFile.close();

    if (matches.empty()) {
        cout << "No entry found for username: " << targetUser << '\n';
    } else if (matches.size() == 1) {
        cout << "Password for '" << targetUser << "': " << matches[0] << '\n';
    } else {
        cout << "Found " << matches.size() << " entries for '" << targetUser << "':\n";
        for (size_t i = 0; i < matches.size(); ++i) {
            cout << i + 1 << ") " << matches[i] << '\n';
        }
    }
}

// ---------------------
// Function: Delete a username and its password
// ---------------------
void deletePassword() {
    const string db = "db.txt";
    string targetUser;

    cout << "Enter username to delete: ";
    if (cin.peek() == '\n') cin.ignore(); // Ignore leftover newline
    getline(cin, targetUser);
    targetUser = trim(targetUser);

    ifstream inFile(db);
    if (!inFile) {
        cerr << "Error: could not open " << db << endl;
        return;
    }

    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cerr << "Error: could not create temp file\n";
        return;
    }

    string line;
    bool deleted = false;

    // Read all lines, copy everything except the line with target username
    while (getline(inFile, line)) {
        size_t pos = line.find(':');
        if (pos == string::npos) {
            tempFile << line << '\n'; // preserve malformed lines
            continue;
        }

        string user = trim(line.substr(0, pos));
        if (user == targetUser) {
            deleted = true; // skip this line
        } else {
            tempFile << line << '\n';
        }
    }

    inFile.close();
    tempFile.close();

    // Replace original db with updated temp file
    if (deleted) {
        remove(db.c_str());
        rename("temp.txt", db.c_str());
        cout << "Entry for '" << targetUser << "' deleted successfully.\n";
    } else {
        remove("temp.txt");
        cout << "No entry found for username: " << targetUser << '\n';
    }
}
