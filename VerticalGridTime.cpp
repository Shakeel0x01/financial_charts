#include "VerticalGridTime.h"

GridIntervalGenerator::GridIntervalGenerator(int timeframe)
{
    this->timeframe = timeframe;
    SetCallback();
}

int GridIntervalGenerator::getInterval(double zoom)
{
    return intrCallback(zoom, timeframe);
}

std::string GridIntervalGenerator::getVerticalGridTimeStr(unsigned long long timestamp, int interval)
{
    return strCallback(timestamp, interval);
}

void GridIntervalGenerator::SetCallback() {
    switch (timeframe) {
    case 5:
        intrCallback = grd_intr_5s;
        strCallback = grd_intr_str_5s;
        break;
    case 10:
        intrCallback = grd_intr_10s;
        strCallback = grd_intr_str_10s;
        break;
    case 15:
        intrCallback = grd_intr_15s;
        strCallback = grd_intr_str_15s;
        break;
    case 30:
        intrCallback = grd_intr_30s;
        strCallback = grd_intr_str_30s;
        break;
    case 60:
        intrCallback = grd_intr_1m; 
        strCallback = grd_intr_str_1m;
        break;
    case 120:
        intrCallback = grd_intr_2m; 
        strCallback = grd_intr_str_2m;
        break;
    case 180:
        intrCallback = grd_intr_3m; 
        strCallback = grd_intr_str_3m;
        break;
    case 300:
        intrCallback = grd_intr_5m; 
        strCallback = grd_intr_str_5m;
        break;
    case 900:
        intrCallback = grd_intr_15m; 
        strCallback = grd_intr_str_15m;
        break;
    case 1800:
        intrCallback = grd_intr_30m;
        strCallback = grd_intr_str_30m;
        break;
    case 3600:
        intrCallback = grd_intr_1h;
        strCallback = grd_intr_str_1h;
        break;
    case 7200:
        intrCallback = grd_intr_2h; 
        strCallback = grd_intr_str_2h;
        break;
    case 10800:
        intrCallback = grd_intr_3h; 
        strCallback = grd_intr_str_3h;
        break;
    case 14400:
        intrCallback = grd_intr_4h; 
        strCallback = grd_intr_str_4h;
        break;
    default:
        throw std::invalid_argument("Unsupported timeframe");
    }
}

int GridIntervalGenerator::grd_intr_5s(double zoom, int timeframe) 
{
    if (zoom > 0.6) {
        return timeframe * 3;
    }
    else if (zoom > 0.3) {
        return timeframe * 6;
    }
    else if (zoom > 0.15) {
        return timeframe * 12;
    }
    else if (zoom > 0.075) {
        return timeframe * 24;
    }
    else if (zoom > 0.0375) {
        return timeframe * 60;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 120;
    }
}

int GridIntervalGenerator::grd_intr_10s(double zoom, int timeframe) 
{
    return grd_intr_5s(zoom, timeframe);
}

int GridIntervalGenerator::grd_intr_15s(double zoom, int timeframe) 
{
    if (zoom > 0.7) {
        return timeframe * 2;
    }
    else if (zoom > 0.35) {
        return timeframe * 4;
    }
    else if (zoom > 0.175) {
        return timeframe * 8;
    }
    else if (zoom > 0.075) {
        return timeframe * 20;
    }
    else if (zoom > 0.0375) {
        return timeframe * 60;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 120;
    }
}

int GridIntervalGenerator::grd_intr_30s(double zoom, int timeframe) 
{
    return grd_intr_15s(zoom, timeframe);
}

int GridIntervalGenerator::grd_intr_1m(double zoom, int timeframe) 
{
    if (zoom > 0.6 ) {
        return timeframe * 2;
    }
    else if (zoom > 0.3) {
        return timeframe * 5;
    }
    else if (zoom > 0.15) {
        return timeframe * 10;
    }
    else if (zoom > 0.075) {
        return timeframe * 15;
    }
    else if (zoom > 0.0375) {
        return timeframe * 30;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 60;
    }
    else {
        std::cout << "NAkku\n";
    }
}

int GridIntervalGenerator::grd_intr_2m(double zoom, int timeframe) 
{
    return grd_intr_1m(zoom, timeframe);
}

int GridIntervalGenerator::grd_intr_3m(double zoom, int timeframe) 
{
    return grd_intr_1m(zoom, timeframe);
}

int GridIntervalGenerator::grd_intr_5m(double zoom, int timeframe) 
{
    if (zoom > 0.6) {
        return timeframe * 2;
    }
    else if (zoom > 0.3) {
        return timeframe * 6;
    }
    else if (zoom > 0.15) {
        return timeframe * 12;
    }
    else if (zoom > 0.075) {
        return timeframe * 24;
    }
    else if (zoom > 0.0375) {
        return timeframe * 36;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 72;
    }
}

int GridIntervalGenerator::grd_intr_15m(double zoom, int timeframe) 
{
    if (zoom > 0.6) {
        return timeframe * 2;
    }
    else if (zoom > 0.3) {
        return timeframe * 6;
    }
    else if (zoom > 0.15) {
        return timeframe * 12;
    }
    else if (zoom > 0.075) {
        return timeframe * 24;
    }
    else if (zoom > 0.0375) {
        return timeframe * 48;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 96;
    }
}

int GridIntervalGenerator::grd_intr_30m(double zoom, int timeframe) 
{
    return grd_intr_15m(zoom, timeframe);
}

int GridIntervalGenerator::grd_intr_1h(double zoom, int timeframe) 
{
    if (zoom > 0.6) {
        return timeframe * 2;
    }
    else if (zoom > 0.3) {
        return timeframe * 4;
    }
    else if (zoom > 0.15) {
        return timeframe * 12;
    }
    else if (zoom > 0.1) {
        return timeframe * 24;
    }
    else if (zoom > 0.045) {
        return timeframe * 48;
    }
    else if (zoom > 0.0225) {
        return timeframe * 72;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 96;
    }
}

int GridIntervalGenerator::grd_intr_2h(double zoom, int timeframe) 
{
    return 0;
}

int GridIntervalGenerator::grd_intr_3h(double zoom, int timeframe) 
{
    return 0;
}

int GridIntervalGenerator::grd_intr_4h(double zoom, int timeframe) 
{
    if (zoom > 0.6) {
        return timeframe * 2;
    }
    else if (zoom > 0.35) {
        return timeframe * 3;
    }
    else if (zoom > 0.17) {
        return timeframe * 6;
    }
    else if (zoom > 0.1) {
        return timeframe * 12;
    }
    else if (zoom > 0.045) {
        return timeframe * 36;
    }
    else if (zoom > 0.0225) {
        return timeframe * 72;
    }
    else if (zoom >= 0.02 - std::numeric_limits<float>::epsilon()) {
        return timeframe * 96;
    }
}

std::string GridIntervalGenerator::grd_intr_str_5s(unsigned long long timestamp, int interval)
{
    if (utils::isStartOfYear(timestamp))
        return utils::formatTime(timestamp, "%Y");

    if (utils::isStartOfMonth(timestamp))
        return utils::formatTime(timestamp, "%b");

    if (utils::isStartOfDay(timestamp))
        return utils::formatTime(timestamp, "%a %d");

    return utils::formatTime(timestamp, "%H:%M:%S");
}

std::string GridIntervalGenerator::grd_intr_str_10s(unsigned long long timestamp, int interval)
{
    return grd_intr_str_5s(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_15s(unsigned long long timestamp, int interval)
{
    return grd_intr_str_5s(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_30s(unsigned long long timestamp, int interval)
{
    return grd_intr_str_5s(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_1m(unsigned long long timestamp, int interval)
{
    if (utils::isStartOfYear(timestamp))
        return utils::formatTime(timestamp, "%Y");

    if (utils::isStartOfMonth(timestamp))
        return utils::formatTime(timestamp, "%b");

    if (utils::isStartOfDay(timestamp))
        return utils::formatTime(timestamp, "%a %d");

    return utils::formatTime(timestamp, "%H:%M");
}

std::string GridIntervalGenerator::grd_intr_str_2m(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_3m(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_5m(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_15m(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_30m(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_1h(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_2h(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_3h(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

std::string GridIntervalGenerator::grd_intr_str_4h(unsigned long long timestamp, int interval)
{
    return grd_intr_str_1m(timestamp, interval);
}

