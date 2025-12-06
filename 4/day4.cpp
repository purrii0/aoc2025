#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

bool validRoll(vector<string> &list, int row, int col) {
  int rollCount = 0;
  for (int i = row - 1; i <= row + 1; i++) {
    for (int j = col - 1; j <= col + 1; j++) {
      if (i < 0 || j < 0 || i >= list.size() || j >= list[i].size() ||
          (i == row && j == col))
        continue;
      if (list[i][j] == '@')
        rollCount++;
    }
  }
  if (rollCount < 4)
    list[row][col] = '.';
  return rollCount < 4;
}

int rolls(vector<string> &list) {
  int ans = 0;
  for (int i = 0; i < list.size(); i++) {
    for (int j = 0; j < list[i].size(); j++) {
      if (list[i][j] == '.')
        continue;
      if (validRoll(list, i, j))
        ans++;
    }
  }

  return ans;
}

int main() {
  ifstream ipFile("./day4.txt");
  vector<string> list;

  string line;
  while (getline(ipFile, line)) {
    list.push_back(line);
  }

  int totalAns = 0;
  int ans = rolls(list);
  totalAns += ans;
  while (ans > 0) {
    ans = rolls(list);
    totalAns += ans;
  }
  cout << totalAns << endl;

  return 0;
}
