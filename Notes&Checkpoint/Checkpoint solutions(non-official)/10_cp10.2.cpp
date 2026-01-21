#include <iostream>
#include <string>
#include <vector>

using namespace std;

void print(vector<string> &s){
    cout << "Items: ";
    for (int i = 0; i < s.size(); i++){
        if (i == s.size()-1)
            cout << s[i] << endl;
        else
            cout << s[i] << ", ";
    }
    if (s.empty())
        cout << endl;
}

int main(){
    vector<string> sl;
    print(sl);
    sl.push_back("eggs");
    sl.push_back("milk");
    sl.push_back("sugar");
    sl.push_back("chocolate");
    sl.push_back("flour");
    print(sl);
    sl.pop_back();
    print(sl);
    sl.push_back("coffee");
    print(sl);
    for (auto i = 0; i < sl.size(); ++i){
        if (sl[i] == "sugar"){
            sl.erase(sl.begin() + i);
            sl.insert(sl.begin()+i, "honey");
        }
    }
    print(sl);
    for (auto i = 0; i < sl.size(); ++i){
        if (sl[i] == "milk"){
            sl.erase(sl.begin() + i);
        }
    }
    print(sl);
}