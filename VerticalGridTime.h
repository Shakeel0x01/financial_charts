#pragma once

#include <functional>
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <vector>
#include <array>

#include "utils.h"


class GridIntervalGenerator 
{
public:
    GridIntervalGenerator(int timeframe);
    int getInterval(double zoom);
    std::string getVerticalGridTimeStr(unsigned long long timestamp, int interval);

private:
    int timeframe;
    std::function<int(double, int)> intrCallback;
    std::function<std::string(unsigned long long, int)> strCallback;

    void SetCallback();

    static int grd_intr_5s(double zoom, int timeframe);
    static int grd_intr_10s(double zoom, int timeframe);
    static int grd_intr_15s(double zoom, int timeframe);
    static int grd_intr_30s(double zoom, int timeframe);
    static int grd_intr_1m(double zoom, int timeframe);
    static int grd_intr_2m(double zoom, int timeframe);
    static int grd_intr_3m(double zoom, int timeframe);
    static int grd_intr_5m(double zoom, int timeframe);
    static int grd_intr_15m(double zoom, int timeframe);
    static int grd_intr_30m(double zoom, int timeframe);
    static int grd_intr_1h(double zoom, int timeframe);
    static int grd_intr_2h(double zoom, int timeframe);
    static int grd_intr_3h(double zoom, int timeframe);
    static int grd_intr_4h(double zoom, int timeframe);

    static std::string grd_intr_str_5s(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_10s(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_15s(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_30s(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_1m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_2m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_3m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_5m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_15m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_30m(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_1h(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_2h(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_3h(unsigned long long timestamp, int timeframe);
    static std::string grd_intr_str_4h(unsigned long long timestamp, int timeframe);
};
