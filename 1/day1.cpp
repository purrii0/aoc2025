#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

int crackPass(vector<string>& list)
{
  int st = 50;
  int oneCount = 0;

  for(string s: list)
  {
    char d = ' ';
    int amt = 0;
    for(char c: s)
    {
      if(c >= 'A' && c <= 'Z') d = c;
      if(c >= '0' && c <= '9') amt = amt * 10 + (c - '0');
    }
    for(int i = 0; i < amt; i++)
    {
      if(d == 'R')
      {
        st++;
        if(st == 100) st = 0;
        if(st == 0) oneCount++;
      } else {
        st --;
        if(st == -1) st = 99;
        if(st == 0) oneCount++;
      }
    }
  }

  return oneCount;
}

int main(int argc, char ** argv)
{
  if(argc < 2) return 1;
  ifstream inpFile(argv[1]);
  vector<string> ip;

  if(!inpFile.is_open())
  {
    cerr << "Error Opening File" << endl;
    return 1;
  }

  string line;
  while(getline(inpFile, line))
  {
    ip.push_back(line);
  }

  cout << crackPass(ip) << endl;

  return 0;
}
