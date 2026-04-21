//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Andrew Fisher
// Description : ABCU Advising Assistance Program
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Course structure
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Helper functions
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

string toUpperCase(string text) {
    for (size_t i = 0; i < text.length(); ++i) {
        text[i] = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
    }
    return text;
}

vector<string> splitLine(const string& line) {
    vector<string> values;
    string value;
    stringstream ss(line);

    while (getline(ss, value, ',')) {
        values.push_back(trim(value));
    }

    return values;
}

// Binary Search Tree
class BinarySearchTree {
private:
    struct Node {
        Course course;
        Node* left;
        Node* right;

        Node(const Course& aCourse) {
            course = aCourse;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;

    void insertNode(Node* node, const Course& course) {
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr) {
                node->left = new Node(course);
            }
            else {
                insertNode(node->left, course);
            }
        }
        else {
            if (node->right == nullptr) {
                node->right = new Node(course);
            }
            else {
                insertNode(node->right, course);
            }
        }
    }

    void inOrder(Node* node) const {
        if (node != nullptr) {
            inOrder(node->left);
            cout << node->course.courseNumber << ", " << node->course.courseName << endl;
            inOrder(node->right);
        }
    }

    void clearTree(Node* node) {
        if (node != nullptr) {
            clearTree(node->left);
            clearTree(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    ~BinarySearchTree() {
        clearTree(root);
    }

    void Clear() {
        clearTree(root);
        root = nullptr;
    }

    void Insert(const Course& course) {
        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            insertNode(root, course);
        }
    }

    Course Search(const string& courseNumber) const {
        string target = toUpperCase(courseNumber);
        Node* current = root;

        while (current != nullptr) {
            if (current->course.courseNumber == target) {
                return current->course;
            }

            if (target < current->course.courseNumber) {
                current = current->left;
            }
            else {
                current = current->right;
            }
        }

        return Course();
    }

    void PrintCourseList() const {
        inOrder(root);
    }

    bool IsEmpty() const {
        return root == nullptr;
    }
};

// File loading
bool loadCourses(const string& fileName, BinarySearchTree& bst) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error opening file." << endl;
        return false;
    }

    bst.Clear();

    string line;
    while (getline(file, line)) {
        line = trim(line);

        if (line.empty()) {
            continue;
        }

        vector<string> values = splitLine(line);

        // Need at least course number and course name
        if (values.size() < 2) {
            continue;
        }

        Course course;
        course.courseNumber = toUpperCase(values[0]);
        course.courseName = values[1];

        for (size_t i = 2; i < values.size(); ++i) {
            if (!values[i].empty()) {
                course.prerequisites.push_back(toUpperCase(values[i]));
            }
        }

        bst.Insert(course);
    }

    file.close();
    return true;
}

// Printing one course
void printCourse(const BinarySearchTree& bst, const string& courseNumber) {
    Course course = bst.Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << "Course not found." << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.courseName << endl;

    if (course.prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites: ";
    for (size_t i = 0; i < course.prerequisites.size(); ++i) {
        cout << course.prerequisites[i];
        if (i < course.prerequisites.size() - 1) {
            cout << ", ";
        }
    }
    cout << endl;
}

// Main
int main() {
    BinarySearchTree courses;
    bool dataLoaded = false;
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    while (choice != 9) {
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";

        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a valid option." << endl;
            continue;
        }

        switch (choice) {
        case 1: {
            string fileName;
            cout << "What is the name of the file? ";
            cin.ignore();
            getline(cin, fileName);

            if (loadCourses(fileName, courses)) {
                dataLoaded = true;
            }
            break;
        }

        case 2:
            if (!dataLoaded || courses.IsEmpty()) {
                cout << "Please load the data file first." << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl;
                courses.PrintCourseList();
            }
            break;

        case 3:
            if (!dataLoaded || courses.IsEmpty()) {
                cout << "Please load the data file first." << endl;
            }
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                cin >> courseNumber;
                printCourse(courses, courseNumber);
            }
            break;

        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;

        default:
            cout << choice << " is not a valid option." << endl;
            break;
        }
    }

    return 0;
}