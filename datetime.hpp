#pragma once
#include <stdexcept>
#include <string>

namespace DateTime {

    // Тип данных (enum)
    enum class weekday { sunday = 0, monday, tuesday, wednesday, thursday, friday, saturday };

    class timediff {
    public:
        long long _ts;
        timediff(int d, int h, int m, int s);
        explicit timediff(long long s) : _ts(s) {}

        int days() const;
        int hours() const;
        int minutes() const;
        int seconds() const;
        int total_hours() const;
        int total_minutes() const;
        long long total_seconds() const;

        bool operator==(const timediff& o) const { return _ts == o._ts; }
        bool operator!=(const timediff& o) const { return _ts != o._ts; }
        bool operator<(const timediff& o) const { return _ts < o._ts; }
        bool operator<=(const timediff& o) const { return _ts <= o._ts; }
        bool operator>(const timediff& o) const { return _ts > o._ts; }
        bool operator>=(const timediff& o) const { return _ts >= o._ts; }
        timediff operator+(const timediff& o) const { return timediff(_ts + o._ts); }
        timediff operator-(const timediff& o) const { return timediff(_ts - o._ts); }
    };

    class time {
    public:
        int _h, _m, _s;
        time(int h, int m, int s);
        int hour() const { return _h; }
        int minute() const { return _m; }
        int second() const { return _s; }
        void add_hours(int h);
        void add_minutes(int m);
        void add_seconds(int s);
        bool operator==(const time& o) const;
        bool operator<(const time& o) const;
        bool operator!=(const time& o) const { return !(*this == o); }
        bool operator>(const time& o) const { return o < *this; }
        bool operator<=(const time& o) const { return !(*this > o); }
        bool operator>=(const time& o) const { return !(*this < o); }
        timediff operator-(const time& o) const;
    };

    class date {
    public:
        int _y, _m, _d;
        date(int y, int m, int d);
        int year() const { return _y; }
        int month() const { return _m; }
        int day() const { return _d; }
        
        // Просто weekday, без префиксов
        DateTime::weekday weekday() const;

        bool is_leapyear() const;
        static bool is_leapyear(int y);
        void add_days(int n);
        date next() const;
        date prev() const;
        bool operator==(const date& o) const;
        bool operator<(const date& o) const;
        bool operator!=(const date& o) const { return !(*this == o); }
        bool operator>(const date& o) const { return o < *this; }
        bool operator<=(const date& o) const { return !(*this > o); }
        bool operator>=(const date& o) const { return !(*this < o); }
        timediff operator-(const date& o) const;
        date& operator++();
        date operator++(int);
        date& operator--();
        date operator--(int);
        static int days_in_month(int m, int y);
        long long to_abs_days() const;
        static date from_abs_days(long long n);
    };

    class datetime {
    public:
        date _date;
        time _time;
        datetime(int y, int m, int d, int h = 0, int mi = 0, int s = 0);
        datetime(const date& dt, const time& tm);
        int year() const { return _date.year(); }
        int month() const { return _date.month(); }
        int day() const { return _date.day(); }
        int hour() const { return _time.hour(); }
        int minute() const { return _time.minute(); }
        int second() const { return _time.second(); }

        DateTime::weekday weekday() const;

        bool is_leapyear() const { return _date.is_leapyear(); }
        void add_days(int n) { _date.add_days(n); }
        void add_hours(int n);
        void add_minutes(int n);
        void add_seconds(int n);
        bool operator==(const datetime& o) const;
        bool operator<(const datetime& o) const;
        bool operator!=(const datetime& o) const { return !(*this == o); }
        bool operator>(const datetime& o) const { return o < *this; }
        bool operator<=(const datetime& o) const { return !(*this > o); }
        bool operator>=(const datetime& o) const { return !(*this < o); }
        timediff operator-(const datetime& o) const;
        datetime operator+(const timediff& ts) const;
        datetime operator-(const timediff& ts) const;
    };

    std::string to_string(const time& t);
    std::string to_string(const date& d);
    std::string to_string(const datetime& dt, const char* format = "%Y.%m.%d %H:%M:%S");
}