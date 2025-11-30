#include <iostream>
#include <vector>

#include "DataManager.cpp"

using namespace std;

class User;
class Course;

// Forward declarations
vector<User *> loadUsers(const string &);
vector<Course> loadCourses(const string &);
User *authenticate(const vector<User *> &, const string &, const string &);
void saveCourses(const string &, const vector<Course> &);
void displayAllStudents(const vector<User *> &);
void displayAllTeachers(const vector<User *> &);
void displayAllCourses(const vector<Course> &);
void displayUserCourses(const User *, const vector<Course> &);
void enrollStudentToCourse(vector<Course> &, const string &, const string &);
void addCourse(vector<Course> &);

int main()
{
    auto users = loadUsers("users.json");
    auto courses = loadCourses("courses.json");

    string email, pass;
    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> pass;

    User *user = authenticate(users, email, pass);
    if (!user)
    {
        cout << "Invalid credentials.\n";
        return 1;
    }

    user->displayInfo();

    int choice;
    if (user->getRole() == "admin")
    {
        do
        {
            cout << "\n1. View Students\n2. View Teachers\n3. View Courses\n4. Add Course\n0. Exit\nChoice: ";
            cin >> choice;
            if (choice == 1)
                displayAllStudents(users);
            else if (choice == 2)
                displayAllTeachers(users);
            else if (choice == 3)
                displayAllCourses(courses);
            else if (choice == 4)
                addCourse(courses);
        } while (choice != 0);
    }
    else
    {
        do
        {
            cout << "\n1. View My Courses\n";
            if (user->getRole() == "student")
                cout << "2. Enroll in Course\n";
            cout << "0. Exit\nChoice: ";
            cin >> choice;
            if (choice == 1)
                displayUserCourses(user, courses);
            else if (choice == 2 && user->getRole() == "student")
            {
                string cid;
                cout << "Enter Course ID: ";
                cin >> cid;
                enrollStudentToCourse(courses, cid, user->getID());
            }
        } while (choice != 0);
    }

    saveCourses("courses.json", courses);

    for (auto *u : users)
        delete u;
    return 0;
}
