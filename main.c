#include <stdio.h>
#include <stdlib.h>
#include "waveform.h"
#include "io.h"

#define CLIP_THRESHOLD 324.9
#define NOMINAL_VOLTAGE 230.0
#define TOLERANCE_PERCENT 10.0

int main(int argc, char *argv[]) {
    printf("=== Power Quality Waveform Analyser ===\n\n");

    if (argc < 2) {
        printf("Usage: %s <csv_filename>\n", argv[0]);
        printf("Example: %s power_quality_log.csv\n", argv[0]);
        return 1;
    }

    int count = 0;
    WaveformSample *samples = load_data(argv[1], &count);

    if (samples == NULL) {
        return 1;
    }

    if (count == 0) {
        printf("Error: file is empty or has no data rows\n");
        free(samples);
        return 1;
    }

    printf("Loaded %d samples from %s\n\n", count, argv[1]);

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

    if (write_results("results.txt", samples, count)) {
        printf("Results written to results.txt\n");
    }

    free(samples);
    printf("\nMemory freed. Program finished.\n");
    return 0;
}
