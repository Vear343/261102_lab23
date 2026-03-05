#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename, vector<string>& names, vector<int>& scores, vector<char>& grade){
    ifstream source;
    source.open(filename);
    string textline;
    char format[] = "%[^:]:%d %d %d";
    char name[128];
    int a, b, c, sum;
    while (getline(source, textline)){
        sscanf(textline.c_str(), format, name, &a, &b, &c);
        sum = a + b + c;
        names.push_back(string(name));
        scores.push_back(sum);
        grade.push_back(score2grade(sum));
    }
}

void getCommand(string& command, string& key){
    cout << "Please input your command:\n";
    cin >> command >> key;
}

void searchName(vector<string> names, vector<int> scores, vector<char> grades, string key){
    int size = names.size();
    cout << "---------------------------------\n";
    for (int i = 0; i < size; i++){
        if (toUpperStr(names[i]) == key){
            cout << names[i] << "'s score = " << scores[i] << endl;
            cout << names[i] << "'s grade = " << grades[i] << endl;
        }
    }
    cout << "---------------------------------\n";
}

void searchGrade(vector<string> names, vector<int> scores, vector<char> grades, string key){

}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}
