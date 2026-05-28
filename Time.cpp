#include "Time.h"
#include <iostream>
#include <ctime>
#include <iomanip>
#include <string>
using namespace std;

Time_::Time_()
{
    time_t now = time(0);
    tm local;
    localtime_s(&local, &now);

    hour = local.tm_hour;
    minutes = local.tm_min;
    seconds = local.tm_sec;
    format = true;
}

Time_::Time_(int hour, int minutes, int seconds, bool format)
{
    this->hour = hour;
    this->minutes = minutes;
    this->seconds = seconds;
    this->format = format;
}

void Time_::setHour(int hour)
{
    if (hour >= 0 && hour < 24)
        this->hour = hour;
}

int Time_::getHour() const
{
    return hour;
}

void Time_::setMinutes(int minutes)
{
    if (minutes >= 0 && minutes < 60)
        this->minutes = minutes;
}

int Time_::getMinutes() const
{
    return minutes;
}

void Time_::setSeconds(int seconds)
{
    if (seconds >= 0 && seconds < 60)
        this->seconds = seconds;
}

int Time_::getSeconds() const
{
    return seconds;
}

void Time_::setFormat(bool format)
{
    this->format = format;
}

bool Time_::getFormat() const
{
    return format;
}

bool Time_::valid() const
{
    return (hour >= 0 && hour < 24 &&
        minutes >= 0 && minutes < 60 &&
        seconds >= 0 && seconds < 60);
}

void Time_::tickTime()
{
    seconds++;
    if (seconds >= 60) {
        seconds = 0;
        minutes++;
    }
    if (minutes >= 60) {
        minutes = 0;
        hour++;
    }
    if (hour >= 24) hour = 0;
}

void Time_::untickTime()
{
    seconds--;
    if (seconds < 0) {
        seconds = 59;
        minutes--;
    }
    if (minutes < 0) {
        minutes = 59;
        hour--;
    }
    if (hour < 0) hour = 23;
}

void Time_::showTime() const
{
    cout << toString() << endl;
}


int toSeconds(const Time_& t)
{
    return t.getHour() * 3600 + t.getMinutes() * 60 + t.getSeconds();
}


bool Time_::operator==(const Time_& obj) const&
{
    return toSeconds(*this) == toSeconds(obj);
}

bool Time_::operator!=(const Time_& obj) const&
{
    return !(*this == obj);
}

bool Time_::operator>(const Time_& obj) const&
{
    return toSeconds(*this) > toSeconds(obj);
}

bool Time_::operator<(const Time_& obj) const&
{
    return toSeconds(*this) < toSeconds(obj);
}

bool Time_::operator>=(const Time_& obj) const&
{
    return !(*this < obj);
}

bool Time_::operator<=(const Time_& obj) const&
{
    return !(*this > obj);
}

Time_& Time_::operator+=(float s)
{
    int sec = (int)s;
    while (sec--) tickTime();
    return *this;
}

Time_& Time_::operator-=(float s)
{
    int sec = (int)s;
    while (sec--) untickTime();
    return *this;
}

Time_& Time_::operator+=(int m)
{
    *this += (float)(m * 60);
    return *this;
}

Time_& Time_::operator-=(int m)
{
    *this -= (float)(m * 60);
    return *this;
}

Time_& Time_::operator+=(long h)
{
    *this += (float)(h * 3600);
    return *this;

}

Time_& Time_::operator-=(long h)
{
    *this -= (float)(h * 3600);
    return *this;
}

Time_ Time_::operator+(float s) const&
{
    Time_ tmp = *this;
    tmp += s;
    return tmp;
}

Time_ Time_::operator-(float s) const&
{
    Time_ tmp = *this;
    tmp -= s;
    return tmp;
}

Time_ Time_::operator+(int m) const&
{
    Time_ tmp = *this;
    tmp += m;
    return tmp;
}

Time_ Time_::operator-(int m) const&
{
    Time_ tmp = *this;
    tmp -= m;
    return tmp;
}

Time_ Time_::operator+(long h) const&
{
    Time_ tmp = *this;
    tmp += h;
    return tmp;
}

Time_ Time_::operator-(long h) const&
{
    Time_ tmp = *this;
    tmp -= h;
    return tmp;
}

string Time_::toString() const
{
    string result;

    int h = hour;
    string suffix = "";

    if (!format)
    {
        suffix = (hour >= 12) ? " PM" : " AM";
        h = hour % 12;
        if (h == 0) h = 12;
    }

    // години
    if (h < 10) result += "0";
    result += to_string(h);
    result += ":";

    // хвилини
    if (minutes < 10) result += "0";
    result += to_string(minutes);
    result += ":";

    // секунди
    if (seconds < 10) result += "0";
    result += to_string(seconds);

    result += suffix;

    return result;
}

Time_& Time_::operator--()
{
    untickTime();
    return *this;
}

Time_ Time_::operator--(int)
{
    Time_ temp = *this;
    untickTime();
    return temp;
}

Time_& Time_::operator++()
{
    tickTime();
    return *this;
}

Time_ Time_::operator++(int)
{
    Time_ temp = *this;
    tickTime();
    return temp;
}

Time_ operator+(int seconds, const Time_& a)
{
    return a + (float)seconds;
}

Time_ operator-(int seconds, const Time_& a)
{
    return a - (float)seconds;
}

Time_ operator+(float minutes, const Time_& a)
{
    return a + (int)minutes;
}

Time_ operator-(float minutes, const Time_& a)
{
    return a - (int)minutes;
}

Time_ operator+(long hours, const Time_& a)
{
    return a + hours;
}

Time_ operator-(long hours, const Time_& a)
{
    return a - hours;
}

ostream& operator<<(ostream& os, const Time_& t)
{
    os << t.toString();
    return os;
}

istream& operator>>(istream& is, Time_& t)
{
    int h, m, s;
    cout << "Enter time (hh mm ss): ";
    is >> h >> m >> s;

    t.setHour(h);
    t.setMinutes(m);
    t.setSeconds(s);

    return is;
}
