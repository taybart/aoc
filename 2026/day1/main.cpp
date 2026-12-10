#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
  string line;
  ifstream file("./sample.txt");
  // ifstream file("./input.txt");

  vector<int> ids;

  int max = 0;

  if (file.is_open()) {
    while (getline(file, line)) {
      int id = atoi(line.c_str());
      if (id > max) {
        max = id;
      }
      ids.push_back(id);
    }
    file.close();
  }
  vector<int> counts(max + 1, 0);

  for (int n : ids) {
    counts[n]++;
  }

  vector<pair<int, int>> top;
  for (int id = 0; id < counts.size(); ++id) {
    if (counts[id] > 0) {
      top.emplace_back(counts[id], static_cast<int>(id));
    }
  }

  // part 1
  size_t k = min<size_t>(3, top.size());
  partial_sort(top.begin(), top.begin() + k, top.end(), greater<>());
  int answer = 1;
  for (size_t j = 0; j < k; ++j) {
    answer *= top[j].second;
  }
  cout << "part 1: " << answer << '\n';

  // part 2
  partial_sort(top.begin(), top.begin() + k, top.end(), less<>());
  answer = 1;
  for (size_t j = 0; j < k; ++j) {
    answer *= top[j].second;
  }
  cout << "part 2: " << answer << '\n';
  return 0;
}
