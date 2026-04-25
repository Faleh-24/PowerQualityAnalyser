#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

#define CLIP_THRESHOLD 324.9
#define NOMINAL_VOLTAGE 230.0
#define TOLERANCE_PERCENT 10.0

int main() {
    printf("=== Power Quality Waveform Analyser ===\n\n");

    int count = 0;
    WaveformSample *samples = load_data("power_quality_log.csv", &count);

    if (samples == NULL) {
        return 1;
    }

    printf("Loaded %d samples from file.\n\n", count);

    char *phase_names[] = {"Phase A", "Phase B", "Phase C"};
    int total_clipped = 0;

    for (int p = 0; p < 3; p++) {
        double rms = compute_rms(samples, count, p);
        double dc = compute_dc_offset(samples, count, p);
        double pp = compute_peak_to_peak(samples, count, p);
        int clipped = detect_clipping(samples, count, p, CLIP_THRESHOLD);
        int compliant = check_compliance(rms, NOMINAL_VOLTAGE, TOLERANCE_PERCENT);
        total_clipped = total_clipped + clipped;

        printf("%s:\n", phase_names[p]);
        printf("  RMS Voltage:    %.2f V\n", rms);
        printf("  DC Offset:      %.4f V\n", dc);
        printf("  Peak-to-Peak:   %.2f V\n", pp);
        printf("  Clipped samples: %d\n", clipped);
        printf("  Compliance:     %s\n", compliant ? "COMPLIANT" : "NOT COMPLIANT");
        printf("\n");
    }

    printf("Total clipped samples (all phases): %d\n\n", total_clipped);

    double freq_min = samples[0].frequency;
    double freq_max = samples[0].frequency;
    double pf_min = samples[0].power_factor;
    double pf_max = samples[0].power_factor;
    double thd_min = samples[0].thd_percent;
    double thd_max = samples[0].thd_percent;

    for (int i = 1; i < count; i++) {
        if (samples[i].frequency < freq_min) freq_min = samples[i].frequency;
        if (samples[i].frequency > freq_max) freq_max = samples[i].frequency;
        if (samples[i].power_factor < pf_min) pf_min = samples[i].power_factor;
        if (samples[i].power_factor > pf_max) pf_max = samples[i].power_factor;
        if (samples[i].thd_percent < thd_min) thd_min = samples[i].thd_percent;
        if (samples[i].thd_percent > thd_max) thd_max = samples[i].thd_percent;
    }

    printf("Summary Statistics:\n");
    printf("  Frequency range:     %.3f Hz to %.3f Hz\n", freq_min, freq_max);
    printf("  Power factor range:  %.3f to %.3f\n", pf_min, pf_max);
    printf("  THD range:           %.2f%% to %.2f%%\n", thd_min, thd_max);

    free(samples);
    printf("\nMemory freed. Program finished.\n");
    return 0;
}
