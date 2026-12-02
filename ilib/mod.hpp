#ifndef LAB4_ILIB_MOD_H_
#define LAB4_ILIB_MOD_H_

#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <typename OK, typename ERROR>
class Result {
 public:
  Result() = default;
  Result(OK ok) : ok_(std::move(ok)) {}
  Result(ERROR err) : error_(std::move(err)) {}

  OK Unwrap() {
    if (error_.has_value()) {
      std::cerr << "RUNTIME ERROR: " << error_.value() << "\n";
    }
    return ok_.value();
  }

  bool IsErr() const { return error_.has_value(); }
  bool IsOk() const { return ok_.has_value(); }
  ERROR GetError() const { return error_.value(); }

 private:
  std::optional<OK> ok_;
  std::optional<ERROR> error_;
};

template <typename T>
Result<std::vector<T>, std::string> SplitToWhitespace(std::string string) {
  T element;
  std::vector<T> elements;
  std::stringstream ss(string);

  while (ss >> element) {
    elements.push_back(element);
  }

  if (!ss.eof()) {
    return Result<std::vector<T>, std::string>("can`t create vector");
  }

  return Result<std::vector<T>, std::string>(elements);
}

template <typename T>
Result<std::vector<T>, std::string> SplitToWhitespace(std::string string,
                                                        int count) {
  T element;
  std::vector<T> elements;
  std::stringstream ss(string);

  while (count > 0 && ss >> element) {
    elements.push_back(element);
    count--;
  }

  if (!ss.eof() && ss.fail()) {
    return Result<std::vector<T>, std::string>("can`t create vector");
  }

  return Result<std::vector<T>, std::string>(elements);
}

template <typename T>
std::vector<T> GetVectorOfLine() {
  std::string s;
  while (true) {
    s.clear();
    std::getline(std::cin, s);
    Result<std::vector<T>, std::string> result = SplitToWhitespace<T>(s);
    if (result.IsOk()) {
      return result.Unwrap();
    }
    std::cout << result.GetError();
  }
}

template <typename T>
std::vector<T> GetVectorOfLine(int count) {
  std::string s;
  while (true) {
    s.clear();
    std::getline(std::cin, s);
    Result<std::vector<T>, std::string> result = SplitToWhitespace<T>(s, count);
    if (result.IsOk()) {
      return result.Unwrap();
    }
    std::cout << result.GetError() << "Try again: ";
  }
}

#endif  // LAB4_ILIB_MOD_H_
