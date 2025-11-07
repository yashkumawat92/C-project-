#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<limits>
using namespace std;

fstream sfile;
fstream rfile;
class student{
public:
    double total_marks;
    int total_subjects;
    string name,branch,batch,regno,dob,section,year;
    vector<string> subjects;
    vector<double> marks;
    char save;
    student(){

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    void enterdetails() {

    cout << "Enter student NAME : ";
    getline(cin, name);
    cout << "Enter student Registration number : ";
    getline(cin, regno);
    cout << "Enter student Date Of Birth: ";
    getline(cin, dob);
    cout << "Enter student CURRENT YEAR OF STUDY: ";
    getline(cin, year);
    cout << "Enter student BATCH(YYYY-YYYY) : ";
    getline(cin, batch);
    cout << "Enter student SECTION : ";
    getline(cin, section);
    cout << "Enter student branch : ";
    getline(cin, branch);

    cout << "Enter to Save(Y/N): ";
    cin >> save;

    if (save == 'Y') {
        ofstream sfile("Student_details.txt", ios::app); // use .txt instead of .docx for clarity
        if (!sfile.is_open()) {
            cout << "Error: Could not open file for saving.\n";
            return;
        }

        sfile << "\n=============================\n";
        sfile << "NAME: " << name << endl;
        sfile << "Registration number: " << regno << endl;
        sfile << "Date Of Birth: " << dob << endl;
        sfile << "CURRENT YEAR OF STUDY: " << year << endl;
        sfile << "BATCH: " << batch << endl;
        sfile << "SECTION: " << section << endl;
        sfile << "BRANCH: " << branch << endl;
        sfile << "=============================\n";

        sfile.close();
        cout << "Student details saved successfully!\n";
    } else if (save == 'N') {
        cout << "Thanks, info not saved in file\n";
    } else {
        cout << "Please enter Y or N in capital.\n";
    }
}

    void showdetails(student&sobj){
        cout<<"NAME: "<<sobj.name<<endl;
        cout<<"Regestration number: "<<sobj.regno<<endl;
        cout<<"Date Of Birth: "<<sobj.dob<<endl;
        cout<<"CURRENT YEAR OF STUDY: "<<sobj.year<<endl;
        cout<<"BATCH: "<<sobj.batch<<endl;
        cout<<"SECTION: "<<sobj.section<<endl;
        cout<<"subjects and marks respectively"<<endl;
        try{
            // use sobj.subjects (was using this->subjects erroneously)
            if(!sobj.subjects.empty()){
                for (size_t i = 0; i < sobj.subjects.size(); ++i) {
                    cout<<sobj.subjects[i] << " : " <<sobj.marks[i] << endl;
                }
            }
            else{
                throw "No subject information now:";
            }
        }
        catch(const char* msg){
            cout<<msg<<endl;
        }
        string str;
        // read from the same .docx filename used for writes
        ifstream infile("Student_details.docx");
        if(!infile.is_open()){
            cout << "Could not open Student_details.docx for reading." << endl;
            return;
        }
        // print file contents line by line (no skipping first line)
        while (getline(infile, str)) {
            cout << str << endl;
        }
        infile.close();
    }
void result(student&sobj){
    rfile.open("student_scorecard.docx",ios::app);
    cout<<"Please enter passing marks:"<<endl;
    double p;
    cin>>p;
    cout<<"Please enter maximum marks :"<<endl;
    double em;
    cin>>em;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline before getline
    cout<<"Enter name of examination :"<<endl;
    string noe;
    getline(cin, noe);
    rfile<<"\n                "<<noe<<endl;
    rfile<<"This result is for "<<sobj.name<<" with regestration number "<<sobj.regno<<endl;
    rfile<<"Passing marks is :"<<p<<endl;
    if (sobj.marks.empty()) {
        cout << "No marks available to calculate result." << endl;
        rfile<< "No marks available to calculate result." << endl;
        rfile.close();
        return;
    }
    total_marks = 0;
    total_subjects = sobj.marks.size();
    for (double m : sobj.marks) {
        total_marks += m;
    }

    double average = total_marks / total_subjects;
    double percentage = (total_marks / (total_subjects * em)) * 100;
    cout << "Total Marks: " << total_marks << endl;
    cout << "Average Marks: " << average << endl;
    cout << "Percentage: " << percentage << "%" << endl;
    rfile << "Total Marks: " << total_marks << endl;
    rfile << "Average Marks: " << average << endl;
    rfile << "Percentage: " << percentage << "%" << endl;

    bool pass = true;
    for (double m : sobj.marks) {
        if (m < p) {
            pass = false;
            break;
        }
    }

    if (pass) {
        cout << "Result: PASS" << endl;
        rfile << "Result: PASS" << endl;
    } else {
        cout << "Result: FAIL" << endl;
        rfile << "Result: FAIL" << endl;
    }
    rfile.close();
}
};
class faculty{
    string fname;
    int fnum;
public:
    faculty(){
        fnum=1;
    }
    friend void insert(faculty&tobj){
        cout<<"enter faculty name :"<<endl;
        cin>>tobj.fname;
        cout<<"enter faculty registration number :"<<endl;
        // read registration number into a local variable instead of overwriting fname
        string fregno;
        cin>>fregno;
        // If you later need to store it, add a member; currently we avoid overwriting fname.
    }
};

class score:public student{
public:
    int k=0;
    void displayMarks(student&sobj) {
        while(1){
            char c;
            cout<<"1. Display subjects and marks \n2. Exit"<<endl;
            cin >> c;
            switch(c){
                case '1':
                    cout<<"subjects and marks respectively"<<endl;
                    for (size_t i = 0; i < sobj.subjects.size(); ++i) {
                        cout << sobj.subjects[i] << " : " << sobj.marks[i] << endl;
                    }
                    break;
                case '2':
                    return;
                default:
                    cout<<"enter valid choice"<<endl;
            }
        }
    }

    void enterMarks(faculty&fobj,student&sobj) {

        static string s;
        static double m;
        // cout<<"Great to see you professor "<<fobj.name<<endl;
        while(1){
            char c;
            cout<<"\n1. Enter subjects and marks \n2. Exit\n3. Save subjects and marks entry"<<endl;
            cin >> c;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            switch(c){
                case '1':
                    cout<<"enter subject and marks respectively"<<endl;
                    cout<<"subject "<<k+1<<":";
                    getline(cin,s);
                    cout<<"marks of subject "<<k+1<<":";
                    cin >> m;
                    // consume newline so next getline works
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    sobj.subjects.push_back(s);
                    sobj.marks.push_back(m);

                    k++;
                    break;
                case '2':
                    return;
                case '3':
                    {
                        
                        ofstream ofs;
                        ofs.open("Student_details.txt", ios::app);
                        if(!ofs.is_open()){
                            cout<<"Unable to open Student_details.docx for saving"<<endl;
                            break;
                        }
                        else{
                            cout<<"subject  and marks details of "<<sobj.name<<" with reg no as :"<<sobj.regno<<endl;
                        for (size_t i = 0; i < sobj.subjects.size(); ++i) {
                            ofs << sobj.subjects[i] << " : " << sobj.marks[i] << endl;
                        }
                    }
                        ofs.close();
                        cout<<"save success \n";
                    }
                    break;
                default:
                    cout<<"enter valid choice"<<endl;
            }
        }
    }
};

int main(){
    cout << "\n\n                 Welcome to Student Result Management System\n";
    faculty f;
    score obj;
    vector<student> stud;
    char c;

    while (true) {
        cout << "Enter your choice:\n1. Enter details of new student\n2. Enter marks of student (RECENT)\n3. Exit\n4. Make Result of recent student\n5. Details of last entry\n6.Names of all student entered"<<endl;
        cin >> c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (c) {
            case '1': {
                student si;
                si.enterdetails();
                stud.push_back(si);
                obj.enterMarks(f, stud.back());
                break;
            }
            case '2': {
                if (stud.empty()) {
                    cout << "No student data available.\n";
                } else {
                    obj.enterMarks(f, stud.back());
                }
                break;
            }
            case '3': {
                cout << "Exiting...\n";
                return 0;
            }
            case '4':
                    if(stud.empty()){
                        cout<<"No student data available to make result."<<endl;
                    } else {
                        cout<<"result is in file named student_scorecard.docx"<<endl;
                        stud.back().result(stud.back());
                    }
                    break;
            case '5':
                    if(stud.empty()){
                        cout<<"No entries to show."<<endl;
                    } else {
                        cout<<"Details of last entry.... "<<endl;
                        stud.back().showdetails(stud.back());
                    }
                    break;
            case '6':
                    if(stud.empty()){
                        cout<<"No students entered yet."<<endl;
                    } else {
                        cout<<"Here the names of all students :"<<endl;
                        for (student &i : stud){
                            cout<<i.name<<endl;
                        }
                    }
                    break;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
