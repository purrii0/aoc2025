#include <fstream>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

int maxNum1(string val) {
  int maxVal = -1;
  for (int i = 0; i < val.size() - 1; i++) {
    for (int j = i + 1; j < val.size(); j++) {
      maxVal = max(maxVal, (val[i] - '0') * 10 + (val[j] - '0'));
    }
  }
  return maxVal;
}

long long maxNum2(string val) {
  int idx = 12, i = 0, l = 0;

  long long ans = 0;

  while (l < 12) {
    int j = val.size() - idx;
    int maxVal = -1, maxIdx = i;

    for (int k = i; k <= j; k++) {
      int n = val[k] - '0';
      if (maxVal < n) {
        maxVal = n;
        maxIdx = k;
      }
    }

    i = maxIdx + 1;
    ans = ans * 10 + maxVal;

    l++;
    idx--;
  }

  return ans;
}

long long maxJoltage(vector<string> &list) {
  long long ans = 0;
  for (string c : list)
    ans += maxNum2(c);
  return ans;
}

int main() {
  ifstream ipFile("./day3.txt");
  if (!ipFile.is_open()) {
    cout << "Error Opening Files" << endl;
    return 1;
  }
  string line;
  vector<string> list;
  while (getline(ipFile, line)) {
    list.push_back(line);
  }
  cout << maxJoltage(list) << endl;
  return 0;
}
