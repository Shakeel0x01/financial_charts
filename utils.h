#pragma once

#include <chrono>
#include <format>

namespace utils
{
    std::string formatTime(unsigned long long timestamp, const std::string& format);
    double roundToNDecimals(double value, int n);
    std::string getFormattedPrice(double price, int nPlaces);
    std::string getFormattedPrice(double price);
    std::string getFormattedPriceNDecimalPlaces(double price, int maxDecimalPlaces);
    int getDecimalPlaces(double price);

    template <typename T>
    T mFloor(T v, T m);

    template <typename T>
    T mCeil(T v, T m);

    bool isStartOfDay(time_t timestamp);
    bool isStartOfMonth(time_t timestamp);
    bool isStartOfYear(time_t timestamp);

    unsigned int getSystemTimezoneOffset();
}

template<typename T>
inline T utils::mFloor(T v, T m)
{
    T mod = std::fmod(v, m);
    return mod < 0 ? v - mod - m : v - mod;
}

template<typename T>
inline T utils::mCeil(T v, T m)
{
    T mod = std::fmod(v, m);
    return mod > 0 ? v - mod + m : v - mod;
}