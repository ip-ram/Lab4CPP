#include "classes.hpp"

#include "../ilib/mod.hpp"

#include <iostream>
#include <vector>

unsigned int Time::GetHours() const {
    return hours_;
}

unsigned int Time::GetMinutes() const {
    return minutes_;
}

Time::Time()
    : hours_(0),
      minutes_(0) {}

Time::Time(unsigned int minutes) {
  hours_ = minutes / 60;
  minutes_ = minutes % 60;
}

Time::Time(const Time& other)
    : hours_(other.hours_),
      minutes_(other.minutes_) {}

Time Time::AddMinutes(unsigned int minutes) {
  hours_ += (minutes_ + minutes) / 60;
  minutes_ = (minutes_ + minutes) % 60;

  return *this;
}

Time& Time::operator++() {
  *this = *this + 1u;
  return *this;
}

Time Time::operator++(int) {
  Time old_time(*this);
  ++(*this);
  return old_time;
}

Time& Time::operator--() {
  *this = *this - 1u;
  return *this;
}

Time Time::operator--(int) {
  Time old_time(*this);
  --(*this);
  return old_time;
}

Time::operator short int() const {
  return hours_;
}

Time::operator bool() const {
  return hours_ != 0 || minutes_ != 0;
}

void Time::Print() const {
  std::cout << (hours_ < 10 ? "0" : "") << hours_ << ":"
            << (minutes_ < 10 ? "0" : "") << minutes_ << '\n';
}

Time Time::operator+(unsigned int minutes) {
  Time result(*this);

  result.hours_ += (result.minutes_ + minutes) / 60;
  result.minutes_ = (result.minutes_ + minutes) % 60;

  return result;
}

Time Time::operator-(unsigned int minutes) {
  Time result(*this);

  unsigned int total_minutes = result.hours_ * 60 + result.minutes_;
  if (total_minutes < minutes) {
      total_minutes = 0;
  } else {
    total_minutes = (total_minutes + 1440 - minutes % 1440) % 1440;
  }

  result.hours_ = total_minutes / 60;
  result.minutes_ = total_minutes % 60;

  return result;
}

std::ostream& operator<<(std::ostream& out, const Time& time) {
    out << time.hours_ << ":" << time.minutes_;
    return out;
}

void Task() {
  Time time1;
  std::cout << "Default constructor" << std::endl;
  std::cout << time1 << std::endl;

  std::cout << "Input constructor with minutes: ";
  auto vec = GetVectorOfLine<int>(1);
  std::cout << std::endl;
  Time time2(vec[0]);
  std::cout << time2 << std::endl;

  std::cout << "Copy constructor (from the last user input)" << std::endl;
  Time time3(time2);
  std::cout << time3 << std::endl;

  std::cout << "Add minutes in time (now is: "
      << time2.GetMinutes() << " minutes and "
      << time2.GetHours() << " hours): ";
  vec = GetVectorOfLine<int>(1);
  time2.AddMinutes(vec[0]);
  std::cout << "After adding 35 minutes: ";
  std::cout << time2 << std::endl;

  std::cout << "Prefix increment: ";
  std::cout << time2 << std::endl;

  std::cout << time2++ << std::endl;
  std::cout << "Postfix increment: ";
  std::cout << time2 << std::endl;

  --time2;
  std::cout << "Prefix decrement: ";
  std::cout << time2 << std::endl;

  time2--;
  std::cout << "Postfix decrement: ";
  std::cout << time2 << std::endl;

  short int hours = static_cast<short int>(time2);
  std::cout << "Converted to short int: " << hours << '\n';

  if (time2) {
    std::cout << "Boolean conversion: Time is not zero.\n";
  } else {
    std::cout << "Boolean conversion: Time is zero.\n";
  }

  std::vector vec2 = GetVectorOfLine<unsigned int>(1);

  Time time4 = time2 + vec2[0];
  std::cout << "After adding " << vec[0] <<" minutes: ";
  std::cout << time4 << std::endl;

  Time time5 = time2 - vec2[0];
  std::cout << "After subtracting " << vec[0] << " minutes: ";
  std::cout << time5 << std::endl;
}
