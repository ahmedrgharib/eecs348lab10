// Name: Ahmed Gharib
// KUID: 3127878
// Lab: 10
// Description: String-based calculator that reads two numbers per line from a fileand performs addition manually using string operations only
// Collaborators: N/A

#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <cctype>
using namespace std;

// check if a string is a valid double
bool isValidDouble(const string &s) {
    if (s.empty()) return false;
    int i = 0;
    bool dot = false;
    bool before = false;
    bool after = false;

    // optional sign at the start
    if (s[i] == '+' || s[i] == '-') {
        i++;
        if (i == (int)s.size()) return false; 
    }
    for (; i < (int)s.size(); i++) {
        char c = s[i];
        if (isdigit(c)) {
            if (!dot) before = true;
            else after = true;
        } else if (c == '.') {
            // only one dot allowed
            if (dot) return false;
            dot = true;
        } else {
            // anything else is not allowed
            return false;
        }
    }
    // if we have a dot, need digits on both sides
    if (dot && (!before || !after)) return false;

    // if no dot we still need at least one digit
    if (!before && !dot) return false;

    return true;
}
// number into sign + integer part + fractional part
void parseNumber(const string &s, bool &neg, string &intPart, string &fracPart) {
    int i = 0;
    neg = false;
    if (s[i] == '+' || s[i] == '-') {
        if (s[i] == '-') neg = true;
        i++;
    }
    // find decimal point starting from current index
    size_t dotPos = s.find('.', i);
    if (dotPos == string::npos) {
        // no decimal point
        intPart = s.substr(i);
        fracPart = "";
    } else {
        intPart = s.substr(i, dotPos - i);
        fracPart = s.substr(dotPos + 1);
    }
    // remove leading zeros from integer 
    int j = 0;
    while (j + 1 < (int)intPart.size() && intPart[j] == '0') j++;
    intPart = intPart.substr(j);
    if (intPart.empty()) intPart = "0";
    // if value is actually zero, erase negative sign
    bool allZero = true;
    if (intPart != "0") allZero = false;
    for (char c : fracPart) {
        if (c != '0') {
            allZero = false;
            break;
        }
    }
    if (allZero) {
        neg = false;
        intPart = "0";
        fracPart = "";
    }
}
// compare magnitudes of two parsed numbers 
// return 1 if a > b, 0 if equal, -1 if a < b
int compareMagnitude(string intA, string fracA, string intB, string fracB) {
    // normalize fractional length
    if (fracA.size() < fracB.size()) fracA.append(fracB.size() - fracA.size(), '0');
    else if (fracB.size() < fracA.size()) fracB.append(fracA.size() - fracB.size(), '0');
    // compare integer part by length
    if (intA.size() > intB.size()) return 1;
    if (intA.size() < intB.size()) return -1;
    if (intA > intB) return 1;
    if (intA < intB) return -1;
    if (fracA > fracB) return 1;
    if (fracA < fracB) return -1;
    return 0;
}
// add magnitudes of two positive parsed numbers 
void addMagnitudes(string intA, string fracA, string intB, string fracB,
                   string &intRes, string &fracRes) {
    // pad fractional parts to same length
    if (fracA.size() < fracB.size()) fracA.append(fracB.size() - fracA.size(), '0');
    else if (fracB.size() < fracA.size()) fracB.append(fracA.size() - fracB.size(), '0');
    int carry = 0;
    fracRes = "";
    // add fractional part from right to left
    for (int i = (int)fracA.size() - 1; i >= 0; i--) {
        int da = fracA[i] - '0';
        int db = fracB[i] - '0';
        int sum = da + db + carry;
        carry = sum / 10;
        fracRes.push_back(char('0' + (sum % 10)));
    }
    reverse(fracRes.begin(), fracRes.end());
    // pad integer parts on the left
    if (intA.size() < intB.size()) intA.insert(0, intB.size() - intA.size(), '0');
    else if (intB.size() < intA.size()) intB.insert(0, intA.size() - intB.size(), '0');

    intRes = "";
    for (int i = (int)intA.size() - 1; i >= 0; i--) {
        int da = intA[i] - '0';
        int db = intB[i] - '0';
        int sum = da + db + carry;
        carry = sum / 10;
        intRes.push_back(char('0' + (sum % 10)));
    }
    if (carry) intRes.push_back(char('0' + carry));
    reverse(intRes.begin(), intRes.end());

    // clean up extra leading zeros in integer
    int k = 0;
    while (k + 1 < (int)intRes.size() && intRes[k] == '0') k++;
    intRes = intRes.substr(k);
    if (intRes.empty()) intRes = "0";
    // remove trailing zeros from fraction
    while (!fracRes.empty() && fracRes.back() == '0')
        fracRes.pop_back();
}
// subtract magnitudes
void subtractMagnitudes(string intA, string fracA, string intB, string fracB,
                        string &intRes, string &fracRes) {
    // pad fractional parts
    if (fracA.size() < fracB.size()) fracA.append(fracB.size() - fracA.size(), '0');
    else if (fracB.size() < fracA.size()) fracB.append(fracA.size() - fracB.size(), '0');
    int borrow = 0;
    fracRes = "";
    for (int i = (int)fracA.size() - 1; i >= 0; i--) {
        int da = fracA[i] - '0' - borrow;
        int db = fracB[i] - '0';
        if (da < db) {
            da += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        int diff = da - db;
        fracRes.push_back(char('0' + diff));
    }
    reverse(fracRes.begin(), fracRes.end());

    // pad integer parts
    if (intA.size() < intB.size()) intA.insert(0, intB.size() - intA.size(), '0');
    else if (intB.size() < intA.size()) intB.insert(0, intA.size() - intB.size(), '0');

    intRes = "";
    for (int i = (int)intA.size() - 1; i >= 0; i--) {
        int da = intA[i] - '0' - borrow;
        int db = intB[i] - '0';
        if (da < db) {
            da += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        int diff = da - db;
        intRes.push_back(char('0' + diff));
    }
    reverse(intRes.begin(), intRes.end());

    // clean leading zeros in integer result
    int k = 0;
    while (k + 1 < (int)intRes.size() && intRes[k] == '0') k++;
    intRes = intRes.substr(k);
    if (intRes.empty()) intRes = "0";

    // clean trailing zeros in fractional part
    while (!fracRes.empty() && fracRes.back() == '0')
        fracRes.pop_back();
}

// manual addition of two string numbers (handles + and -)
string addStrings(string a, string b) {
    bool negA, negB;
    string intA, fracA, intB, fracB;
    parseNumber(a, negA, intA, fracA);
    parseNumber(b, negB, intB, fracB);

    string intRes, fracRes;
    bool negRes = false;

    if (negA == negB) {
        addMagnitudes(intA, fracA, intB, fracB, intRes, fracRes);
        negRes = negA; // if both negative result is negative
    } else {
        // different signs -> subtract magnitudes
        int cmp = compareMagnitude(intA, fracA, intB, fracB);
        if (cmp == 0) {
            // result is exactly zero
            return "0";
        } else if (cmp > 0) {
            subtractMagnitudes(intA, fracA, intB, fracB, intRes, fracRes);
            negRes = negA; // sign follows larger magnitude
        } else {
            subtractMagnitudes(intB, fracB, intA, fracA, intRes, fracRes);
            negRes = negB;
        }
    }
    string result = intRes;
    if (!fracRes.empty()) {
        result += ".";
        result += fracRes;
    }
    // if zero, do not show negative
    if (result == "0" || result == "0.0")
        negRes = false;

    if (negRes)
        result = "-" + result;

    return result;
}

// open file and test all lines
void processFile(const string &filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        cout << "Cannot open file." << endl;
        return;
    }
    string a, b;
    int count = 1;
    // read two numbers per case
    while (in >> a >> b) {
        cout << "Case " << count++ << ": " << a << " " << b << endl;

        if (!isValidDouble(a)) {
            cout << "Invalid number: " << a << endl << endl;
            continue;
        }
        if (!isValidDouble(b)) {
            cout << "Invalid number: " << b << endl << endl;
            continue;
        }
        string result = addStrings(a, b);
        cout << "Sum: " << result << endl << endl;
    }

    in.close();
}
// main 
int main() {
    string filename;
    cout << "Enter filename: ";
    cin >> filename;
    processFile(filename);
    return 0;
}