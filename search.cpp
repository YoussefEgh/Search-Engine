#include "include/search.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

string cleanToken(const string& token) {
  string cleanedToken = "";

  int alphaCounter = 0;

  int startIndex = 0;
  while (ispunct(token[startIndex]) && startIndex < token.size()) {
    startIndex += 1;
  }

  int endIndex = token.size();
    while (ispunct(token[endIndex-1]) && endIndex > startIndex) {
    endIndex -= 1;
  }

  cleanedToken = token.substr(startIndex, endIndex-startIndex);

  for (char chr : cleanedToken) {
    if (isalpha(chr)) {
      ++alphaCounter;
    }
  }

  if (alphaCounter < 1) {
    return "";
  }

  for (char& letter : cleanedToken) {
    letter = tolower(letter);
  }

return cleanedToken;
}

set<string> gatherTokens(const string& text) {
    set<string> uniqueTokens;
    string token;
    istringstream iss(text);
    
    while (iss >> token) {
        string cleanedToken = cleanToken(token);
        if (!cleanedToken.empty()) {
            uniqueTokens.emplace(cleanedToken);
        }
    }

    return uniqueTokens;
}

int buildIndex(const string& filename, map<string, set<string>>& index) {
  set<string> tokenSet;
  ifstream infile;
  infile.open(filename);
  int numWebs = 0;
  string token;
  string url;

  if (!infile.is_open()) {
    cout << "Invalid filename." << endl;
    return 0;
  }

  while (getline(infile, url)) {
    getline(infile, token);

    tokenSet = gatherTokens(token);

    for (const auto& token : tokenSet) {
      index[token].emplace(url);
    }
  
    ++numWebs;
  }

  
  infile.close();
  return numWebs;
}

set<string> findQueryMatches(const map<string, set<string>>& index, const string& sentence) {
  
  istringstream iss(sentence);
  string token;

  set<string> querySet;
  bool firstToken = true;

  while (iss >> token) {
    string cleanedToken = cleanToken(token);
    char modifier = ' ';

    if (token[0] == '+') {
      modifier = '+';
      cleanedToken = cleanToken(token.substr(1));
    }
    else if (token[0] == '-') {
      modifier = '-';
      cleanedToken = cleanToken(token.substr(1));
    }

    auto it = index.find(cleanedToken);
    set<string> currentMatches;
    if (it != index.end()) {
      currentMatches = it->second;
    }

    if (firstToken) {
      querySet = currentMatches;
      firstToken = false;
    }
    else {
      if (modifier == ' ') {
        set<string> temp;
        set_union(querySet.begin(), querySet.end(), currentMatches.begin(), currentMatches.end(), inserter(temp, temp.begin()));
        querySet.swap(temp);
      }
      else if (modifier == '+') {
        set<string> intersected;
        set_intersection(querySet.begin(), querySet.end(), currentMatches.begin(), currentMatches.end(), inserter(intersected, intersected.begin()));
        querySet.swap(intersected);
      }
      else if (modifier == '-') {
        set<string> difference;
        set_difference(querySet.begin(), querySet.end(), currentMatches.begin(), currentMatches.end(), inserter(difference, difference.begin()));
        querySet.swap(difference);
      }
    }
  }
  return querySet;
}

void searchEngine(const string& filename) {
  map<string, set<string>> index;
  
  int numWebs = buildIndex(filename, index);

  cout << "Stand by while building index..." << endl;

  int numDistinctWords = index.size();

  cout << "Indexed " << numWebs << " pages containing " << numDistinctWords << " unique terms" << endl;

  string queryStr;

  while(true) {
      cout << "Enter query sentence (press enter to quit):" << endl;
    getline(cin, queryStr);

    if (queryStr.empty()) {
      break;
    }

    set<string> results = findQueryMatches(index, queryStr);

    cout << "Found " << results.size() << " matching pages" << endl;

    for (const string& url : results) {
      cout << url << endl;
    }
  }
  cout << "Thank you for searching!" << endl;
}