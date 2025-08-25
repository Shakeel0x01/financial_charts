#pragma once

#include <utility>
#include <vector>

#include "..\libs\tulip\indicators.h"

namespace extras
{
	int ti_smma_start(const double* options);
	int ti_smma(int size, TI_REAL const* const* inputs, TI_REAL const* options, TI_REAL* const* outputs);

	int ti_donchian_start(const double options[]);
	int ti_donchian(int size, const double* inputs[], const double options[], double* outputs[]);

	int ti_keltner_channel_start(const double options[]);
	int ti_keltner_channel(int size, const double* inputs[], const double options[], double* outputs[]);
}