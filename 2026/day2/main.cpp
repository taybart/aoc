#include <fstream>
#include <iostream>
#include <string>

// using namespace std;

// old man way
// enum color {
//   start = -1,
//   red,
//   orange,
//   yellow,
//   green,
//   blue,
//   violet,
// };
//
// color next_color(color c) {
//   if (c == start) {
//     return orange;
//   }
//   // violet and invalid wrap to red
//   return (c >= red && c < violet) ? color(c + 1) : red;
// }
//
// constexpr std::string_view color_chars = "roygbv"; // index == enum value
// color char_to_color(char c) {
//   auto i = color_chars.find(c);
//   return i == std::string_view::npos ? red : color(i);
// }
//
// char color_to_char(color c) {
//   return (c >= red && c <= violet) ? color_chars[c] : 'r';
// }

// "smart enum"
// struct Color {
//   enum Value : unsigned char { red, orange, yellow, green, blue, violet,
//   count };
//
//   constexpr Color(Value v = red) : v_(v) {}
//   constexpr operator Value() const { return v_; }
//
//   constexpr Color next() const { return Value((v_ + 1) % count); }
//   constexpr char to_char() const { return "roygbv"[v_]; }
//
//   static constexpr Color from_char(char c) {
//     auto i = std::string_view("roygbv").find(c);
//     return i == std::string_view::npos ? red : Value(i);
//   }
//
// private:
//   Value v_;
// };

// "modern way"
enum class Color : unsigned char { red, orange, yellow, green, blue, violet };

inline constexpr std::string_view color_chars = "roygbv"; // index == enum value

constexpr Color next(Color c) {
  return static_cast<Color>((static_cast<unsigned>(c) + 1) %
                            color_chars.size());
}

constexpr char to_char(Color c) {
  auto i = static_cast<unsigned>(c);
  return i < color_chars.size() ? color_chars[i] : 'r';
}

constexpr Color from_char(char ch) {
  auto i = color_chars.find(ch);
  return i == std::string_view::npos ? Color::red : static_cast<Color>(i);
}

int travel_distance(const std::string &inst) {
  // color curr = red;
  Color curr = Color::red; // same as `start`
  int count = 0;
  for (char c : inst) {
    // color tok = char_to_color(c);
    Color tok = from_char(c);
    do {
      // cout << color_to_char(curr) << " ";
      // curr = next_color(curr);
      curr = next(curr);
      count++;
    } while (curr != tok);
  }
  return count;
}

int main() {
  std::string eleven = "roygbv";
  std::string thirty = "vbgyor";
  std::string thirty_five = "vvvvvv";

  std::ifstream file{"day2/input.txt"};
  if (!file.is_open()) {
    return 1;
  }

  std::string inst;
  if (!std::getline(file, inst)) {
    return 1;
  }

  std::cout << "part1: " << travel_distance(inst) << std::endl;

  // std::string part2_test = "rybryb";

  // backward sort key
  auto key = [](char ch) {
    return (color_chars.size() - static_cast<unsigned>(from_char(ch))) %
           color_chars.size();
  };

  // sort backwards
  std::string longest = inst;
  std::sort(longest.begin(), longest.end(),
            [&](char a, char b) { return key(a) < key(b); });
  std::cout << "part2: " << travel_distance(longest) << std::endl;
  return 0;
}
