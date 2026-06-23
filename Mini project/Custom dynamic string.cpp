#include <iostream>
#include <cstring>
using namespace std;

class DynamicString {
private:
    char* str;

public:
    // Constructor
    DynamicString(const char* s = "") {
        str = new char[strlen(s) + 1];
        strcpy(str, s);
    }

    // Copy Constructor
    DynamicString(const DynamicString& obj) {
        str = new char[strlen(obj.str) + 1];
        strcpy(str, obj.str);
    }

    // Destructor
    ~DynamicString() {
        delete[] str;
    }

    // Assignment Operator
    DynamicString& operator=(const DynamicString& obj) {
        if (this != &obj) {
            delete[] str;
            str = new char[strlen(obj.str) + 1];
            strcpy(str, obj.str);
        }
        return *this;
    }

    // Length Function
    int length() const {
        return strlen(str);
    }

    // Concatenation Operator
    DynamicString operator+(const DynamicString& obj) {
        char* temp = new char[length() + obj.length() + 1];

        strcpy(temp, str);
        strcat(temp, obj.str);

        DynamicString result(temp);
        delete[] temp;

        return result;
    }

    // Comparison Function
    bool compare(const DynamicString& obj) {
        return strcmp(str, obj.str) == 0;
    }

    // Display Function
    void display() const {
        cout << str;
    }
};

int main() {
    DynamicString s1("Hello ");
    DynamicString s2("World");

    cout << "String 1: ";
    s1.display();

    cout << "\nString 2: ";
    s2.display();

    DynamicString s3 = s1 + s2;

    cout << "\nConcatenated String: ";
    s3.display();

    cout << "\nLength: " << s3.length();

    cout << "\nComparison Result: ";
    if (s1.compare(s2))
        cout << "Equal";
    else
        cout << "Not Equal";

    cout << endl;

    return 0;
}
