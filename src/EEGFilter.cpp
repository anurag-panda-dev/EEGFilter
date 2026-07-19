#include "EEGFilter.h"

EEGFilter::EEGFilter() {
    reset();
}

void EEGFilter::begin() {
    reset();
}

void EEGFilter::reset() {
    for (size_t i = 0; i < NUM_SECTIONS; ++i) {
        _states[i].z1 = 0.0f;
        _states[i].z2 = 0.0f;
    }
}

float EEGFilter::step(float input) {
    float output = input;

    // --- SECTION 1 ---
    // Coefficients derived from python scipy.signal.butter: b=[0.00735282, 0.01470564, 0.00735282], a=[1.0, -0.95391350, 0.25311356]
    {
        float x = output - (-0.95391350f * _states[0].z1) - (0.25311356f * _states[0].z2);
        output = (0.00735282f * x) + (0.01470564f * _states[0].z1) + (0.00735282f * _states[0].z2);
        _states[0].z2 = _states[0].z1;
        _states[0].z1 = x;
    }

    // --- SECTION 2 ---
    // Coefficients: b=[1.0, 2.0, 1.0], a=[1.0, -1.20596630, 0.60558332]
    {
        float x = output - (-1.20596630f * _states[1].z1) - (0.60558332f * _states[1].z2);
        output = (1.00000000f * x) + (2.00000000f * _states[1].z1) + (1.00000000f * _states[1].z2);
        _states[1].z2 = _states[1].z1;
        _states[1].z1 = x;
    }

    // --- SECTION 3 ---
    // Coefficients: b=[1.0, -2.0, 1.0], a=[1.0, -1.97690645, 0.97706395]
    {
        float x = output - (-1.97690645f * _states[2].z1) - (0.97706395f * _states[2].z2);
        output = (1.00000000f * x) + (-2.00000000f * _states[2].z1) + (1.00000000f * _states[2].z2);
        _states[2].z2 = _states[2].z1;
        _states[2].z1 = x;
    }

    // --- SECTION 4 ---
    // Coefficients: b=[1.0, -2.0, 1.0], a=[1.0, -1.99071687, 0.99086813]
    {
        float x = output - (-1.99071687f * _states[3].z1) - (0.99086813f * _states[3].z2);
        output = (1.00000000f * x) + (-2.00000000f * _states[3].z1) + (1.00000000f * _states[3].z2);
        _states[3].z2 = _states[3].z1;
        _states[3].z1 = x;
    }

    return output;
}