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
        double v = get_voltage(samples + i, phase);
        sum = sum + v;
    }
    return sum / count;
}

double compute_peak_to_peak(WaveformSample *samples, int count, int phase) {
    double max_val = get_voltage(samples, phase);
    double min_val = get_voltage(samples, phase);

    for (int i = 1; i < count; i++) {
        double v = get_voltage(samples + i, phase);
        if (v > max_val) {
            max_val = v;
        }
        if (v < min_val) {
            min_val = v;
        }
    }
    return max_val - min_val;
}

int detect_clipping(WaveformSample *samples, int count, int phase, double threshold) {
    int clipped = 0;
    for (int i = 0; i < count; i++) {
        double v = get_voltage(samples + i, phase);
        if (fabs(v) >= threshold) {
            clipped++;
        }
    }
    return clipped;
}

int check_compliance(double rms, double nominal, double tolerance) {
    double lower = nominal - (nominal * tolerance / 100.0);
    double upper = nominal + (nominal * tolerance / 100.0);
    if (rms >= lower && rms <= upper) {
        return 1;
    }
    return 0;
}
