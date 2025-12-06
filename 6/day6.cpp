#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

vector<string> splitString(string text, char delimiter) {
  istringstream ss(text);
  vector<string> res;
  string token;
  while (getline(ss, token, delimiter)) {
    if (token == "" || token == " ")
      continue;
    res.push_back(token);
  }
  return res;
}

long compute(vector<string> &list) {
  vector<string> signs = splitString(list[list.size() - 1], ' ');
  vector<vector<long>> numList;
  for (int i = 0; i < list.size() - 1; i++) {
    vector<string> a = splitString(list[i], ' ');
    vector<long> l;
    for (string k : a) {
      if (k == "" || k == " ")
        continue;
      l.push_back(stol(k));
    }
    numList.push_back(l);
  }
  vector<long> ansList;
  for (int i = 0; i < signs.size(); i++) {
    long ans = signs[i] == "+" ? 0 : 1;
    for (vector<long> &k : numList) {
      if (signs[i] == "+")
        ans += k[i];
      else
        ans *= k[i];
    }
    ansList.push_back(ans);
  }
  long total = 0;
  for (long ans : ansList)
    total += ans;
  return total;
}

long compute2(vector<string> &lines) {
  if (lines.empty())
    return 0;

  int n = lines.size();
  long ans = 0;
  int j = 0;

  while (true) {
    int i = j;
    j++;

    while (j < lines[n - 1].size()) {
      if (lines[n - 1][j] == '+' || lines[n - 1][j] == '*')
        break;
      j++;
    }

    long tmp = (lines[n - 1][i] == '+' ? 0 : 1);
    char op = lines[n - 1][i];

    int k = j - (j == lines[n - 1].size() ? 1 : 2);

    for (int p = k; p >= i; p--) {
      long num = 0;
      for (int q = 0; q < n - 1; q++) {
        if (lines[q][p] == ' ')
          continue;
        long digit = lines[q][p] - '0';
        num = num * 10 + digit;
      }

      if (op == '+') {
        tmp = tmp + num;
      } else {
        tmp = tmp * num;
      }
    }

    ans += tmp;

    if (j == lines[n - 1].size()) {
      break;
    }
  }

  return ans;
}

int main() {
  vector<string> list;

  ifstream ipFile("./day6.txt");

  string line;
  while (getline(ipFile, line)) {
    list.push_back(line);
  }

  cout << compute(list) << endl;
  cout << compute2(list) << endl;
  return 0;
}
