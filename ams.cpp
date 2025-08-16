#include <iostream>
#include <thread>
#include <istream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

string getCurrentDate() {
    time_t now = time(0);
    tm *ltm = localtime(&now);
    stringstream ss;
    ss << 1900 + ltm->tm_year << "-" 
       << setw(2) << setfill('0') << 1 + ltm->tm_mon << "-"
       << setw(2) << setfill('0') << ltm->tm_mday;
    return ss.str();
}

struct Record {
    int studentID;
    string firstName;
    string lastName;
    string username;
    string password;
    int grade;
    int num;
};

struct LoginRecord {
    string username;
    string password;
    int studentID;
};

struct Schedule {
    string date;
    string description;
    static bool compareByDate(const Schedule &a, const Schedule &b) { return a.date < b.date; } 
};


class Attendance {

// accessible by the users
public:
    Attendance(const string& executablePath) { initializePaths(executablePath); }
    void init_paths();
    void init();
    void init_record();
    void menu();
public:
    void admLogin();
    void admInterface();
    

    void studentMenu();
    void registerStudent();
    void deleteStd();
    void findStd();

    void attendanceMenu();
    void updateAbsentStudents();
    void viewByDate();
    void updateAttendance();
    
    void scheduleMenu();
    void addScheduleDate();
    void viewSchedule();
    void printNameList();
     
    void stdLogin();
    void stdInterface();
    void markAttendance(int studentID);
    void viewStudentAttendance(int studentID);
    
    void saverecords();
    void sortSchedule();
    void saveSchedule();

// only accessible in the function of the class
private:
    vector<Record> records;
    vector<LoginRecord> logins;
    vector<Schedule> schedules;

    bool file_exist(string filename);
    bool isDateScheduled(const string& date);

    int currentStdID;
    string currentUsername;

    // folder directories 
    string project_dir;
    string attendance_dir;
    string stdinfo_dir;
    string login_dir;
    string student_atte_dir;
    // file directories
    string stdlogin_dir;
    string admlogin_dir;
    string stdlist_dir;
    string allinfo_dir;
    string schedule_dir;

    void initializePaths(const string& executablePath) {
        // Extract directory from executable path
        size_t pos = executablePath.find_last_of("/\\");
        project_dir = (pos != string::npos) ? executablePath.substr(0, pos) : ".";
        replace(project_dir.begin(), project_dir.end(), '\\', '/');

        // Initialize all paths
        attendance_dir = project_dir + "/dat/attendance/";
        stdinfo_dir = project_dir + "/dat/std_info/";
        login_dir = project_dir + "/dat/login/";
        student_atte_dir = attendance_dir + "student/";

        // File paths
        stdlogin_dir = login_dir + "std_login.csv";
        admlogin_dir = login_dir + "adm_login.csv";
        stdlist_dir = stdinfo_dir + "std_list.csv";
        allinfo_dir = stdinfo_dir + "all_info.csv";
        schedule_dir = attendance_dir + "schedule.csv";
    }
};


bool Attendance::file_exist(string filename) {
    // check if the file exist
    ifstream fin(filename.c_str());
    return fin.good();
}

bool Attendance::isDateScheduled(const string& date) {
    return any_of(schedules.begin(), schedules.end(),
        [&date](const Schedule& s) { return s.date == date; });
}


void Attendance::init() {

    // create the folder automatically if the folder does not exist
    system(("mkdir \"" + login_dir + "\"").c_str() );
    system(("mkdir \"" + attendance_dir + "\"").c_str());
    system(("mkdir \"" + stdinfo_dir + "\"").c_str());
    system(("mkdir \"" + student_atte_dir + "\"").c_str());

    // initialize all the file required with headers
    if (!file_exist(stdlogin_dir)) {
        ofstream fin_stdlogin(stdlogin_dir.c_str());
        fin_stdlogin << "Username,Password,Student ID" << endl;
        fin_stdlogin.close();
    }
    if (!file_exist(stdlist_dir)) {
        ofstream fin_stdlist(stdlist_dir.c_str());
        fin_stdlist << "Student ID,First Name,Last Name" << endl;
        fin_stdlist.close();
    }
    
    if (!file_exist(allinfo_dir)) {
        ofstream fin_allinfo(allinfo_dir.c_str());
        fin_allinfo << "Stuednt ID,First Name,Last Name,Grade,Phone Number,Username,Password" << endl;
        fin_allinfo.close();
    }

    if (!file_exist(admlogin_dir)) {
        ofstream fin_admlogin(admlogin_dir.c_str());
        fin_admlogin << "Username,Password" << endl;
        fin_admlogin << "admin,admin" << endl;
        fin_admlogin.close();
    }

    if (!file_exist(schedule_dir)) {
        ofstream fin_schedule(schedule_dir.c_str());
        fin_schedule << "Date,Description" << endl;
        fin_schedule.close();
    }
}

void Attendance::init_record() {
    string line;
    ifstream fin_records(allinfo_dir.c_str());

    // skip the header in .csv file
    if (fin_records) {
        getline(fin_records, line);
    }
    // append every student info to the vector<Record> records
    while (getline(fin_records, line)) {
        istringstream iss(line);
        Record rec;
        string temp;

        if(!getline(iss, temp, ',')) continue; rec.studentID = stoi(temp);
        if(!getline(iss, rec.firstName, ',')) continue;
        if(!getline(iss, rec.lastName, ',')) continue;
        if(!getline(iss, temp, ',')) continue; rec.grade = stoi(temp);
        if(!getline(iss, temp, ',')) continue; rec.num = stoi(temp);
        if(!getline(iss, rec.username, ',')) continue;
        getline(iss, rec.password);
        records.push_back(rec);
    }
    fin_records.close();

    ifstream fin_login(stdlogin_dir.c_str());
    // skip the header in .csv file
    if (fin_login) {
        getline(fin_login, line);
    }
    // append every student login info to the vector<LoginRecord> logins
    while (getline(fin_login, line)) {
        istringstream iss(line);
        LoginRecord login;
        string temp;
        if (!getline(iss, login.username, ',')) continue;
        if (!getline(iss, login.password, ',')) continue;
        getline(iss, temp); login.studentID = stoi(temp);
        logins.push_back(login);
    }

    ifstream fin_schedule(schedule_dir.c_str());
    // skip the header in .csv file
    if (fin_schedule) {
        getline(fin_schedule, line);
    }
    // append every class upcoming in the vector
    while (getline(fin_schedule, line)) {
        istringstream iss(line);
        Schedule schedule;
        if(!getline(iss, schedule.date, ',')) continue;
        getline(iss, schedule.description);
        schedules.push_back(schedule);
    }
}


void Attendance::menu() {
    while (true) {
        // main menu
        system("cls");
        cout << "Attendance Management System" << endl;
	    cout << "-------------------------" << endl;
	    cout << "1. Student Login" << endl;;
	    cout << "2. Admin Login" << endl;	
	    cout << "0. Exit" << endl;
        cout << "-------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;
        if (choice == 1) {
            stdLogin();
        } else if (choice == 2) {
            admLogin();
        } else if (choice == 0) {
            cout << "Are you sure to exit this applicaiton? (y/n) ";
            char opt;
            cin >> opt;
            if (tolower(opt) == 121) {
                // save all the records into .csv file
                saverecords();
                exit(1);
            } else {
                menu();
            }
        } else {
            cout << "\nInvalid chocie. Please enter again." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::stdLogin() {
    system("cls");
    cout << "------ Student Login ------" << endl << endl;
    string username, password, line;
    
    cout << "Enter username: "; cin >> username;
    cout << "Enter password: "; cin >> password;

    // check those input one by one in the vector
    for (const auto& login : logins) {
        if(login.username == username && login.password == password) {
            currentStdID = login.studentID;
            currentUsername = login.username;
            cout << endl;
            cout << "Login Successful!" << endl;
            this_thread::sleep_for(chrono::seconds(1));
            stdInterface();
            return;
        }
    }
    // cannot find the user / wrong pw/username
    cout << "Wrong username/password or No such users. Please try again." << endl;
    cout << "Going back to menu? (y/n) ";
    char opt;
    cin >> opt;
    if (tolower(opt) == 110) {
        stdLogin();
    } else {
        menu();
    }
}

void Attendance::stdInterface() {
    while (true) {
        system("cls");
        cout << endl;
        cout << "           Student Menu" << endl;
        cout << "----------------------------------" << endl;
        cout << "1. Mark attendance for today" << endl;
        cout << "2. View my attendance" << endl;
        cout << "3. View Schedule" << endl;
        cout << "0. Main menu" << endl;
        cout << "----------------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        int opt;
        cin >> opt;
        if (opt == 1) {
            markAttendance(currentStdID);
        } else if (opt == 2) {
            viewStudentAttendance(currentStdID);
        } else if (opt == 3) {
            viewSchedule();
        } else if (opt == 0) {

            menu();
        } else {
            cout << "Invalid input. Please input again." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::markAttendance(int studentID) {
    string date = getCurrentDate();
    
    if (!isDateScheduled(date)) {
        cout << "No classes scheduled for today (" << date << "). Cannot mark attendance" << endl;
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }

    string filename = student_atte_dir + to_string(studentID) + ".csv";

    ifstream fin(filename.c_str());
    if (fin) {
        string line;
        while (getline(fin, line)) {
            if (line.find(date) != string::npos) {
                cout << "Attendance already marked for today" << endl;
                this_thread::sleep_for(chrono::seconds(2));
                return;
            }
        }
        fin.close();
    }

    if(!file_exist(filename)) {
        ofstream fout(filename.c_str());
        fout << "Date,Status" << endl;
        fout.close();
    }

    ofstream fout(filename.c_str(), ios::app);
    fout << date << ",Present" << endl;
    fout.close();

    cout << "Attendance marked successfully for today (" << date << ")!" << endl;
    this_thread::sleep_for(chrono::seconds(2));
}

void Attendance::viewStudentAttendance(int studentID) {
    system("cls");
    
    // Find student record
    auto studentIt = find_if(records.begin(), records.end(),
        [studentID](const Record& rec) { return rec.studentID == studentID; });
    
    if (studentIt == records.end()) {
        cout << "Student not found!" << endl;
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }

    // Display header
    cout << "------ Attendance Record ------" << endl;
    cout << "Student ID: " << studentID << endl;
    cout << "Name: " << studentIt->firstName << " " << studentIt->lastName << endl;
    cout << "------------------------------" << endl;
    cout << left << setw(12) << "Date" << "Status" << endl;
    cout << "---------------------" << endl;
    
    // Read and display attendance
    string filename = student_atte_dir + to_string(studentID) + ".csv";
    ifstream file(filename);
    
    if (!file) {
        cout << "No attendance records found." << endl;
    } else {
        vector<pair<string, string>> attendanceEntries; 
        
        string line;
        getline(file, line); // Skip header
        
        while (getline(file, line)) {
            istringstream iss(line);
            string date, status;
            if (getline(iss, date, ',') && getline(iss, status)) {
                attendanceEntries.push_back(make_pair(date, status));
            }
        }
        
        // Sort by date (newest first)
        sort(attendanceEntries.rbegin(), attendanceEntries.rend());
        
        // Display records
        for (const auto& entry : attendanceEntries) { 
            cout << setw(12) << entry.first << entry.second << endl;
        }
        
        // Calculate stats
        int total = attendanceEntries.size();
        int present = count_if(attendanceEntries.begin(), attendanceEntries.end(),
            [](const pair<string, string>& e) { return e.second == "Present"; });
        
        cout << "---------------------" << endl;
        cout << "Present: " << present << "/" << total << " days ("
             << fixed << setprecision(1) << (100.0 * present / max(1, total)) 
             << "%)" << endl;
    }
    
    cout << "\nPress any key to continue...";
    cin.ignore();
    cin.get();
}

void Attendance::admLogin() {
    system("cls");
    
    cout << "------ Admin Login ------" << endl << endl;
    string username, password, line;
    
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;
    cout << endl;

    // open admlogin.csv
    ifstream fin(admlogin_dir.c_str());
    if (fin.fail()) {
        cout << "Error in file opening!" << endl;
        exit(1);
    } else if (fin.good()) {
        // skip header line in .csv
        getline(fin, line);
    }
    bool founded = false;
    while(getline(fin, line)) {
        // parse the data in a line separated by ,
        istringstream iss(line);
        string dat_username, dat_password;
        if (!getline(iss, dat_username, ',')) continue;
        getline(iss, dat_password);
        if (username == dat_username && password == dat_password) {
            // indicate the username and pw matches
            founded = true;
        }
    }
    fin.close();
    
    if (founded) {
        cout << "Login successful!" << endl;
        this_thread::sleep_for(chrono::seconds(1));
        admInterface();
    } else {
        cout << "Wrong username/password or No such users. Please try again." << endl;
        cout << "Going back to menu? (y/n) ";
        char opt;
        cin >> opt;
        if (tolower(opt) == 110) {
            admLogin();
        } else {
            menu();
        }
    }
}

void Attendance::admInterface() {
    while (true) {
        system("cls");
        cout << endl;
        cout << "             Admin Menu" << endl;
        cout << "-------------------------------------" << endl;
        cout << "1. Student Management" << endl;
        cout << "2. Attendance Management" << endl;  // New grouped option
        cout << "3. Class Schedule Management" << endl;
        cout << "0. Main menu" << endl;
        cout << "-------------------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        
        int opt;
        cin >> opt;
        
        if (opt == 1) {
            studentMenu();
        } else if (opt == 2) { 
            attendanceMenu();
        } else if (opt == 3) {
            scheduleMenu();
        } else if (opt == 0) {
            menu();
        } else {
            cout << "Invalid choice!" << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::studentMenu() {
    while (true) {
        system("cls");
        cout << endl;
        cout << "          Student Management" << endl;
        cout << "-------------------------------------" << endl;
        cout << "1. Register a student" << endl;
        cout << "2. Delete a student by Student_ID" << endl;
        cout << "3. View the student info by Student_ID" << endl;
        cout << "0. Back to Admin Menu" << endl;
        cout << "-------------------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        int opt;
        cin >> opt;

        // cases of the admin menu
        if (opt == 1) {
            registerStudent();
        } else if (opt == 2) {
            deleteStd();
        } else if (opt == 3) {
            findStd();
        } else if (opt == 0) {
            admInterface();
        } else {
            cout << "Invalid input. Please input again." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::registerStudent() {
    Record rec;
    system("cls");
    cout << " ------ Student Registration Form ------ " << endl << endl;
    cout << "Student First Name: "; cin >> rec.firstName;
    cout << "Student Last Name: "; cin >> rec.lastName;
    cout << "Grade: "; cin >> rec.grade;
    cout << "Phone Number: "; cin >> rec.num;
    cout << "Student Username: "; cin >> rec.username;
    cout << "Student Password: "; cin >> rec.password;
    cout << endl;
    
    // create individual .csv file
    string filename = stdinfo_dir + rec.username + ".csv";
    if (file_exist(filename)) {
        cout << "The student is already registered in the system." << endl;
    } else {
        // if the vector is empty -> id = 1000, else the id = last id + 1
        rec.studentID = records.empty() ? 1000 : records.back().studentID + 1;

        // append new students into the vectors
        logins.push_back({rec.username, rec.password, rec.studentID});
        records.push_back(rec);
        
        // save the records instantly
        saverecords();

        cout << "Registration successful." << endl;
        this_thread::sleep_for(chrono::seconds(2));
    }
}

void Attendance::deleteStd() {
    system("cls");
    cout << "------ Delete Student by StudentID -------" << endl;

    printNameList();

    int idToDelete;
    cout << "Enter Student ID to delete: ";
    cin >> idToDelete;

    // assigned iterator to matches idToDelete and the studentID exist in the vector
    auto itr = find_if(records.begin(), records.end(),
        [idToDelete](const Record &rec) { return rec.studentID == idToDelete; });

    // iterator cannot matches any of the id in the vector
    if (itr == records.end()) {
        cout << "Student with ID " << idToDelete << " not found!" << endl;
    } else {
        string filename = stdinfo_dir + itr->username + ".csv";
        if (remove(filename.c_str())) {
            // cannot delete students .csv file
            cout << "Error while deleting student file" << endl;
        } else {
            // remove the student info from the vector<Records> records
            records.erase(itr);
            // remove the student login info from the vector<LoginRecord> logins
            logins.erase(
                remove_if(logins.begin(), logins.end(),
                    [idToDelete](const LoginRecord &rec) { return rec.studentID == idToDelete; })
            );
            // save the changes instantly into .csv files
            saverecords();
            cout << "Student deleted successfully." << endl;
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}

void Attendance::findStd() {
    system("cls");
    int idToFind;
    cout << "------ Find Student by Student_ID ------" << endl;
    
    printNameList();
    cout << "Enter Student ID to view: "; cin >> idToFind;

    // assigne iterator to find the existence of the student
    auto itr = find_if(records.begin(), records.end(),
        [idToFind](const Record &rec) { return rec.studentID == idToFind; });
    
    // the Student_ID input cannot found in the vector
    if (itr == records.end()) {
        cout << "Student with ID " << idToFind << " not found." << endl;
    } else {
        // print out all the personal information of the corresponding student
        system("cls");
        cout << "------ Student Information ------" << endl;
        cout << endl;
        cout << "ID: " << itr->studentID << endl;
        cout << "First Name: " << itr->firstName << endl;
        cout << "Last Name: " << itr->lastName << endl;
        cout << "Grade: " << itr->grade << endl;
        cout << "Phone Number: " << itr->num << endl;
        cout << "Username: " << itr->username << endl;
        cout << "Password: " << itr->password << endl;
        cout << endl;
        cout << "Press any key to continue...";
        getchar(); getchar();
    }
}

void Attendance::attendanceMenu() {
    while (true) {
        system("cls");
        cout << endl;
        cout << "           Attendance Management" << endl;
        cout << "------------------------------------------------" << endl;
        cout << "1. Mark Absent for today." << endl;
        cout << "2. View student attendance record by StudentID" << endl;
        cout << "3. View attendance by date" << endl;
        cout << "4. Update student's attendance by studentID" << endl;
        cout << "0. Back to Admin Menu" << endl;
        cout << "------------------------------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        int opt;
        cin >> opt;

        if (opt == 1) {
            updateAbsentStudents();
        } else if (opt == 2) {
            int student_id;
            system("cls");
            cout << "------ Find Student by Student_ID -----" << endl;
            printNameList();
            cout << "Enter your choice: ";
            cin >> student_id;
            currentStdID = student_id;
            viewStudentAttendance(currentStdID);
        } else if (opt == 3) {
            viewByDate();
        } else if (opt == 4) {
            updateAttendance();
        } else if (opt == 0) {
            admInterface();
        } else {
            cout << "Invalid input. Please try again." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::updateAbsentStudents() {
    string today = getCurrentDate();
    
    // Only proceed if today is a scheduled class day
    if (!isDateScheduled(today)) {
        return;
    }

    // Check each student's attendance for today
    for (auto& record : records) {
        string filename = student_atte_dir + to_string(record.studentID) + ".csv";
        bool attended = false;

        // Check if student has marked attendance
        ifstream fin(filename);
        if (fin) {
            string line;
            while (getline(fin, line)) {
                if (line.find(today) != string::npos) {
                    attended = true;
                    break;
                }
            }
            fin.close();
        }

        // If not attended, mark as absent
        if (!attended) {
            ofstream fout(filename, ios::app);
            if (!file_exist(filename) || fout.tellp() == 0) {
                fout << "Date,Status" << endl;
            }
            fout << today << ",Absent" << endl;
            fout.close();
        }
    }
    cout << "Changes has been made." << endl;
    this_thread::sleep_for(chrono::seconds(2));
}

void Attendance::viewByDate() {
    system("cls");
    string date;
    cout << "Enter date (YYYY-MM-DD): ";
    cin >> date;
    
    cout << "\n------ Attendance on " << date << " ------" << endl;
    cout << left << setw(10) << "ID" << setw(20) << "Name" << "Status" << endl;
    cout << "----------------------------------" << endl;
    
    int present = 0, total = 0;
    for (const auto& record : records) {
        string filename = student_atte_dir + to_string(record.studentID) + ".csv";
        ifstream file(filename);
        string status = "Absent"; // Default
        
        if (file) {
            string line;
            while (getline(file, line)) {
                if (line.find(date) != string::npos) {
                    status = line.substr(line.find(',') + 1);
                    break;
                }
            }
        }
        
        cout << setw(10) << record.studentID 
             << setw(20) << (record.firstName + " " + record.lastName)
             << status << endl;
             
        if (status == "Present") present++;
        total++;
    }
    
    cout << "----------------------------------" << endl;
    cout << "Summary: " << present << " present / " << total << " students ("
         << fixed << setprecision(1) << (100.0 * present / total) << "%)" << endl;
    cout << "Press any key to continue...";
    cin.ignore(); cin.get();
}

void Attendance::updateAttendance() {
    system("cls");
    cout << "------ Update Attendance ------" << endl;
    
    printNameList();
    
    int id;
    string date;
    cout << "\nEnter Student ID: ";
    cin >> id;
    cout << "Enter date (YYYY-MM-DD): ";
    cin >> date;
    
    string newStatus;
    cout << "New status (Present/Absent): ";
    cin >> newStatus;
    
    string filename = student_atte_dir + to_string(id) + ".csv";
    vector<string> lines;
    bool updated = false;
    
    ifstream fin(filename);
    if (fin) {
        string line;
        getline(fin, line); // Keep header
        lines.push_back(line);
        
        while (getline(fin, line)) {
            if (line.find(date) != string::npos) {
                line = date + "," + newStatus;
                updated = true;
            }
            lines.push_back(line);
        }
        fin.close();
    }
    
    if (!updated) {
        lines.push_back(date + "," + newStatus);
    }
    
    ofstream fout(filename);
    for (const auto& line : lines) {
        fout << line << endl;
    }
    
    cout << "Attendance updated successfully!" << endl;
    this_thread::sleep_for(chrono::seconds(2));
}

void Attendance::scheduleMenu() {
    while (true) {
        system("cls");
        cout << endl;
        cout << "       Schedule Management" << endl;
        cout << "----------------------------------" << endl;
        cout << "1. Add new class date" << endl;
        cout << "2. View scheduled dates" << endl;
        cout << "0. Back to Admin Menu" << endl;
        cout << "----------------------------------" << endl;
        cout << endl;
        cout << "Enter your choice: ";
        int opt;
        cin >> opt;
        
        if (opt == 1) {
            addScheduleDate();
        } else if (opt == 2) {
            viewSchedule();
        } else if (opt == 0) {
            admInterface();
        } else {
            cout << "Invalid input. Please try again." << endl;
            this_thread::sleep_for(chrono::seconds(1));
        }
    }
}

void Attendance::addScheduleDate() {
    system("cls");
    cout << "------ Add New Class Date ------" << endl;
    cout << endl;
    cout << "Enter date (YYYY-MM-DD): ";
    Schedule schedule;
    cin >> schedule.date;
    
    // Simple date validation
    if (schedule.date.length() != 10 || schedule.date[4] != '-' || schedule.date[7] != '-') {
        cout << "Invalid date format. Please use YYYY-MM-DD format." << endl;
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }

    if (isDateScheduled(schedule.date)) {
        cout << "This date is already in the schedule." << endl;
    } else {
        cout << "Description: ";
        cin.ignore();
        getline(cin, schedule.description);
        schedules.push_back(schedule);
        saveSchedule();
        cout << endl;
        cout << "-----------------------------" << endl;
        cout << "Schedule added successfully!" << endl;
    }
    this_thread::sleep_for(chrono::seconds(2));
}

void Attendance::viewSchedule() {
    system("cls");
    sortSchedule();
    cout << "------ View Schedule -------" << endl;
    cout << endl;
    cout << left << setw(12) << "Date" << "Description" << endl;
    // list out all of the students in the list
    for (const auto& schedule: schedules) {
        cout << setw(12) << schedule.date << schedule.description << endl;
    }
    cout << endl;
    cout << "Press any key to continue...";
        getchar(); getchar();
}

void Attendance::saverecords() {
    // overwrite the .csv file
    ofstream save_stdlist(stdlist_dir.c_str());
    ofstream save_allrec(allinfo_dir.c_str());

    // create the header for clser indication
    save_stdlist << "Student ID,First Name,Last Name" << endl;
    save_allrec << "Student ID,First Name,Last Name,Grade,Phone Number,Username,Password" << endl;

    // save the student info one by one into .csv file
    for (const auto& rec : records) {
        save_stdlist << rec.studentID << "," << rec.firstName << "," << rec.lastName << endl;
        save_allrec << rec.studentID << "," << rec.firstName << "," << rec.lastName << "," << rec.grade << "," << rec.num << "," << rec.username << "," << rec.password << endl;
    }
    save_stdlist.close();   
    save_allrec.close();
    
    // save the student login info one by one into .csv file
    ofstream save_login(stdlogin_dir.c_str());
    save_login << "Username,Password,Student ID" <<  endl;
    for (const auto& login : logins) {
        save_login << login.username << "," << login.password << "," << login.studentID << endl;
    }
    save_login.close();
}

void Attendance::sortSchedule() {
    sort(schedules.begin(), schedules.end(), Schedule::compareByDate);
}

void Attendance::saveSchedule() {
    sortSchedule();

    // save all classes into .csv file
    ofstream fout(schedule_dir.c_str());
    fout << "Date,Description" << endl;

    for (const auto& schedule : schedules) {
        fout << schedule.date << "," << schedule.description << endl;
    }
    fout.close();
}

void Attendance::printNameList() {
    // list out all of the students in the list
    cout << endl;
    cout << "Current Students:" << endl;
    cout << endl;
    for (const auto& rec: records) {
        cout << "ID: " << rec.studentID << "| Name: " << rec.firstName << " " << rec.lastName << endl;
    }
    cout << endl;
}

// main function
int main(int argc, char* argv[]) {
    // define class module
    Attendance atte(argv[0]);
    atte.init();
    atte.init_record();
    atte.menu();
    system("cls");
    return 0;
}   
