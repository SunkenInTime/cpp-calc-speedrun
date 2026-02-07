// #include <cctype>
#include <iostream>
#include <map>
#include <string>
#include <unordered_set>
#include <vector>
using namespace std;

bool isSeparator(char c ){
    static const std::unordered_set<char> separators = {'+', '-', '*', '/'};


    return separators.count(c); // If this higher than zero then it's there for sure
}

enum OperatorTypes {
    addition,
    subtraction,
    multiplication,
    division
};

map<char, OperatorTypes> operationMap = {
    { '+',addition},
    { '-',subtraction},
    { '/',division},
    { '*',multiplication},
};


int main(){
    string input;
    vector<OperatorTypes> operationList{};
    vector<double> numberList{};

    std::cout << "Hello, World!" << std::endl;

    getline(cin, input);
    string token;

    for (char c : input){
        if(isspace(c)){
            if(!token.empty()){
                numberList.push_back(stod(token));
                cout << token << endl;
                token.clear();
            }

        }else if (isSeparator(c)){
            if(!token.empty()){
                //Makes soo much sence
                numberList.push_back(stod(token));   // ← MISSING LINE
                operationList.push_back(operationMap.at(c));
                cout << token << endl;
                token.clear();
            }
        }else{
            token += c;
        }
    }
    if(!token.empty()){
        cout << token << endl;
        numberList.push_back(stod(token));
        token.clear();
    }

    //op they just suck

    for (int i = 0; i < operationList.size(); ++i){//

        if (i + 1 >= numberList.size()) break;
        OperatorTypes op = operationList[i];
        double ans{};
        if (op == multiplication || op == division){
            switch (op) {


            case multiplication:
                ans = numberList[i] * numberList[i+1]; //Probab
                break;
            case division:
                ans = numberList[i] / numberList[i+1]; //Probab
                break;
            default:
              break;
            }
            numberList[0] = ans;
            numberList.erase(numberList.begin() + (i+1));
            operationList.erase(operationList.begin() + i);
            i--;
        }
    }

    for (int i = 0; i < operationList.size(); i++){//
        OperatorTypes op = operationList[i];
        double ans{};

        if (i + 1 >= numberList.size()) break;
        if (op == addition || op == subtraction){
            switch (op) {


            case addition:
                ans = numberList[i] + numberList[i+1]; //Probab
                break;
            case subtraction:
                ans = numberList[i] - numberList[i+1]; //Probab
                break;
            default:
              break;
            }
            numberList[0] = ans;
            numberList.erase(numberList.begin() + (i+1));
            operationList.erase(operationList.begin() + i);
            i--;
        }
    }

    cout << numberList[0] << endl;



    return 0;
}
