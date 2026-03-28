#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

using namespace std;

int getgrade(string f)
{
    size_t first = f.find('[');
    size_t last = f.find(']');
    int val;

    if (first != std::string::npos && last != std::string::npos && last > first) 
    {
        std::string numStr = f.substr(first + 1, last - first - 1);
        val = std::stoi(numStr);
    }
    return val;
}

int findClosest(const vector<int> &arr, int target) 
{
    int res = arr[0];
    for (int i = 1; i < arr.size(); i++) 
    {
        if (abs(arr[i] - target) <= abs(res - target)) 
        {
            res = arr[i];
        }
    }
    return res;
}

int main()
{
  int agrade;
  int bgrade;
  int cgrade;
  int qos;
  int finalgrade;
  int gradeband;
  vector<int> gbm = {0, 10, 20, 30, 35, 42, 45, 48, 52, 55, 58, 62, 65, 68, 74, 80, 87, 94, 100};

  ifstream file ("data.csv");
  string row;
  vector<vector<string>> students;

  while (getline(file, row))
  {
    stringstream ss(row);
    string cell;
    vector<string> local;
    while(getline(ss, cell, ','))
    {
      local.push_back(cell);
    }
    students.push_back(local);
  }

  for (auto s: students)
  {
    agrade = getgrade(s[10]); 
    bgrade = getgrade(s[18]); 
    cgrade = getgrade(s[22]);
    qos = getgrade(s[24]);  
    finalgrade = (agrade*0.35) + (bgrade*0.35) + (cgrade * 0.2) + (qos * 0.1);
    gradeband = findClosest(gbm, finalgrade);

    ofstream MyFile("feedbackOutput/" + s[0] + s[1] + ".txt");
    MyFile << "Hi " << s[0] << ", "
    <<"\n"
    <<"\nHere is your feedback for your recent CO1008 assessment."
    <<"\n"
    <<"\n --- Network A ---"
    <<"\n"
    <<"\nRequirement 1: " << s[3]
    <<"\nRequirement 2: " << s[4]
    <<"\nRequirement 3: " << s[5]
    <<"\nRequirement 4: " << s[6]
    <<"\nRequirement 5: " << s[7]
    <<"\nRequirement 6: " << s[8]
     <<"\nRequirement 7: " << s[9]
    <<"\n"
    <<"\nFeedback: " << s[10]
    <<"\n"
    <<"\n --- Network B ---"
    <<"\n"
    <<"\nRequirement 1: " << s[11]
    <<"\nRequirement 2: " << s[12]
    <<"\nRequirement 3: " << s[13]
    <<"\nRequirement 4: " << s[14]
    <<"\nRequirement 5: " << s[15]
    <<"\nRequirement 6: " << s[16]
    <<"\nRequirement 7: " << s[17]
    <<"\n"
    <<"\nFeedback: " << s[18]
    <<"\n"
    <<"\n --- Network C ---"
    <<"\n"
    <<"\nRequirement 1: " << s[19]
    <<"\nRequirement 2: " << s[20]
    <<"\nRequirement 3: " << s[21]
    <<"\n"
    <<"\nFeedback: " << s[22]
    <<"\n"
    <<"\n --- Quality of solution ---"
    <<"\n"
    <<"\nRequirement 1: " << s[23]
    <<"\n"
    <<"\nFeedback: " << s[24]
    <<"\n"
    <<"\n --- Final Grade ---"
    <<"\n"
    <<"\nGrade Banded Mark: " << gradeband
    ;
  }
file.close();
}