#include "waveform.h"
#include <math.h>

static double get_voltage(WaveformSample *sample, int phase) {
    if (phase == 0) return sample->phase_A_voltage;
    if (phase == 1) return sample->phase_B_voltage;
    return sample->phase_C_voltage;
}

double compute_rms(WaveformSample *samples, int count, int phase) {
    double sum_sq = 0.0;
    for (int i = 0; i < count; i++) {
        double v = get_voltage(samples + i, phase);
        sum_sq = sum_sq + v * v;
    }
    return sqrt(sum_sq / count);
}

double compute_dc_offset(WaveformSample *samples, int count, int phase) {
    double sum = 0.0;
    for (int i = 0; i < count; i++) {
        double v = get_voltage((samples + i), phase);
        sum = sum + v;
    }
    return sum / count;
}
