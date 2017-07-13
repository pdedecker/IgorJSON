#include "IgorUtils.h"

#include <memory>
#include <numeric>
#include <algorithm>

std::string HandleAsString(Handle H) {
    if (H == nullptr) {
        throw int(USING_NULL_STRVAR);
    }
    size_t len = WMGetHandleSize(H);
    std::string result(len, '0');
    GetCStringFromHandle(H, &(result[0]), len);
    return result;
}

Handle StringAsHandle(const std::string& str) {
    Handle H = WMNewHandle(str.size());
    if (H == nullptr) {
        throw int(NOMEM);
    }
    int err = PutCStringInHandle(str.c_str(), H);
    if (err)
        throw err;
    return H;
}

std::vector<std::string> WaveToStringArray(waveHndl w) {
    if (w == nullptr) {
        throw int(EXPECTED_TEXT_WAVE);
    }
    if (WaveType(w) != TEXT_WAVE_TYPE) {
        throw int(EXPECTED_TEXT_WAVE);
    }
    int numDims = 0;
    int err = MDGetWaveDimensions(w, &numDims, nullptr);
    if (err)
        throw err;
    if (numDims == 0) {
        return std::vector<std::string>();
    }
    if (numDims != 1) {
        throw int(INCOMPATIBLE_DIMENSIONING);
    }
    size_t numPoints = WavePoints(w);
    std::vector<std::string> array;
    array.reserve(numPoints);

    Handle wData = nullptr;
    err = GetTextWaveData(w, 1, &wData);
    if (err)
        throw err;
    std::shared_ptr<Handle> dataPtr(&wData, [] (Handle* hp) {WMDisposeHandle(*hp); });
    size_t* strOffsets = reinterpret_cast<size_t*>(*wData);
    char* strData = *wData;
    for (size_t i = 0; i < numPoints; i += 1) {
        size_t offset = strOffsets[i];
        array.emplace_back(std::string(strData + offset));
    }
    return array;
}

std::vector<double> WaveToDoubleArray(waveHndl w) {
    if (w == nullptr) {
        throw int(EXPECTED_TEXT_WAVE);
    }
    int wType = WaveType(w);
    if ((wType == TEXT_WAVE_TYPE) || (wType == WAVE_TYPE) || (wType == DATAFOLDER_TYPE)) {
        throw int(EXPECTED_NUMERIC_WAVE);
    }
    if (wType & NT_CMPLX) {
        throw int(NO_COMPLEX_WAVE);
    }
    int numDims = 0;
    int err = MDGetWaveDimensions(w, &numDims, nullptr);
    if (err)
        throw err;
    if (numDims == 0) {
        return std::vector<double>();
    }
    if (numDims != 1) {
        throw int(INCOMPATIBLE_DIMENSIONING);
    }
    size_t numPoints = WavePoints(w);
    std::vector<double> array;
    array.resize(numPoints);
    err = MDGetDPDataFromNumericWave(w, array.data());
    if (err)
        throw err;
    return array;
}

waveHndl StringArrayToWave(const std::vector<std::string>& array) {
    size_t nStrings = array.size();

    waveHndl outputWave;
    CountInt dimensionSizes[MAX_DIMENSIONS + 1] = {0};
    dimensionSizes[0] = nStrings;
    int err = MDMakeWave(&outputWave, "FREE", (Handle)-1, dimensionSizes, TEXT_WAVE_TYPE, 1);
    if (err)
        throw err;

    std::vector<size_t> stringLengths(nStrings);
    std::transform(array.cbegin(), array.cend(), stringLengths.begin(), [] (const auto& str) -> size_t {return str.length(); });
    size_t summedStrLength = std::accumulate(stringLengths.cbegin(), stringLengths.cend(), (size_t)0);
    Handle textData = WMNewHandle(summedStrLength + nStrings);	// extra space for null
    if (textData == nullptr)
        throw int(NOMEM);
    std::shared_ptr<Handle> textDataPtr(&textData, [] (Handle* h) {WMDisposeHandle(*h); });
    char* bufPtr = *textData;
    for (const auto& str : array) {
        memcpy(bufPtr, str.c_str(), str.length() + 1);
        bufPtr += str.length() + 1;
    }
    err = SetTextWaveData(outputWave, 0, textData);
    if (err)
        throw err;
    return outputWave;
}

waveHndl NumberArrayToWave(const std::vector<double>& array) {
    size_t nVals = array.size();

    waveHndl outputWave;
    CountInt dimensionSizes[MAX_DIMENSIONS + 1] = { 0 };
    dimensionSizes[0] = nVals;
    int err = MDMakeWave(&outputWave, "FREE", (Handle)-1, dimensionSizes, NT_FP64, 1);
    if (err)
        throw err;
    err = MDStoreDPDataInNumericWave(outputWave, array.data());
    if (err)
        throw err;
    return outputWave;
}

waveHndl BoolArrayToWave(const std::vector<bool>& array) {
    std::vector<double> dArray(array.size());
    std::transform(array.cbegin(), array.cend(), dArray.begin(), [] (bool b) -> double {return b; });
    return NumberArrayToWave(dArray);
}

std::pair<char*, size_t> WaveDataPtrAndSize(waveHndl w) {
    if (w == nullptr) {
        throw int(EXPECTED_NUMERIC_WAVE);
    }
    int wType = WaveType(w);
    if ((wType == TEXT_WAVE_TYPE) || (wType == WAVE_TYPE) || (wType == DATAFOLDER_TYPE)) {
        throw int(EXPECTED_NUMERIC_WAVE);
    }

    char* dataPtr = reinterpret_cast<char*>(WaveData(w));
    size_t dataLength = WaveMemorySize(w, 2);
    return std::pair<char*,size_t>(dataPtr, dataLength);
}

waveHndl WaveWithData(const char* data, size_t nBytes) {
    waveHndl outputWave;
    CountInt dimensionSizes[MAX_DIMENSIONS + 1] = { 0 };
    dimensionSizes[0] = nBytes;
    int err = MDMakeWave(&outputWave, "FREE", (Handle)-1, dimensionSizes, NT_I8 | NT_UNSIGNED, 1);
    if (err)
        throw err;
    memcpy(WaveData(outputWave), data, nBytes);
    return outputWave;
}
