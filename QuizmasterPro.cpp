#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ye class main class hai jis mai sary users k common cheezain hain (Admin, Teacher, Student k liye)
class User {
protected:
    string username;
    string password;

public:
    // login function jo har user k liye alag hogi
    virtual void login() = 0;

    // menu function jo har user k liye alag hogi
    virtual void showMenu() = 0;
};

// Admin class - ye admin k sary kaam handle karti hai jesy teachers ko manage karna
class Admin : public User {
    public:
        // admin ka login check karta hai aur login karwata hai
        void login() override {
            cout << "\n Admin Login\n";
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;

            // Hardcoded credentials (for admin)
            if (username == "admin" && password == "1234") {
                cout << "\n---- Login successful!\n";
                showMenu(); // If login is successful, show the admin menu
            } else {
                cout << "\n Incorrect username or password. Try again.\n";
            }
        }

        // admin ko usky options dikhata hai
        void showMenu() override {
            int choice;
            do {
                cout << "\n>> Admin Menu:\n";
                cout << "1. Add a new teacher\n";
                cout << "2. Reset teacher password\n";
                cout << "3. View all registered teachers\n";
                cout << "4. Logout\n";
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice) {
                    case 1:
                        addTeacher();
                        break;
                    case 2:
                        resetTeacherPassword();
                        break;
                    case 3:
                        viewAllTeachers();
                        break;
                    case 4:
                        cout << "Logging out...\n";
                        break;
                    default:
                        cout << "Invalid choice. Try again.\n";
                }
            } while (choice != 4);
        }

        // system mai registered teachers ki list dikhata hai
        void viewAllTeachers() {
            cout << "\n>> Registered Teachers:\n";

            ifstream file("teachers.txt");
            string line;
            int count = 0;

            while (getline(file, line)) {
                size_t firstComma = line.find(',');
                size_t secondComma = line.find(',', firstComma + 1);

                string username = line.substr(0, firstComma);
                string subject = line.substr(secondComma + 1);

                cout << ">> " << username << " | Subject: " << subject << "\n";
                count++;
            }
            file.close();

            if (count == 0) {
                cout << "No teachers registered yet.\n";
            }
        }

    private:
        // naye teacher ka account banata hai aur file mai save karta hai
        void addTeacher() {
            string teacherName, teacherSubject, teacherPassword;

            cout << "\n>> Add New Teacher\n";
            cout << "Enter teacher's username: ";
            cin >> teacherName;
            cout << "Enter subject name: ";
            cin >> teacherSubject;
            cout << "Enter password: ";
            cin >> teacherPassword;

            // Save the teacher details to a file
            ofstream file("teachers.txt", ios::app); // append mode
            if (file.is_open()) {
                file << teacherName << "," << teacherPassword << "," << teacherSubject << "\n";
                file.close();
                cout << "Teacher added successfully!\n";
            } else {
                cout << " Error writing to file.\n";
            }
        }

        // teacher ka password change karne k liye
        void resetTeacherPassword() {
            string targetUsername, newPassword;
            cout << "\nReset Teacher Password\n";
            cout << "Enter teacher's username: ";
            cin >> targetUsername;
            cout << "Enter new password: ";
            cin >> newPassword;

            ifstream inFile("teachers.txt");
            ofstream tempFile("temp_teachers.txt");
            string line;
            bool updated = false;

            while (getline(inFile, line)) {
                size_t firstComma = line.find(',');
                size_t secondComma = line.find(',', firstComma + 1);

                string username = line.substr(0, firstComma);
                string password = line.substr(firstComma + 1, secondComma - firstComma - 1);
                string subject = line.substr(secondComma + 1);

                if (username == targetUsername) {
                    tempFile << username << "," << newPassword << "," << subject << "\n";
                    updated = true;
                } else {
                    tempFile << line << "\n";
                }
            }

            inFile.close();
            tempFile.close();

            remove("teachers.txt");
            rename("temp_teachers.txt", "teachers.txt");

            if (updated) {
                cout << "Password reset successfully for " << targetUsername << ".\n";
            } else {
                cout << " Teacher not found.\n";
            }
        }
};


// Teacher class - ye teacher k sary kaam handle karti hai jesy quiz banana
class Teacher : public User {
    public:
        // teacher ki file se details check karke login karwata hai
        void login() override {
            cout << "\n>> Teacher Login\n";
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;

            ifstream file("teachers.txt");
            bool found = false;
            string line;

            while (getline(file, line)) {
                size_t firstComma = line.find(',');
                size_t secondComma = line.find(',', firstComma + 1);

                string fileUsername = line.substr(0, firstComma);
                string filePassword = line.substr(firstComma + 1, secondComma - firstComma - 1);
                string fileSubject = line.substr(secondComma + 1);

                if (fileUsername == username && filePassword == password) {
                    subject = fileSubject;
                    found = true;
                    break;
                }
            }
            file.close();

            if (found) {
                cout << "-- Login successful! Subject: " << subject << endl;
                showMenu();
            } else {
                cout << "-- Invalid username or password.\n";
            }
        }

        // teacher ko uske options dikhata hai
        void showMenu() override {
            int choice;
            do {
                cout << "\n>> Teacher Menu (" << subject << "):\n";
                cout << "1. Add quiz questions\n";
                cout << "2. Enroll a student\n";
                cout << "3. View enrolled students\n";
                cout << "4. Logout\n";            
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice) {
                    case 1:
                        addQuizQuestions();
                        break;
                    case 2:
                        enrollStudent();
                        break;
                    case 3:
                        viewEnrolledStudents();
                        break;
                    case 4:
                        cout << "Logging out...\n";
                        break;
                    default:
                        cout << "Invalid choice. Try again.\n";
                }

            } while (choice != 3);
        }

    private:
        string subject;

        // teacher k subject mai enrolled students ki list dekhata hai
        void viewEnrolledStudents() {
            cout << "\n>> Students Enrolled in " << subject << ":\n";

            ifstream file("enrollments.txt");
            string line;
            int count = 0;

            while (getline(file, line)) {
                size_t comma = line.find(',');
                string studentName = line.substr(0, comma);
                string subjectName = line.substr(comma + 1);

                if (subjectName == subject) {
                    cout << "--" << studentName << "\n";
                    count++;
                }
            }
            file.close();

            if (count == 0) {
                cout << "No students enrolled in this subject yet.\n";
            }
        }

        // teacher ko apne subject k liye quiz questions banane deta hai
        void addQuizQuestions() {
            int numQuestions;
            cout << "\n>> Add Quiz Questions for " << subject << "\n";
            cout << ">> How many questions would you like to add? (1-10)";
            cin >> numQuestions;
            cin.ignore(); // clear newline

            ofstream quizFile("quiz_" + subject + ".txt", ios::app);

            for (int i = 0; i < numQuestions; i++) {
                string questionText;
                string options[4];
                int correctOption;

                cout << "\nEnter question " << i + 1 << ": ";
                getline(cin, questionText);

                for (int j = 0; j < 4; j++) {
                    cout << "Option " << j + 1 << ": ";
                    getline(cin, options[j]);
                }

                cout << "Enter correct option number (1-4): ";
                cin >> correctOption;
                cin.ignore();

                // Write to file
                quizFile << questionText << "\n";
                for (int j = 0; j < 4; j++) {
                    quizFile << j + 1 << ") " << options[j] << "\n";
                }
                quizFile << correctOption << "\n";
            }

            quizFile.close();
            cout << "-- Questions added successfully!\n";
        }

        // naye student ko teacher k subject mai add karta hai
        void enrollStudent() {
            string studentUsername;
            cout << "\n-- Enroll Student in " << subject << "\n";
            cout << "-- Enter student's username: ";
            cin >> studentUsername;

            ofstream enrollFile("enrollments.txt", ios::app);
            enrollFile << studentUsername << "," << subject << "\n";
            enrollFile.close();

            cout << "Student enrolled successfully.\n";
        }
};

// Student class - ye student k sary kaam handle karti hai jesy quiz dena
class Student : public User {
    public:
        // naya student account banata hai
        void registerStudent() {
            cout << "\n>> Student Registration\n";
            cout << "-- Choose a username: ";
            cin >> username;
            cout << "-- Choose a password: ";
            cin >> password;

            ofstream file("students.txt", ios::app);
            file << username << "," << password << "\n";
            file.close();

            cout << "-- Registration successful! You can now log in.\n";
        }

        // student ki file se details check karke login karwata hai
        void login() override {
            cout << "\n>> Student Login\n";
            cout << "-- Enter username: ";
            cin >> username;
            cout << "-- Enter password: ";
            cin >> password;

            ifstream file("students.txt");
            string line;
            bool found = false;

            while (getline(file, line)) {
                size_t commaPos = line.find(',');
                string fileUsername = line.substr(0, commaPos);
                string filePassword = line.substr(commaPos + 1);

                if (fileUsername == username && filePassword == password) {
                    found = true;
                    break;
                }
            }
            file.close();

            if (found) {
                cout << "--Login successful!\n";
                showMenu();
            } else {
                cout << "-- Invalid username or password.\n";
            }
        }

        // student ko uske options dikhata hai
        void showMenu() override {
            int choice;
            do {
                cout << "\n>> Student Menu:\n";
                cout << "1. Enroll in a subject\n";
                cout << "2. Take a quiz\n";
                cout << "3. View my results\n";
                cout << "4. Logout\n";
                cout << "Enter your choice: ";
                cin >> choice;

                switch (choice) {
                    case 1:
                        enrollInSubject();
                        break;
                    case 2:
                        takeQuiz();
                        break;
                    case 3:
                        viewResults();
                        break;
                    case 4:
                        cout << "Logging out...\n";
                        break;
                    default:
                        cout << "Invalid choice. Try again.\n";
                }
            } while (choice != 4);
        }

    private:
        // student ko naye subject mai enroll karne k liye
        void enrollInSubject() {
            string subject;
            cout << "\n>> Enroll in a Subject\n";
            cout << "Enter subject name: ";
            cin >> subject;

            ofstream file("enrollments.txt", ios::app);
            file << username << "," << subject << "\n";
            file.close();

            cout << "-- Enrolled in " << subject << " successfully.\n";
        }

        // student ko quiz dene ka system
        void takeQuiz() {
            string subject;
            cout << "\n>> Take a Quiz\n";
            cout << ">> Enter subject name: ";
            cin >> subject;

            // Step 1: Check enrollment
            ifstream enrollFile("enrollments.txt");
            string line;
            bool enrolled = false;

            while (getline(enrollFile, line)) {
                size_t comma = line.find(',');
                string studentName = line.substr(0, comma);
                string enrolledSubject = line.substr(comma + 1);

                if (studentName == username && enrolledSubject == subject) {
                    enrolled = true;
                    break;
                }
            }
            enrollFile.close();

            if (!enrolled) {
                cout << " You are not enrolled in this subject. Please enroll first.\n";
                return;
            }

            // Step 2: Open the quiz file
            ifstream quizFile("quiz_" + subject + ".txt");
            if (!quizFile.is_open()) {
                cout << " No quiz found for subject: " << subject << "\n";
                return;
            }

            string lineText;
            int score = 0;
            int totalQuestions = 0;

            cout << "\n>> Starting quiz on subject: " << subject << "\n";

            while (getline(quizFile, lineText)) {
                string question = lineText;
                string options[4];
                for (int i = 0; i < 4; i++) {
                    getline(quizFile, options[i]);
                }
                string correctAnswerLine;
                getline(quizFile, correctAnswerLine);
                int correctOption = stoi(correctAnswerLine);

                // Step 3: Ask question
                cout << "\n " << question << "\n";
                for (int i = 0; i < 4; i++) {
                    cout << options[i] << "\n";
                }

                int userAnswer;
                cout << "Your answer (1-4): ";
                cin >> userAnswer;

                // Step 4: Immediate Feedback
                if (userAnswer == correctOption) {
                    cout << " Correct!\n";
                    score++;
                } else {
                    cout << " Wrong. Correct answer was option " << correctOption << "\n";
                }

                totalQuestions++;
            }
            quizFile.close();

            // Step 5: Final summary
            int percentage = (score * 100) / totalQuestions;
            char grade;
            if (percentage >= 90) grade = 'A';
            else if (percentage >= 75) grade = 'B';
            else if (percentage >= 50) grade = 'C';
            else grade = 'F';

            ofstream resultFile("results.txt", ios::app);
            resultFile << username << " | " << subject << " | " << score << "/" << totalQuestions
                    << " | " << percentage << "% | Grade: " << grade << "\n";
            resultFile.close();

            cout << "\n Quiz Completed!\n";
            cout << "-----------------------------\n";
            cout << "Score      : " << score << "/" << totalQuestions << "\n";
            cout << "Percentage : " << percentage << "%\n";
            cout << "Grade      : " << grade << "\n";
            cout << "-----------------------------\n";
        }

        // student k sarey results dikhata hai
        void viewResults() {
            ifstream file("results.txt");
            string line;
            bool found = false;

            cout << "\n>> Your Quiz Results:\n";

            while (getline(file, line)) {
                if (line.find(username) == 0) { // Line starts with student username
                    cout << line << "\n";
                    found = true;
                }
            }
            file.close();

            if (!found) {
                cout << "No results found.\n";
            }
        }
};

// Main function - program ka start point
// User ko choice deta hai k wo Admin/Teacher/Student mai se kya use karna chahta hai
int main() {
    int roleChoice;

    cout << ">> Welcome to Quiz Master Pro\n";
    cout << "Select your role:\n";
    cout << "1. Admin\n";
    cout << "2. Teacher\n";
    cout << "3. Student\n";
    cout << "Enter your choice: ";
    cin >> roleChoice;

    if (roleChoice == 1) {
        Admin adminUser;
        adminUser.login();
    } else if (roleChoice == 2) {
        Teacher teacherUser;
        teacherUser.login();
    } else if (roleChoice == 3) {
        int studentAction;
        cout << "\n1. Register as new student\n";
        cout << "2. Login as existing student\n";
        cout << "Enter your choice: ";
        cin >> studentAction;

        Student studentUser;
        if (studentAction == 1) {
            studentUser.registerStudent();
        } else if (studentAction == 2) {
            studentUser.login();
        } else {
            cout << "-- Invalid input.\n";
        }
    } else {
        cout << "-- Invalid role selection.\n";
    }

    return 0;
}

