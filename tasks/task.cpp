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

void Time::ValidateTime() {
    hours_ += minutes_ / 60;
    minutes_ %= 60;
    hours_ %= 24;
}

Time::Time()
    : hours_(0),
      minutes_(0) {}

Time::Time(unsigned int minutes) {
    hours_ = minutes / 60;
    minutes_ = minutes % 60;
    ValidateTime();
}

Time::Time(const Time& other)
    : hours_(other.hours_),
      minutes_(other.minutes_) {}

Time Time::AddMinutes(unsigned int minutes) {
    minutes_ += minutes;
    ValidateTime();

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

    result.minutes_ += minutes;
    result.ValidateTime();

    return result;
}

Time Time::operator-(unsigned int minutes) {
    Time result(*this);

    unsigned int total_minutes = result.hours_ * 60 + result.minutes_;

    if (total_minutes < minutes) {
        total_minutes = 0;
    } else {
        total_minutes -= minutes;
    }

    result.hours_ = total_minutes / 60;
    result.minutes_ = total_minutes % 60;
    result.ValidateTime();

    return result;
}

std::ostream& operator<<(std::ostream& out, const Time& time) {
    out << (time.hours_ < 10 ? "0" : "") << time.hours_ << ":"
        << (time.minutes_ < 10 ? "0" : "") << time.minutes_;
    return out;
}


void Task() {
    std::cout << "[1] Default constructor\n";
    Time time1;
    std::cout << "Created time: " << time1 << "\n\n";


    std::cout << "[2] Constructor with minutes\n";
    std::cout << "Enter minutes: ";
    auto vec = GetVectorOfLine<int>(1);

    Time time2(vec[0]);
    std::cout << "Created time: " << time2 << "\n\n";


    std::cout << "[3] Copy constructor\n";
    Time time3(time2);
    std::cout << "Original time: " << time2 << "\n";
    std::cout << "Copied time:   " << time3 << "\n\n";


    std::cout << "[4] AddMinutes()\n";
    std::cout << "Current time: " << time2 << "\n";
    std::cout << "Enter minutes to add: ";

    vec = GetVectorOfLine<int>(1);
    time2.AddMinutes(vec[0]);

    std::cout << "Result: " << time2 << "\n\n";


    std::cout << "[5] Prefix increment (++time)\n";
    std::cout << "Before: " << time2 << "\n";
    std::cout << "Result: " << ++time2 << "\n";
    std::cout << "After:  " << time2 << "\n\n";


    std::cout << "[6] Postfix increment (time++)\n";
    std::cout << "Before: " << time2 << "\n";
    std::cout << "Returned value: " << time2++ << "\n";
    std::cout << "After:          " << time2 << "\n\n";


    std::cout << "[7] Prefix decrement (--time)\n";
    std::cout << "Before: " << time2 << "\n";
    std::cout << "Result: " << --time2 << "\n";
    std::cout << "After:  " << time2 << "\n\n";


    std::cout << "[8] Postfix decrement (time--)\n";
    std::cout << "Before: " << time2 << "\n";
    std::cout << "Returned value: " << time2-- << "\n";
    std::cout << "After:          " << time2 << "\n\n";


    std::cout << "[9] Conversion to short int\n";
    short int hours = static_cast<short int>(time2);
    std::cout << "Time: " << time2 << "\n";
    std::cout << "Converted value: " << hours << "\n\n";


    std::cout << "[10] Boolean conversion\n";
    std::cout << "Time: " << time2 << "\n";

    if (time2) {
        std::cout << "Result: true (time is not zero)\n\n";
    }
    else {
        std::cout << "Result: false (time is zero)\n\n";
    }


    std::cout << "[11] Addition operator (+)\n";
    std::cout << "Current time: " << time2 << "\n";
    std::cout << "Enter minutes to add: ";

    auto vec2 = GetVectorOfLine<unsigned int>(1);

    Time time4 = time2 + vec2[0];

    std::cout << "Expression: time + " << vec2[0] << "\n";
    std::cout << "Result: " << time4 << "\n\n";


    std::cout << "[12] Subtraction operator (-)\n";
    std::cout << "Current time: " << time2 << "\n";
    std::cout << "Enter minutes to subtract: ";

    vec2 = GetVectorOfLine<unsigned int>(1);

    Time time5 = time2 - vec2[0];

    std::cout << "Expression: time - " << vec2[0] << "\n";
    std::cout << "Result: " << time5 << "\n\n";


}
