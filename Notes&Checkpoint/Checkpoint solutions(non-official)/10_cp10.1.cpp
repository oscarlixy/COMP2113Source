#include <iostream>
#include <string>
#include <list>
using namespace std;

struct student{
    string name;
    string major;
    string stu_num;
};


int main(){
    list<student> stu;
    string command;
    student s;
    while (cin >> command){
        if (command == "Add"){
            cin >> s.name >> s.major >> s.stu_num;
            stu.push_back(s);
            cout << "Added Successfully" << endl;
        }
        else if (command == "Search"){
            cin >> s.name >> s.major;
            if (stu.size() == 0)
                cout << "No Record found" << endl;
            for (int i = 0; i < stu.size(); i++){
                if (stu.front().name == s.name && stu.front().major == s.major){
                    cout << "Student Number:" << stu.front().stu_num << endl;
                    break;
                }
                else if (i == stu.size()-1 || stu.size() == 0){
                    cout << "No Record found" << endl;
                }
                else {
                    stu.push_back(stu.front());
                    stu.pop_front();
                }
            }
        }
        else if (command == "Quit"){
            cout << "Bye";
            break;
        }
    }
}

