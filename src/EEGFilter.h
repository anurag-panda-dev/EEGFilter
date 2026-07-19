#ifndef EEG_FILTER_H
#define EEG_FILTER_H

#include <Arduino.h>

/**
 * @class EEGFilter
 * @brief Production-grade 4th-order Butterworth Band-Pass IIR Filter for EEG applications.
 * 
 * This class encapsulates an 8-pole (order 4 bandpass results in 8 poles) IIR filter configured via 
 * four cascaded Second-Order Sections (SOS / Biquads). Optimized for 32-bit floating point hardware targets.
 * 
 * Specifications:
 * - Sampling Frequency: 256.0 Hz
 * - Passband: [0.5, 29.5] Hz
 */
class EEGFilter {
public:
    /**
     * @brief Construct a new EEGFilter instance.
     * Initializes all history delay registers to zero.
     */
    EEGFilter();

    /**
     * @brief Initializes lifecycle configurations.
     * Clears filter internal state vectors.
     */
    void begin();

    /**
     * @brief Process a single raw analog sample through the cascaded biquad framework.
     * @param input Raw microvolt/ADC numeric representation from the sensor.
     * @return float Cleaned, bandpass-filtered signal value.
     */
    float step(float input);

    /**
     * @brief Flushes history buffers. Essential when switching streams or resetting hardware states.
     */
    void reset();

private:
    // Structure holding state variables for Transposed Direct Form II implementation
    struct BiquadState {
        float z1;
        float z2;
    };

    // Four cascading biquad stages are required for an order 4 bandpass IIR configuration
    static constexpr size_t NUM_SECTIONS = 4;
    BiquadState _states[NUM_SECTIONS];
};

#endif // EEG_FILTER_H