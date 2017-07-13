#pragma once

#include <vector>
#include <string>

#include "XOPStandardHeaders.h"

std::string HandleAsString(Handle H);
Handle StringAsHandle(const std::string& str);

std::vector<std::string> WaveToStringArray(waveHndl w);
std::vector<double> WaveToDoubleArray(waveHndl w);
waveHndl StringArrayToWave(const std::vector<std::string>& array);
waveHndl NumberArrayToWave(const std::vector<double>& array);
waveHndl BoolArrayToWave(const std::vector<bool>& array);

std::pair<char*, size_t> WaveDataPtrAndSize(waveHndl w);
waveHndl WaveWithData(const char* data, size_t nBytes);
