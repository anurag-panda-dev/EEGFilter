/**
 * @file basic_filtering.cpp
 * @brief Demonstration file for real-time 4th-order IIR Butterworth EEG filtering.
 * 
 * This example showcases how to process biopotential analog signals from an EEG 
 * sensor frontend at a deterministic 256 Hz sampling rate using a hardware-independent
 * microsecond timing loop.
 */

#include <Arduino.h>
#include <EEGFilter.h>

// Hardware Pin Configuration
const int PIN_EEG_OUT = A0;   // Analog input reading the raw conditioned EEG waveform

// Instantiate the EEGFilter core engine instance
EEGFilter filter;

// Fixed temporal constraint configuration:
// 1,000,000 microseconds / 256 Hz sampling rate = 3,906.25 microseconds per sample step
// We use 3906 microseconds to maintain alignment close to the target interval
const unsigned long TIMESTEP_US = 3906; 
unsigned long scheduledTime = 0;

void setup() {
    // Open high-speed serial pipeline for stable telemetry visualization
    Serial.begin(115200);
    while (!Serial) {
        ; // Pause execution until hardware serial stream synchronizes
    }
    
    // Initialize filter internal delay registers and state structures
    filter.begin();
    
    // Seed initial clock tracking variable
    scheduledTime = micros();
}

void loop() {
    // Strict, jitter-free real-time execution checker via rollover-safe subtraction
    if (micros() - scheduledTime >= TIMESTEP_US) {
        // Increment next step checkpoint execution marker dynamically
        scheduledTime += TIMESTEP_US;

        // Sample the raw instantaneous ADC voltage channel
        int rawADC = analogRead(PIN_EEG_OUT);
        
        // Execute the 4th-order biquad DSP progression step (0.5 Hz - 29.5 Hz)
        float cleanEEG = filter.step(static_cast<float>(rawADC));
        
        // Output space-delimited trace logs directly optimized for Telemetry/Serial Plotters
        Serial.print(rawADC);
        Serial.print(" ");
        Serial.println(cleanEEG);
    }
}