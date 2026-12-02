#ifndef LAB4_TASKS_CLASSES_H_
#define LAB4_TASKS_CLASSES_H_

#include <iostream>

class Time {
    public:
        void ValidateTime();
        Time();
        Time(unsigned int minutes);
        Time(const Time& other);

        unsigned int GetMinutes() const;
        unsigned int GetHours() const;

        Time AddMinutes(unsigned int minutes);
        void Print() const;

        Time operator++(int);
        Time& operator++();
        Time operator--(int);
        Time& operator--();

        explicit operator short int() const;
        operator bool() const;

        Time operator+(unsigned int minutes);
        Time operator-(unsigned int minutes);

        friend std::ostream& operator<<(std::ostream& out, const Time& time);

    private:
        unsigned int hours_;
        unsigned int minutes_;
};

void Task();

#endif  // LAB4_TASKS_CLASSES_H_
