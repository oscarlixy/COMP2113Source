#include <iostream>
#include <string>
using namespace std;

void findandreplace(string &ori, string old, string new_str){
    size_t pos = ori.find(old);
    while(pos != string::npos){
        ori.replace(pos, old.size(),new_str);
        pos = ori.find(old, pos+new_str.size());
    }
}

int main(){
    string ori_str;
    string old_str;
    string new_str;
    getline(cin, ori_str);
    getline(cin, old_str);
    getline(cin, new_str);
    findandreplace(ori_str, old_str, new_str);
    cout << ori_str << endl;
    return 0;
}