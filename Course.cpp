#include <iostream>
#include <vector>
#include <string>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

class Course
{
private:
    string courseID, courseName, instructorName;
    vector<string> enrolledStudents;

public:
    Course(string id, string name, string instructor)
        : courseID(id), courseName(name), instructorName(instructor) {}

    string getID() const { return courseID; }
    string getInstructor() const { return instructorName; }

    void enrollStudent(const string &studentID)
    {
        enrolledStudents.push_back(studentID);
    }

    void displayCourseInfo() const
    {
        cout << "Course ID: " << courseID
             << "\nCourse Name: " << courseName
             << "\nInstructor: " << instructorName
             << "\nStudents: ";
        for (auto &s : enrolledStudents)
            cout << s << " ";
        cout << endl;
    }

    json toJson() const
    {
        return json{
            {"courseID", courseID},
            {"courseName", courseName},
            {"instructorName", instructorName},
            {"enrolledStudents", enrolledStudents}};
    }

    static Course fromJson(const json &j)
    {
        Course c(j["courseID"], j["courseName"], j["instructorName"]);
        for (auto &id : j["enrolledStudents"])
            c.enrollStudent(id);
        return c;
    }
};
