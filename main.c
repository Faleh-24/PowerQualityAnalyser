#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

int main() {
    printf("=== Power Quality Waveform Analyser ===\n\n");

    int count = 0;
    WaveformSample *samples = load_data("power_quality_log.csv", &count);

    if (samples == NULL) {
        return 1;
    }

    printf("Loaded %d samples from file.\n\n", count);

    char *phase_names[] = {"Phase A", "Phase B", "Phase C"};

    for (int p = 0; p < 3; p++) {
        double rms = compute_rms(samples, count, p);
        double dc = compute_dc_offset(samples, count, p);

        printf("%s:\n", phase_names[p]);
        printf("  RMS Voltage: %.2f V\n", rms);
        printf("  DC Offset:   %.4f V\n", dc);
        printf("\n");
    }

    free(samples);
    printf("Memory freed. Program finished.\n");
    return 0;
}
