#include <iostream>
#include <string>
using namespace std;

class User
{
protected:
    string id, name, email, password, role;

public:
    User(string uid, string uname, string uemail, string upass, string urole)
        : id(uid), name(uname), email(uemail), password(upass), role(urole) {}

    virtual ~User() = default;

    string getID() const { return id; }
    string getRole() const { return role; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPass() const { return password; }

    virtual void displayInfo() const
    {
        cout << "ID: " << id << "\nName: " << name << "\nRole: " << role << endl;
    }
};

class Admin : public User
{
public:
    Admin(string uid, string uname, string uemail, string upass)
        : User(uid, uname, uemail, upass, "admin") {}

    void displayInfo() const override
    {
        cout << "Admin: " << name << " (" << email << ")" << endl;
    }
};

class Teacher : public User
{
public:
    Teacher(string uid, string uname, string uemail, string upass)
        : User(uid, uname, uemail, upass, "teacher") {}

    void displayInfo() const override
    {
        cout << "Teacher: " << name << " (" << email << ")" << endl;
    }
};

class Student : public User
{
public:
    Student(string uid, string uname, string uemail, string upass)
        : User(uid, uname, uemail, upass, "student") {}

    void displayInfo() const override
    {
        cout << "Student: " << name << " (" << email << ")" << endl;
    }
};
