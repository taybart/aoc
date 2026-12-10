#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum color {
  start = -1,
  red,
  orange,
  yellow,
  green,
  blue,
  violet,
};

color next_color(color c) {
  switch (c) {
  case start:
  case red:
    return orange;
  case orange:
    return yellow;
  case yellow:
    return green;
  case green:
    return blue;
  case blue:
    return violet;
  case violet:
    return red;
  default:
    return red;
  }
}
color char_to_color(char c) {
  switch (c) {
  case 'r':
    return red;
  case 'o':
    return orange;
  case 'y':
    return yellow;
  case 'g':
    return green;
  case 'b':
    return blue;
  case 'v':
    return violet;
  default:
    return red;
  }
}

char color_to_char(color c) {
  switch (c) {
  case red:
    return 'r';
  case orange:
    return 'o';
  case yellow:
    return 'y';
  case green:
    return 'g';
  case blue:
    return 'b';
  case violet:
    return 'v';
  default:
    return 'r';
  }
}

int part1(string inst) {
  color curr = start;
  int count = 0;
  for (char c : inst) {
    color tok = char_to_color(c);
    do {
      // cout << color_to_char(curr) << " ";
      curr = next_color(curr);
      count++;
    } while (curr != tok);
  }
  return count;
}

int main() {
  string eleven = "roygbv";
  string thirty = "vbgyor";
  string thirty_five = "vvvvvv";
  // count = part1(thirty_five);

  ifstream file{"input.txt"};
  if (!file.is_open()) {
    return 1;
  }

  string inst;
  if (!std::getline(file, inst)) {
    return 1;
  }

  cout << "part1: " << part1(inst) << endl;
  return 0;
}
