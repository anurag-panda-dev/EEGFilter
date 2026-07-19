# EEGFilter: Mathematical Modeling & Verification

This document outlines the signal processing characteristics and transfer functions utilized to create the 4th-order (8-pole) Butterworth Bandpass filter embedded within the `EEGFilter` library.

---

## 📐 Mathematical Formulation

The filter is realized via cascaded **Second-Order Sections (SOS)**, also known as **Biquads**, configured in a Transposed Direct Form II architecture. The total system transfer function H(z) is the product of the individual biquad transfer functions:

H(z) = H_1(z) * H_2(z) * H_3(z) * H_4(z)

Where each individual biquad section is defined by the standard difference equation format:

    b0 + b1 * z^-1 + b2 * z^-2
    H_k(z) = --------------------------
            1 + a1 * z^-1 + a2 * z^-2

### Structural Advantages

Implementing an 8-pole IIR filter directly as a single high-order difference equation introduces extreme arithmetic instability due to coefficient quantization errors on 32-bit floating point systems. Breaking the filter down into four sequential 2-pole biquad structures ensures absolute numerical tracking stability and eliminates runtime overflow vulnerabilities.

---

## 🐍 Reference Coefficient Script

The floating-point coefficients used inside `EEGFilter.cpp` were evaluated using `scipy.signal` with the parameters mapped out below:

```python
import scipy.signal as signal
import numpy as np

# Operational Parameters
fs = 256.0        # Sampling Rate (Hz)
lowcut = 0.5      # Lower Bandpass Corner (Hz)
highcut = 29.5    # Upper Bandpass Corner (Hz)
order = 4         # Filter Order (Yields 8 poles for Bandpass)

# Calculate Nyquist frequency
nyq = 0.5 * fs
low = lowcut / nyq
high = highcut / nyq

# Generate Second-Order Sections (SOS) matrix
sos = signal.butter(order, [low, high], btype='band', output='sos')

print("--- Cascaded Biquad Coefficients ---")
for i, section in enumerate(sos):
    print(f"Section {i+1}:")
    print(f"  b vectors: [{section[0]:.8f}, {section[1]:.8f}, {section[2]:.8f}]")
    print(f"  a vectors: [{section[3]:.8f}, {section[4]:.8f}, {section[5]:.8f}]")
```

---

## 📉 Structural Verification Guidelines

When observing the output stream, the filter exhibits the following performance parameters:

* **Transient Response Jitter:** Upon initial power-up or system reset (`filter.begin()`), the internal delay lines require roughly 250 milliseconds (1 / Fc1) to reach equilibrium. Discard initial processing values during this standard stabilization window.
* **Phase Delay:** As a non-linear phase filter (Butterworth characteristic), a predictable, constant group delay is introduced across the passband array. This preserves the vertical magnitude spikes of EEG waves (Alpha, Beta, Theta) perfectly without introducing synthetic waveform artifacts.
* **DC Baseline Nullification:** Any DC sensor offset voltage or very low-frequency drift (< 0.5 Hz) gets completely stripped away by the zeroes located at z = 1, driving the steady-state signal average strictly to 0.0.
