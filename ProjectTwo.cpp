//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Kaylie Rist
// Version     :
// Copyright   : Your copyright notice
// Description : Project Two
//============================================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

struct Course {
	std::string courseNumber;
	std::string courseTitle;
	std::vector<std::string> prerequisites;
};

struct Node {
	Course course;
	Node* left;
	Node* right;

	Node() {
		left = nullptr;
		right = nullptr;
	}

	Node(Course aCourse) : Node() {
		course = aCourse;
	}
};

class BinarySearchTree {
private:
	Node* root;

	void addNode(Node* node, Course course);
	void inOrder(Node* node);
	void destroyTree(Node* node);

public:
	BinarySearchTree();
	virtual ~BinarySearchTree();
	void InOrder();
	void Insert(Course course);
	Course Search(std::string courseNumber);
};

string trim(const string& str) {
	size_t first = str.find_first_not_of(" \t\r\n");
	if (first == string::npos) return "";
	size_t last = str.find_last_not_of(" \t\r\n");
	return str.substr(first, (last - first + 1));
}

void loadCourses(string csvPath, BinarySearchTree* bst) {
	ifstream file(csvPath);
	if (!file.is_open()) {
		cout << "Error: Could not find file " << csvPath << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (trim(line).empty()) continue;

		stringstream ss(line);
		string token;
		vector<string> tokens;

		while (getline(ss, token, ',')) {
			string cleaned = trim(token);
			if (!cleaned.empty()) {
				tokens.push_back(cleaned);
			}
		}

		if (tokens.size() < 2) {
			cout << "Format error: Skipping invalid ;ine -> " << line << endl;
			continue;
		}

		bst->insert(course);
	}

	file.close();
	cout << "Courses loaded successfully." << endl;
}

void printCourseList(BinarySearchTree* bst) {
	if (bst->isEmpty()) {
		cout << "Please load the course data first (Option 1).: << endl";
		return;
	}

	cout << "Here is a sample schedule:" << endl << endl;
	bst->printInOrder();
	cout << endl;
}

void printCourseInformation(BinarySearchTree* bst) {
	if (bst->isEmpty()){
		cout << "Please load the course data first (Option 1)." << endl;
		return;
	}

	cout << "What course would you like to select?";
	string targetCourse;
	cin >> targetCourse;

	for (char& c : targetCourse) {
		c = toupper(static_cast<unsignedchar>(c));
	}

	Course* course = bst->search(targetCourse);

	if (course == nullptr) {
		cout << "Course " << targetCourse << " not found." << endl;
		return;
	}

	cout << course->courseNumber << ", " << course->courseTitle << endl;

	if (course->prerequisites.empty()) {
		cout << "Prerequisites: none" << endl;
	} else {
		cout << "Prerequisites: ";
		for (size_t i = 0; i < course->prerequisites.size(); ++i) {
			string prereqNum = course->prerequisites[i];
			Course * prereqcourse = bst->search(prereqNum);

			cout << prereqNum;
			if (prereqCourse != nullptr) {
				cout << " (" << prereqCourse->courseTitle << ")";
			}

			if (i < course->prerequisites.size() - 1) {
				cout << ", ";
			}
		}
		cout << endl;
	}
}

bool loadAndValidateCourses(const std::string& fileName, BinarySearchTree* dataStructure);
void printAllCoursesSorted(BinarySearchTree* dataStructure);
void printCourseInformation(BinarySearchTree* dataStructure, const std::string& targetCourseNumber);


void mainMenu() {
	bool isDataLoaded = false;
	int choice = 0;

	BinarySearchTree* dataStructure = new BinarySearchTree();

	std::string fileName;
	std::string targetCourseNumber;

	std::cout<< "Welcome to the course planner." << std::endl;

	while (choice != 9) {
		std::cout<< "\n 1. Load Data Structure." << std::endl;
		std::cout<< " 2. Print Course List." << std::endl;
		std::cout<< " 3. Print Course." << std::endl;
		std::cout<< " 9. Exit." << std::endl;

		std::cout << "\nWhat would you like to select?";

		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Please enter a number." << std::endl;
			continue;
		}

		if (choice == 1) {
			std::cout << "Enter the file name: ";
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::getline(std::cin, fileName);

			if (loadAndValidateCourses(fileName, dataStructure)) {
				isDataLoaded = true;
			}
		}
		else if (choice == 2) {
			if (!isDataLoaded) {
				std::cout << "Error: Please load course data first (Option 1)." << std::endl;
			}
			else {
				printAllCoursesSorted(dataStructure);
			}
		}
		else if (choice == 3) {
			if (!isDataLoaded) {
				std::cout << "Error: Please load course data first (Option 1)." << std::endl;
			}
			else {
				std::cout << "Enter desired course: ";
				std::cin >> targetCourseNumber;
				std::transform(targetCourseNumber.begin(), targetCourseNumber.end(), targetCourseNumber.begin(), [](unsigned char c) { return std::toupper(c); });

				printCourseInformation(dataStructure, targetCourseNumber);
			}
		}
		else if (choice == 9) {
			std::cout << "Thank you for using the course planner!" << std::endl;
		}
		else {
			std::cout << choice << " is not a valid option." << std::endl;
		}
	}
	delete dataStructure;
}

int main() {
	mainMenu();
	return 0;
}
