#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

vector<string> splitString(string &text, char delimiter) {
  vector<string> res;
  string token;
  istringstream tokenStream(text);

  while (getline(tokenStream, token, delimiter)) {
    res.push_back(token);
  }

  return res;
}

int freshIngrediant(vector<string> &ranges, vector<long long> &ingrediants) {
  int num = 0;

  for (long long i : ingrediants) {
    for (string s : ranges) {
      vector<string> a = splitString(s, '-');
      if (i >= stoll(a[0]) && i <= stoll(a[1])) {
        num++;
        break;
      }
    }
  }

  return num;
}

long long freshIngrediant2(vector<string> &ranges) {
  long long ans = 0;
  vector<pair<long long, long long>> sorted;
  for (string s : ranges) {
    vector<string> a = splitString(s, '-');
    sorted.push_back({stoll(a[0]), stoll(a[1])});
  }
  sort(sorted.begin(), sorted.end());
  vector<pair<long long, long long>> merged;
  for (auto &[start, end] : sorted) {
    if (merged.empty() || start > merged.back().second) {
      merged.push_back({start, end});
    } else {
      merged.back().second = max(merged.back().second, end);
    }
  }

  for (auto &p : merged) {
    ans += p.second - p.first + 1;
  }

  return ans;
}

int main() {
  ifstream ipFile("./day5.txt");

  vector<long long> ingrediants;
  vector<string> ranges;

  bool range = true;
  string line;
  while (getline(ipFile, line)) {
    if (line == "") {
      range = false;
      continue;
    }
    if (range)
      ranges.push_back(line);
    else
      ingrediants.push_back(stoll(line));
  }
  cout << freshIngrediant(ranges, ingrediants) << endl;
  cout << freshIngrediant2(ranges) << endl;
  return 0;
}
