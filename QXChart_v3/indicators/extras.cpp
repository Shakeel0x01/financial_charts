#include "extras.h"

#include <iostream>

int extras::ti_smma_start(const double* options) 
{
    return static_cast<int>(options[0]) - 1;
}

int extras::ti_smma(int size, TI_REAL const* const* inputs, TI_REAL const* options, TI_REAL* const* outputs)
{
    const double* prices = inputs[0]; // Input prices (e.g., Median Prices)
    int period = static_cast<int>(options[0]); // Period (e.g., 13 for Jaw)

    if (size < period || period < 1) return TI_INVALID_OPTION;

    // Calculate first SMMA as SMA
    double sum = 0.0;
    for (int i = 0; i < period; ++i) {
        sum += prices[i];
    }
    outputs[0][0] = sum / period;

    // Calculate subsequent SMMA values
    for (int i = period; i < size; ++i) {
        outputs[0][i - period + 1] = (outputs[0][i - period] * (period - 1) + prices[i]) / period;
    }

    return TI_OKAY; // Success
}

int extras::ti_donchian_start(const double options[])
{
    return static_cast<int>(options[0]) - 1;
}

int extras::ti_donchian(int size, const double* inputs[], const double options[], double* outputs[])
{
    const double* highPrices = inputs[0]; // High prices
    const double* lowPrices = inputs[1];  // Low prices
    int period = static_cast<int>(options[0]); // Period (e.g., 20)

    if (size < period || period < 1) return TI_INVALID_OPTION;

    for (int i = period - 1; i < size; ++i) {
        // Find max high and min low over the past 'period' candles
        double maxHigh = highPrices[i - period + 1];
        double minLow = lowPrices[i - period + 1];
        for (int j = i - period + 2; j <= i; ++j) {
            maxHigh = std::max(maxHigh, highPrices[j]);
            minLow = std::min(minLow, lowPrices[j]);
        }
        int outputIdx = i - (period - 1);
        outputs[0][outputIdx] = maxHigh;             // Upper band
        outputs[2][outputIdx] = minLow;              // Lower band
        outputs[1][outputIdx] = (maxHigh + minLow) / 2.0; // Middle band
    }

    return TI_OKAY;
}

int extras::ti_keltner_channel_start(const double options[])
{
    double ema_opts[] = { options[0] };
    double atr_opts[] = { options[1] };
    return std::max(ti_ema_start(ema_opts), ti_atr_start(atr_opts));
}

int extras::ti_keltner_channel(int size, const double* inputs[], const double options[], double* outputs[])
{
    int ema_period = static_cast<int>(options[0]);
    int atr_period = static_cast<int>(options[1]);
    double multiplier = options[2];
    if (ema_period < 1 || atr_period < 1) return TI_INVALID_OPTION;

    // Compute ATR
    std::vector<double> atr;
    atr.resize(size - atr_period + 1);
    const double* atr_inputs[3] = { inputs[0], inputs[1], inputs[2]}; // high, low, close
    double atr_opts[] = { static_cast<double>(atr_period) };
    double* atr_out[1] = { atr.data() };
    int result = ti_atr(size, atr_inputs, atr_opts, atr_out);
    if (result != TI_OKAY) return result;

    // Compute EMA into outputs[1]
    const double* ema_inputs[1] = { inputs[2] + atr_period - 1}; // close
    double ema_opts[] = { static_cast<double>(ema_period) };
	double* ema_outputs[1] = { outputs[1] }; // middle band
    result = ti_ema(size - atr_period + 1, ema_inputs, ema_opts, ema_outputs);
    if (result != TI_OKAY) return result;

    // Compute bands
    for (int i = 0; i < size - atr_period + 1; ++i) 
    {
        double middle = outputs[1][i];
        double atr_val = atr[i];
        outputs[0][i] = middle + multiplier * atr_val; // upper
        outputs[2][i] = middle - multiplier * atr_val; // lower
    }
    return TI_OKAY;
}