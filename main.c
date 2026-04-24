#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

#define CLIP_THRESHOLD 324.9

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
        total_clipped = total_clipped + clipped;

        printf("%s:\n", phase_names[p]);
        printf("  RMS Voltage:    %.2f V\n", rms);
        printf("  DC Offset:      %.4f V\n", dc);
        printf("  Peak-to-Peak:   %.2f V\n", pp);
        printf("  Clipped samples: %d\n", clipped);
        printf("\n");
    }

    printf("Total clipped samples (all phases): %d\n", total_clipped);

    free(samples);
    printf("\nMemory freed. Program finished.\n");
    return 0;
}
