#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

#include "Users.cpp"
#include "Course.cpp"

// Load users from JSON
vector<User *> loadUsers(const string &filename)
{
    vector<User *> users;
    ifstream file(filename);
    if (!file.is_open())
        return users;

    json data;
    file >> data;

    for (auto &u : data)
    {
        string id = u["id"], name = u["name"], email = u["email"], pass = u["password"], role = u["role"];
        if (role == "admin")
            users.push_back(new Admin(id, name, email, pass));
        else if (role == "teacher")
            users.push_back(new Teacher(id, name, email, pass));
        else
            users.push_back(new Student(id, name, email, pass));
    }
    return users;
}

// Load courses from JSON
vector<Course> loadCourses(const string &filename)
{
    vector<Course> courses;
    ifstream file(filename);
    if (!file.is_open())
        return courses;

    json data;
    file >> data;

    for (auto &c : data)
        courses.push_back(Course::fromJson(c));

    return courses;
}

// Authenticate user
User *authenticate(const vector<User *> &users, const string &email, const string &password)
{
    for (auto *u : users)
        if (u->getEmail() == email && u->getPass() == password)
            return u;
    return nullptr;
}

// Save courses to JSON
void saveCourses(const string &filename, const vector<Course> &courses)
{
    json j;
    for (auto &c : courses)
        j.push_back(c.toJson());

    ofstream file(filename);
    file << j.dump(4);
}

// Display helpers
void displayAllStudents(const vector<User *> &users)
{
    for (auto *u : users)
        if (u->getRole() == "student")
            u->displayInfo();
}

void displayAllTeachers(const vector<User *> &users)
{
    for (auto *u : users)
        if (u->getRole() == "teacher")
            u->displayInfo();
}

void displayAllCourses(const vector<Course> &courses)
{
    for (auto &c : courses)
        c.displayCourseInfo();
}

void displayUserCourses(const User *user, const vector<Course> &courses)
{
    for (auto &c : courses)
    {
        auto j = c.toJson();
        bool teach = user->getRole() == "teacher" && c.getInstructor() == user->getName();
        bool stud = user->getRole() == "student" &&
                    find(j["enrolledStudents"].begin(), j["enrolledStudents"].end(), user->getID()) != j["enrolledStudents"].end();
        if (teach || stud)
            c.displayCourseInfo();
    }
}

void enrollStudentToCourse(vector<Course> &courses, const string &courseID, const string &studentID)
{
    for (auto &c : courses)
    {
        if (c.getID() == courseID)
        {
            c.enrollStudent(studentID);
            cout << "Student enrolled!\n";
            return;
        }
    }
    cout << "Course not found.\n";
}

void addCourse(vector<Course> &courses)
{
    string id, name, instructor;

    cout << "Enter Course ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Course Name: ";
    getline(cin, name);

    cout << "Enter Instructor Name: ";
    getline(cin, instructor);

    courses.emplace_back(id, name, instructor);
    cout << "Course added.\n";
}
