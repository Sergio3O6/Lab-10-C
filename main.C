
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
using namespace std;

// Function prototypes
bool isValidDouble(const string& s);
void alignDecimals(string& a, string& b);
string addStrings(const string& a, const string& b);
string addPositiveStrings(const string& a, const string& b);
string removeLeadingZeros(const string& s);

// ---------------------------- MAIN FUNCTION ----------------------------
int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;

    ifstream infile(filename);
    if (!infile.is_open()) {
        cout << "Error: could not open file.\n";
        return 1;
    }

    string num1, num2;
    while (infile >> num1 >> num2) {  // read two strings per line
        cout << num1 << " + " << num2 << " = ";

        // Validate both strings
        if (!isValidDouble(num1) || !isValidDouble(num2)) {
            cout << "Invalid number(s)\n";
            continue;
        }

        // Perform addition and print result
        string result = addStrings(num1, num2);
        cout << result << endl;
    }

    infile.close();
    return 0;
}

// ---------------------------- VALIDATION FUNCTION ----------------------------
bool isValidDouble(const string& s) {
    // Empty string → invalid
    if (s.empty()) return false;

    int i = 0;
    bool hasSign = false;
    bool hasDot = false;
    bool beforeDot = false;
    bool afterDot = false;

    // Optional + or - at beginning
    if (s[i] == '+' || s[i] == '-') {
        hasSign = true;
        i++;
        if (i == (int)s.size()) return false; // only a sign, no digits
    }

    // Traverse the rest of the string
    for (; i < (int)s.size(); i++) {
        char c = s[i];

        if (isdigit(c)) {
            if (!hasDot)
                beforeDot = true;  // digit before dot
            else
                afterDot = true;   // digit after dot
        }
        else if (c == '.') {
            if (hasDot) return false; // two dots → invalid
            hasDot = true;
        }
        else {
            return false; // invalid character
        }
    }

    // If there’s a dot, require digits on both sides
    if (hasDot && (!beforeDot || !afterDot))
        return false;

    // Must have at least one digit somewhere
    if (!beforeDot && !afterDot)
        return false;

    return true;
}

// ---------------------------- ALIGN DECIMALS ----------------------------
// Pads zeros so both strings have equal digits before and after the decimal point
void alignDecimals(string& a, string& b) {
    // Find decimal positions
    size_t posA = a.find('.');
    size_t posB = b.find('.');

    // If missing decimal point, add one at end
    if (posA == string::npos) {
        a += '.';
        posA = a.size() - 1;
    }
    if (posB == string::npos) {
        b += '.';
        posB = b.size() - 1;
    }

    // Pad digits after decimal
    int afterA = a.size() - posA - 1;
    int afterB = b.size() - posB - 1;
    if (afterA < afterB)
        a.append(afterB - afterA, '0');
    else if (afterB < afterA)
        b.append(afterA - afterB, '0');

    // Pad digits before decimal
    int beforeA = posA;
    int beforeB = posB;
    if (beforeA < beforeB)
        a.insert(0, beforeB - beforeA, '0');
    else if (beforeB < beforeA)
        b.insert(0, beforeA - beforeB, '0');
}

// ---------------------------- ADD TWO STRINGS ----------------------------
string addStrings(const string& a, const string& b) {
    // Handle sign manually
    bool negA = (a[0] == '-');
    bool negB = (b[0] == '-');

    string A = (a[0] == '+' || a[0] == '-') ? a.substr(1) : a;
    string B = (b[0] == '+' || b[0] == '-') ? b.substr(1) : b;

    // Align decimal points
    alignDecimals(A, B);

    // Remove decimal temporarily
    size_t dotPos = A.find('.');
    A.erase(dotPos, 1);
    B.erase(dotPos, 1);

    // Only implement addition of same-sign numbers for simplicity
    // (optional: handle subtraction if signs differ)
    string sum = addPositiveStrings(A, B);

    // Reinsert decimal
    sum.insert(sum.end() - (A.size() - dotPos), '.');

    // Clean up leading zeros
    sum = removeLeadingZeros(sum);

    // Handle negative sign if both negative
    if (negA && negB)
        sum = "-" + sum;

    return sum;
}

// ---------------------------- ADD POSITIVE STRINGS ----------------------------
// Adds two positive integer strings (no decimals, no signs)
string addPositiveStrings(const string& a, const string& b) {
    string result = "";
    int carry = 0;

    int i = a.size() - 1;
    int j = b.size() - 1;

    while (i >= 0 || j >= 0 || carry) {
        int digitA = (i >= 0) ? (a[i] - '0') : 0;
        int digitB = (j >= 0) ? (b[j] - '0') : 0;
        int sum = digitA + digitB + carry;
        carry = sum / 10;
        result.push_back((sum % 10) + '0');
        i--;
        j--;
    }

    reverse(result.begin(), result.end());
    return result;
}

// ---------------------------- REMOVE LEADING ZEROS ----------------------------
string removeLeadingZeros(const string& s) {
    string out = s;

    // Remove leading zeros before decimal
    while (out.size() > 1 && out[0] == '0' && out[1] != '.')
        out.erase(out.begin());

    // Remove trailing zeros after decimal
    size_t dot = out.find('.');
    if (dot != string::npos) {
        while (out.back() == '0')
            out.pop_back();
        if (out.back() == '.')
            out.pop_back();
    }

    return out;
}
