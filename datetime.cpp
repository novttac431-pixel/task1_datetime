#define _CRT_SECURE_NO_WARNINGS
#include "datetime.hpp"
#include <cstdio>
#include <cmath>

namespace DateTime {
    static const char* M_FULL[] = {"January","February","March","April","May","June","July","August","September","October","November","December"};
    static const char* M_SHORT[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun","Jul", "Aug", "Sep","Oct","Nov","Dec"};
    static const char* WD_FULL[] = {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
    static const char* WD_SHORT[] = {"Sun", "Mon","Tue","Wed","Thu","Fri","Sat"};

    // --- TIMEDIFF ---
    timediff::timediff(int d, int h, int m, int s) {
        if (h < -23 || h > 23 || m < -59 || m > 59 || s < -59 || s > 59) throw std::invalid_argument("invalid values");
        bool has_pos = (d > 0 || h > 0 || m > 0 || s > 0), has_neg = (d < 0 || h < 0 || m < 0 || s < 0);
        if (has_pos && has_neg) throw std::invalid_argument("mixed signs");
        _ts = d * 86400LL + h * 3600LL + m * 60LL + s;
    }
    int timediff::days() const { return (int)(_ts / 86400); }
    int timediff::hours() const { return (int)((_ts % 86400) / 3600); }
    int timediff::minutes() const { return (int)((_ts % 3600) / 60); }
    int timediff::seconds() const { return (int)(_ts % 60); }
    long long timediff::total_seconds() const { return _ts; }
    int timediff::total_hours() const { return (int)(_ts / 3600); }
    int timediff::total_minutes() const { return (int)(_ts / 60); }

    // --- TIME ---
    time::time(int h, int m, int s) : _h(h), _m(m), _s(s) {
        if (h < 0 || h > 23 || m < 0 || m > 59 || s < 0 || s > 59) throw std::invalid_argument("invalid time");
    }
    void time::add_seconds(int s) {
        long long t = _h * 3600LL + _m * 60LL + _s + s;
        _h = ((t / 3600) % 24 + 24) % 24; _m = ((t / 60) % 60 + 60) % 60; _s = (t % 60 + 60) % 60;
    }
    void time::add_minutes(int m) { add_seconds(m * 60); }
    void time::add_hours(int h) { add_seconds(h * 3600); }
    bool time::operator==(const time& o) const { return _h == o._h && _m == o._m && _s == o._s; }
    bool time::operator<(const time& o) const { return _h != o._h ? _h < o._h : (_m != o._m ? _m < o._m : _s < o._s); }
    timediff time::operator-(const time& o) const { return timediff((_h * 3600LL + _m * 60 + _s) - (o._h * 3600LL + o._m * 60 + o._s)); }

    // --- DATE ---
    bool date::is_leapyear(int y) { return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0); }
    bool date::is_leapyear() const { return is_leapyear(_y); }
    int date::days_in_month(int m, int y) {
        static int ds[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (m == 2 && is_leapyear(y)) ? 29 : ds[m];
    }
    date::date(int y, int m, int d) : _y(y), _m(m), _d(d) {
        if (m < 1 || m > 12 || d < 1 || d > days_in_month(m, y)) throw std::invalid_argument("invalid date");
    }
    long long date::to_abs_days() const {
        int y = _y, m = _m; if (m <= 2) { y--; m += 12; }
        return 365LL * y + y / 4 - y / 100 + y / 400 + (153 * m + 8) / 5 + _d;
    }
    date date::from_abs_days(long long n) {
        long long y = (400 * n + 591) / 146097, d = n - (365 * y + y / 4 - y / 100 + y / 400);
        if (d < 0) { y--; d = n - (365 * y + y / 4 - y / 100 + y / 400); }
        long long m = (5 * d + 2) / 153;
        int rd = (int)(d - (153 * m + 2) / 5 + 1), rm = (int)(m + 3), ry = (int)y;
        if (rm > 12) { rm -= 12; ry++; }
        return date(ry, rm, rd);
    }

    // “”“ »—œ–¿¬À≈ÕŒ (Û·‡ÎË DateTime::)
    weekday date::weekday() const { 
        return static_cast<DateTime::weekday>((to_abs_days() + 6) % 7); 
    }

    void date::add_days(int n) { *this = from_abs_days(to_abs_days() + n); }
    date date::next() const { date r = *this; r.add_days(1); return r; }
    date date::prev() const { date r = *this; r.add_days(-1); return r; }
    bool date::operator==(const date& o) const { return _y == o._y && _m == o._m && _d == o._d; }
    bool date::operator<(const date& o) const { return to_abs_days() < o.to_abs_days(); }
    timediff date::operator-(const date& o) const { return timediff((int)(to_abs_days() - o.to_abs_days()), 0, 0, 0); }
    date& date::operator++() { add_days(1); return *this; }
    date date::operator++(int) { date t = *this; add_days(1); return t; }
    date& date::operator--() { add_days(-1); return *this; }
    date date::operator--(int) { date t = *this; add_days(-1); return t; }

    // --- DATETIME ---
    datetime::datetime(int y, int m, int d, int h, int mi, int s) : _date(y, m, d), _time(h, mi, s) {}
    datetime::datetime(const date& dt, const time& tm) : _date(dt), _time(tm) {}
    
    // “”“ “Œ∆≈ »—œ–¿¬À≈ÕŒ
    weekday datetime::weekday() const { 
        return _date.weekday(); 
    }

    void datetime::add_seconds(int s) {
        long long cur = _time.hour() * 3600LL + _time.minute() * 60 + _time.second() + s;
        int d_delta = (int)std::floor(cur / 86400.0); _date.add_days(d_delta);
        long long rem = cur % 86400; if (rem < 0) rem += 86400;
        _time = time(0, 0, 0); _time.add_seconds((int)rem);
    }
    void datetime::add_minutes(int n) { add_seconds(n * 60); }
    void datetime::add_hours(int n) { add_seconds(n * 3600); }
    bool datetime::operator==(const datetime& o) const { return _date == o._date && _time == o._time; }
    bool datetime::operator<(const datetime& o) const { return _date < o._date || (_date == o._date && _time < o._time); }
    timediff datetime::operator-(const datetime& o) const {
        return timediff((_date.to_abs_days() * 86400LL + _time.hour() * 3600LL + _time.minute() * 60 + _time.second()) -
                        (o._date.to_abs_days() * 86400LL + o._time.hour() * 3600LL + o._time.minute() * 60 + o._time.second()));
    }
    datetime datetime::operator+(const timediff& ts) const { datetime r = *this; r.add_seconds((int)ts.total_seconds()); return r; }
    datetime datetime::operator-(const timediff& ts) const { datetime r = *this; r.add_seconds((int)-ts.total_seconds()); return r; }

    std::string to_string(const time& t) { char b[16]; sprintf(b, "%02d:%02d:%02d", t.hour(), t.minute(), t.second()); return b; }
    std::string to_string(const date& d) { char b[16]; sprintf(b, "%04d.%02d.%02d", d.year(), d.month(), d.day()); return b; }
    std::string to_string(const datetime& dt, const char* fmt) {
        std::string r;
        for (int i = 0; fmt[i]; ++i) {
            if (fmt[i] == '%' && fmt[i + 1]) {
                char b[64]; i++;
                switch (fmt[i]) {
                    case 'Y': sprintf(b, "%04d", dt.year()); r += b; break;
                    case 'y': sprintf(b, "%02d", dt.year() % 100); r += b; break;
                    case 'm': sprintf(b, "%02d", dt.month()); r += b; break;
                    case 'd': sprintf(b, "%02d", dt.day()); r += b; break;
                    case 'H': sprintf(b, "%02d", dt.hour()); r += b; break;
                    case 'M': sprintf(b, "%02d", dt.minute()); r += b; break;
                    case 'S': sprintf(b, "%02d", dt.second()); r += b; break;
                    case 'B': r += M_FULL[dt.month() - 1]; break;
                    case 'b': r += M_SHORT[dt.month() - 1]; break;
                    case 'A': r += WD_FULL[(int)dt.weekday()]; break;
                    case 'a': r += WD_SHORT[(int)dt.weekday()]; break;
                    default: r += '%'; r += fmt[i];
                }
            } else r += fmt[i];
        }
        return r;
    }
}