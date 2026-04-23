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

    printf("First 5 samples:\n");
    for (int i = 0; i < 5; i++) {
        printf("Row %d: t=%.4f  A=%.2f  B=%.2f  C=%.2f\n",
               i, samples[i].timestamp,
               samples[i].phase_A_voltage,
               samples[i].phase_B_voltage,
               samples[i].phase_C_voltage);
    }

    printf("\nLast sample:\n");
    printf("Row %d: t=%.4f  A=%.2f  B=%.2f  C=%.2f\n",
           count - 1, samples[count - 1].timestamp,
           samples[count - 1].phase_A_voltage,
           samples[count - 1].phase_B_voltage,
           samples[count - 1].phase_C_voltage);

    free(samples);
    printf("\nMemory freed. Program finished.\n");
    return 0;
}
