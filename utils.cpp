#include "utils.h"

std::string utils::formatTime(unsigned long long timestamp, const std::string& format)
{
    // 1st convert timestamp to time_t
    auto timePoint = std::chrono::system_clock::time_point(std::chrono::seconds(timestamp));
    auto timeT = std::chrono::system_clock::to_time_t(timePoint);

    // 2nd convert it to tm struct
    std::tm tm;
    localtime_s(&tm, &timeT);

    // 3rd Format 
    std::ostringstream oss;
    oss << std::put_time(&tm, format.c_str());

    return oss.str();
}

double utils::roundToNDecimals(double value, int n) {
    double scale = std::pow(10, n);
    return std::round(value * scale) / scale;
}

std::string utils::getFormattedPrice(double price, int nZeros)
{
    // Max presision 10 decimal places
    std::string str = std::format("{:.10f}", price);
    size_t idx = str.find_last_not_of('0');
    if (str[idx] == '.') idx--;
    return str.substr(0, std::min(idx + 1 + nZeros, str.find('.') + 11));
}

std::string utils::getFormattedPrice(double price)
{
    // Max precision 10 decimal places
    // gives output with one zero after a decimal
    return getFormattedPrice(price, 1);
}

std::string utils::getFormattedPriceNDecimalPlaces(double price, int maxDecimalPlaces)
{
    int nDecimalPlaces = getDecimalPlaces(price);
    return getFormattedPrice(price, nDecimalPlaces == 0 ? maxDecimalPlaces - nDecimalPlaces + 1 : maxDecimalPlaces - nDecimalPlaces);
}

int utils::getDecimalPlaces(double price)
{
    // Max presision 10 decimal places
    std::string str = std::format("{:.10f}", price);
    size_t lastDecimalIdx = str.find_last_not_of('0');
    size_t dotIdx = str.find('.');
    return lastDecimalIdx - dotIdx;
}

bool utils::isStartOfDay(time_t timestamp) {
    std::tm tm;
    localtime_s(&tm, &timestamp);

    // Check if the time is 00:00:00
    return tm.tm_hour == 0 && tm.tm_min == 0 && tm.tm_sec == 0;
}

bool utils::isStartOfMonth(time_t timestamp) {
    std::tm tm;
    localtime_s(&tm, &timestamp);

    // Check if it's the 1st day of the month and time is 00:00:00
    return tm.tm_mday == 1 && isStartOfDay(timestamp);
}

bool utils::isStartOfYear(time_t timestamp) {
    std::tm tm;
    localtime_s(&tm, &timestamp);

    // Check if it's January 1st and time is 00:00:00
    return tm.tm_mon == 0 && tm.tm_mday == 1 && isStartOfDay(timestamp);
}

unsigned int utils::getSystemTimezoneOffset()
{
    return std::chrono::current_zone()->get_info(std::chrono::system_clock::now()).offset.count();
}
