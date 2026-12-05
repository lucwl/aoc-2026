#include "aoc.hpp"
#include "day_info.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <queue>

using std::to_string;

using namespace aoc;

enum class Operation { Append, Multiply, Divide, Replace, Oct, Bksp, Noop };

struct Button {
  Operation op;
  std::string arg1;
  std::string arg2;
};

std::vector<Button> parse_input(std::string_view s) {
  Button btn = {};
  std::string num;
  std::vector<Button> buttons;

  for (std::size_t i = 0; i < s.size(); ++i) {
    switch (s[i]) {
    case '*':
      btn.op = Operation::Multiply;
      break;
    case '/':
      btn.op = Operation::Divide;
      break;
    case '>':
      btn.op = Operation::Replace;
      break;
    case 'p':
      btn.op = Operation::Bksp;
      break;
    case 't':
      btn.op = Operation::Oct;
      break;
    default:
      if (isdigit(s[i])) {
        num += s[i];
        continue;
      }
    }
    if (!num.empty()) {
      if (btn.arg1.empty()) {
        btn.arg1 = num;
      } else {
        btn.arg2 = num;
      }
      num = "";
    }
    if (s[i] == ']') {
      buttons.push_back(btn);
      btn = {};
    }
  }

  buttons.push_back({.op = Operation::Noop, .arg1 = "", .arg2 = ""});

  return buttons;
}

std::string apply_button(Button btn, std::string val) {
  std::string old = val;

  switch (btn.op) {
  case Operation::Append:
    if (val == "0")
      val = "";
    val += btn.arg1;
    break;
  case Operation::Multiply:
    val = to_string(to_int(val) * to_int(btn.arg1));
    break;
  case Operation::Divide:
    val = to_string(to_int(val) / to_int(btn.arg1));
    break;
  case Operation::Replace:
    val = replace_all(val, btn.arg1, btn.arg2);
    break;
  case Operation::Oct: {
    std::stringstream ss;
    ss << std::oct << to_int(val);
    val = ss.str();
    break;
  }
  case Operation::Bksp:
    if (val.size() == 1)
      val = "0";
    else
      val.pop_back();
    break;
  case Operation::Noop:
    break;
  }

  val = std::to_string(to_int(val));
  return (val.size() > 4) ? old : val;
}

std::string part1(std::string_view input) {
  auto ls = lines(input);
  std::vector<Button> buttons = parse_input(input);

  std::unordered_set<i64> counted;

  i64 answer = 0;

  for (Button a : buttons) {
    for (Button b : buttons) {
      for (Button c : buttons) {
        i64 output =
            to_int(apply_button(c, apply_button(b, apply_button(a, "0"))));
        counted.insert(output);
      }
    }
  }

  for (i64 n : counted) {
    answer += n;
  }

  return std::to_string(answer);
}

std::string part2(std::string_view input) {
  std::vector<Button> buttons = parse_input(input);
  i64 answer = 0;

  std::unordered_set<std::string> visited;
  std::queue<std::string> q;

  q.push("0");
  visited.insert("0");

  while (!q.empty()) {
    std::string val = q.front();
    q.pop();

    for (Button btn : buttons) {
      std::string output = apply_button(btn, val);

      if (!visited.count(output)) {
        visited.insert(output);
        q.push(output);
      }
    }
  }

  for (std::string s : visited) {
    answer += to_int(s);
  }

  return std::to_string(answer);
}
