#pragma once

struct Candle
{
    unsigned long long tm;
    double open, close, high, low;
};

struct Vertex
{
    float x, y;
};

struct CandleInstance {
    float xOffset;
    float openY;
    float closeY;
    float highY;
    float lowY;
    float candleWidth;
    float r, g, b;
};

struct State
{
    int startIdx, endIdx;
    float candleWidth, gap, totWidth;
    int nearestCandle;
};