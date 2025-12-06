#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> splitString(const string &s, char delimiter) {
  vector<string> tokens;
  string token;
  istringstream tokenStream(s);
  while (getline(tokenStream, token, delimiter)) {
    tokens.push_back(token);
  }
  return tokens;
}

string repeat(string& p, int l)
{
  string res = "";
  for(int i = 0; i < l; i++)
  {
    res += p;
  }
  return res;
}

bool isRepeating(const string &n) {
  int len = n.size();
  for(int i = 1; i <= len / 2; i++)
  {
    if(len % i == 0)
    {
      string pattern = n.substr(0, i);
      string repeated = repeat(pattern, len / i);
      if(repeated == n) return true;
    }
  }
  return false;
}

long long invalidIdSum(vector<string> &tokens) {
  long long ans = 0;
  for (string s : tokens) {
    vector<string> nums = splitString(s, '-');
    for (long long k = stoll(nums[0]); k <= stoll(nums[1]); k++) {
      if (isRepeating(to_string(k)))
        ans += k;
    }
  }
  return ans;
}

int main() {
  ifstream ipFile("./day2.txt");
  if (!ipFile.is_open()) {
    cerr << "Error Opening File" << endl;
    return 1;
  }

  string ranges = "";
  string line;
  while (getline(ipFile, line)) {
    ranges += line;
  }

  vector<string> token = splitString(ranges, ',');
  cout << invalidIdSum(token) << endl;

  return 0;
}
