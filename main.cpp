#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

enum class Type { INT, CHAR };

struct Value {
  Type type;
  union {
    int intVal;
    char charVal;
  };
};

std::unordered_map<std::string, Value> env;

void eval(const std::vector<std::string> expr) {
  if (expr.empty())
    return;
  const std::string &cmd = expr[0];

  if (cmd == "defint" && expr.size() == 3) {
    Value v;
    v.type = Type::INT;
    v.intVal = std::stoi(expr[2]);
    env[expr[1]] = v;
  } else if (cmd == "defchar" && expr.size() == 3) {
    Value v;
    v.type = Type::CHAR;
    v.charVal = expr[2][0];
    env[expr[1]] = v;
  } else if (cmd == "print" && expr.size() == 2) {
    Value v = env[expr[1]];
    if (v.type == Type::INT)
      std::cout << v.intVal << "\n";
    else if (v.type == Type::CHAR)
      std::cout << v.charVal << "\n";
  } else {
    std::cerr << "Unknown command or wrong args\n";
  }
}

std::vector<std::string> parse(const std::string &line) {
  std::vector<std::string> tokens;
  std::string token;
  for (char c : line) {
    if (c == '(' || c == ')')
      continue;
    else if (c == ' ') {
      if (!token.empty()) {
        tokens.push_back(token);
        token.clear();
      }
    } else
      token += c;
  }
  if (!token.empty())
    tokens.push_back(token);
  return tokens;
}

int main() {
  std::vector<std::string> program = {"(defint x 42)", "(defchar c A)",
                                      "(print x)", "(print c)"};

  for (auto &line : program) {
    std::vector<std::string> expr = parse(line);
    eval(expr);
  }
  return 0;
}
