//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Jonathan Pineset
// Course      : CS 300 DSA: Analysis and Design
// Description : ABCU advising assistance program. Loads course data from a
//               CSV file into a binary search tree (the structure recommended
//               in Project One), prints an alphanumeric course list, and
//               prints a single course with its prerequisites.
//
// AI Usage    : I used Claude (Anthropic) to help write and test this code
//               from my Project One pseudocode and instructor feedback.
//               Anthropic. (2026). Claude [Large language model].
//               https://claude.ai
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

//----------------------------------------------------------------------------
// Course object: one line of the input file
//----------------------------------------------------------------------------
struct Course {
    string courseNumber;           // e.g. "CSCI300"
    string name;                   // e.g. "Introduction to Algorithms"
    vector<string> prerequisites;  // course numbers only, may be empty
};

//----------------------------------------------------------------------------
// Helper functions
//----------------------------------------------------------------------------

// Removes leading and trailing whitespace (also strips Windows '\r')
string trim(const string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Converts a string to uppercase so "csci400" matches "CSCI400"
string toUpper(string text) {
    for (char& c : text) {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return text;
}

// Splits a line on commas and trims each piece
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    stringstream stream(line);
    string token;
    while (getline(stream, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

//----------------------------------------------------------------------------
// Binary search tree keyed by course number
//----------------------------------------------------------------------------
class CourseTree {
private:
    struct Node {
        Course course;
        Node* left;
        Node* right;
        explicit Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int size;

    // Frees every node below (and including) the given node
    void destroy(Node* node) {
        if (node != nullptr) {
            destroy(node->left);
            destroy(node->right);
            delete node;
        }
    }

    // Visits nodes left, current, right so courses print in sorted order
    void inOrder(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.name << endl;
        inOrder(node->right);
    }

public:
    CourseTree() : root(nullptr), size(0) {}
    ~CourseTree() { destroy(root); }

    // The tree owns raw pointers, so copying is disabled
    CourseTree(const CourseTree&) = delete;
    CourseTree& operator=(const CourseTree&) = delete;

    // Swaps contents with another tree (used to replace the catalog safely)
    void swapWith(CourseTree& other) {
        std::swap(root, other.root);
        std::swap(size, other.size);
    }

    bool isEmpty() const { return root == nullptr; }
    int count() const { return size; }

    // Inserts a course; walks left or right until it finds an empty spot
    void insert(const Course& course) {
        Node* newNode = new Node(course);
        if (root == nullptr) {
            root = newNode;
            ++size;
            return;
        }
        Node* current = root;
        while (true) {
            if (course.courseNumber < current->course.courseNumber) {
                if (current->left == nullptr) {
                    current->left = newNode;
                    break;
                }
                current = current->left;
            } else {
                if (current->right == nullptr) {
                    current->right = newNode;
                    break;
                }
                current = current->right;
            }
        }
        ++size;
    }

    // Returns a pointer to the matching course, or nullptr if not found
    const Course* search(const string& courseNumber) const {
        Node* current = root;
        while (current != nullptr) {
            if (courseNumber == current->course.courseNumber) {
                return &current->course;
            }
            current = (courseNumber < current->course.courseNumber)
                          ? current->left
                          : current->right;
        }
        return nullptr;
    }

    // Prints every course in alphanumeric order
    void printInOrder() const { inOrder(root); }
};

//----------------------------------------------------------------------------
// Loads and validates the file. The new data only replaces the current
// catalog if the whole file is valid, so a failed reload keeps the old data.
//----------------------------------------------------------------------------
bool loadCourses(const string& fileName, CourseTree& catalog) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: could not open file \"" << fileName << "\"." << endl;
        return false;
    }

    vector<Course> parsedCourses;
    unordered_set<string> courseNumbers;
    string line;
    int lineNumber = 0;
    bool valid = true;

    // Pass 1: parse every line into a Course object
    while (getline(file, line)) {
        ++lineNumber;
        if (trim(line).empty()) {
            continue;  // skip blank lines
        }

        vector<string> tokens = splitLine(line);
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Format error on line " << lineNumber
                 << ": each course needs a number and a name." << endl;
            valid = false;
            continue;
        }

        Course course;
        course.courseNumber = toUpper(tokens[0]);
        course.name = tokens[1];

        // Duplicate check (instructor feedback from Project One)
        if (courseNumbers.count(course.courseNumber) > 0) {
            cout << "Format error on line " << lineNumber << ": duplicate course "
                 << course.courseNumber << "." << endl;
            valid = false;
            continue;
        }

        // Remaining tokens are prerequisites; skip empty trailing fields
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (!tokens[i].empty()) {
                course.prerequisites.push_back(toUpper(tokens[i]));
            }
        }

        courseNumbers.insert(course.courseNumber);
        parsedCourses.push_back(course);
    }
    file.close();

    // Pass 2: every prerequisite must exist somewhere in the file
    // (this also allows a prerequisite to appear later in the file)
    for (const Course& course : parsedCourses) {
        for (const string& prereq : course.prerequisites) {
            if (courseNumbers.count(prereq) == 0) {
                cout << "Error: " << course.courseNumber << " lists prerequisite "
                     << prereq << ", which is not in the file." << endl;
                valid = false;
            }
        }
    }

    if (!valid) {
        cout << "The file was not loaded. ";
        if (catalog.isEmpty()) {
            cout << "No course data is loaded." << endl;
        } else {
            cout << "The previously loaded courses are still available." << endl;
        }
        return false;
    }

    if (parsedCourses.empty()) {
        cout << "Error: the file contains no courses." << endl;
        return false;
    }

    // Shuffle before inserting so a sorted file does not turn the tree into
    // a linked list (keeps the tree height near log n on average)
    mt19937 generator(random_device{}());
    shuffle(parsedCourses.begin(), parsedCourses.end(), generator);

    // Build a new tree, then swap it in only after it is complete
    CourseTree newCatalog;
    for (const Course& course : parsedCourses) {
        newCatalog.insert(course);
    }
    catalog.swapWith(newCatalog);  // old tree is freed when newCatalog goes out of scope

    cout << catalog.count() << " courses loaded successfully." << endl;
    return true;
}

//----------------------------------------------------------------------------
// Prints one course's title and its prerequisites (numbers and titles)
//----------------------------------------------------------------------------
void printCourse(const CourseTree& catalog, const string& input) {
    string courseNumber = toUpper(trim(input));
    const Course* course = catalog.search(courseNumber);

    if (course == nullptr) {
        cout << "Course \"" << trim(input) << "\" was not found." << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->name << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
        return;
    }

    cout << "Prerequisites:" << endl;
    for (const string& prereqNumber : course->prerequisites) {
        const Course* prereq = catalog.search(prereqNumber);
        cout << "   " << prereqNumber;
        if (prereq != nullptr) {
            cout << ", " << prereq->name;
        }
        cout << endl;
    }
}

//----------------------------------------------------------------------------
// Menu
//----------------------------------------------------------------------------
void displayMenu() {
    cout << endl;
    cout << "   1. Load Data Structure." << endl;
    cout << "   2. Print Course List." << endl;
    cout << "   3. Print Course." << endl;
    cout << "   9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

int main() {
    CourseTree catalog;
    string input;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        displayMenu();
        if (!getline(cin, input)) {
            break;  // end of input
        }
        string choice = trim(input);

        if (choice == "1") {
            cout << "Enter the name of the course data file: ";
            string fileName;
            getline(cin, fileName);
            fileName = trim(fileName);
            if (fileName.empty()) {
                cout << "Error: no file name entered." << endl;
            } else {
                loadCourses(fileName, catalog);
            }
        } else if (choice == "2") {
            if (catalog.isEmpty()) {
                cout << "Please load the course data first (option 1)." << endl;
            } else {
                cout << "Here is a sample schedule:" << endl << endl;
                catalog.printInOrder();
            }
        } else if (choice == "3") {
            if (catalog.isEmpty()) {
                cout << "Please load the course data first (option 1)." << endl;
            } else {
                cout << "What course do you want to know about? ";
                string courseInput;
                getline(cin, courseInput);
                if (trim(courseInput).empty()) {
                    cout << "Error: no course number entered." << endl;
                } else {
                    printCourse(catalog, courseInput);
                }
            }
        } else if (choice == "9") {
            break;
        } else {
            cout << (choice.empty() ? "That" : choice) << " is not a valid option." << endl;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}
