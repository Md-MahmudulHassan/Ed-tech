EdTech Management System

A C++ console-based Education Technology Management System supporting Admins, Teachers, and Students. Features include user authentication, course management, and enrollment.

Features
- User Roles:
    - Admin
        - View all students
        - View all teachers
        - View all courses
        - Add new courses
    - Teacher
        - View assigned courses
    - Student
        - View enrolled courses
        - Enroll in courses

Data Persistence
- Users and courses are stored in JSON files:
    - users.json → user data
    - courses.json → courses and enrollments

Project Structure
Ed-tech/
├── main.cpp                         # Main program entry
├── Users.h / Users.cpp              # User, Admin, Teacher, Student classes
├── Course.h / Course.cpp            # Course class
├── DataManager.h / DataManager.cpp  # Load, save, display, enroll functions
├── users.json                       # Users data
├── courses.json                     # Courses data
└── README.md

Requirements
- C++ compiler (g++ recommended)
- nlohmann/json library for JSON parsing
- Terminal or command prompt

Installation & Running
- Using separate .cpp files:
    g++ main.cpp Users.cpp Course.cpp DataManager.cpp -o main
    ./main     # Linux/macOS
    main.exe   # Windows

- Using a single main.cpp file (all-in-one):
    g++ main.cpp -o main
    ./main     # Linux/macOS
    main.exe   # Windows

Usage
1. Launch the program.
2. Enter your email and password.
3. Access menu options based on your role:
     - Admin: Manage courses and view users
     - Teacher: View assigned courses
     - Student: View courses and enroll
4. Changes automatically update courses.json.

JSON Format
- users.json
[
    {
        "id": "1",
        "name": "John Doe",
        "email": "admin@example.com",
        "password": "admin123",
        "role": "admin"
    },
    {
        "id": "2",
        "name": "Jane Smith",
        "email": "teacher@example.com",
        "password": "teacher123",
        "role": "teacher"
    }
]

- courses.json
[
    {
        "courseID": "C101",
        "courseName": "Mathematics",
        "instructorName": "Jane Smith",
        "enrolledStudents": ["3"]
    }
]

Notes
- Ensure users.json and courses.json are in the same directory as the executable.
- Role-based menus are used for different user types.
- Enrolling in or adding courses automatically updates courses.json.

License
- This project is free to use, modify, and distribute.
- Credit is appreciated but not required.
