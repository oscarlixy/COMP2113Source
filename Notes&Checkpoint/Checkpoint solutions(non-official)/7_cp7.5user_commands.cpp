// Handling user commands

#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
struct course_rec{
    string course_code;
    string course_title;
    string course_lecturer;
};

int main() {
	string input;
    course_rec course[MAX];
    int count = 0;
    string cc;
	cin >> input;
	while (input != "exit") {
		if (input == "add") {
		    cin >> course[count].course_code >> course[count].course_title >> course[count].course_lecturer;
		    count++;
		}
		if (input == "show") {
		    cin >> cc;
			for (int i = 0; i < MAX; i++){
                if (course[i].course_code == cc)
                    cout << "Name: " << course[i].course_title << ", Lecturer: " << course[i].course_lecturer << endl;
            }
        }
		cin >> input;
	}
	return 0;
}