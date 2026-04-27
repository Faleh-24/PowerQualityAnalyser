#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE 512
#define MAX_SAMPLES 1000
#define CLIP_THRESHOLD 324.9
#define NOMINAL_VOLTAGE 230.0
#define TOLERANCE_PERCENT 10.0

WaveformSample *load_data(const char *filename, int *count) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return NULL;
    }

    WaveformSample *samples = malloc(MAX_SAMPLES * sizeof(WaveformSample));
    if (samples == NULL) {
        printf("Error: memory allocation failed\n");
        fclose(fp);
        return NULL;
    }

    char line[MAX_LINE];
    int row = 0;

    fgets(line, MAX_LINE, fp);

    while (fgets(line, MAX_LINE, fp) != NULL && row < MAX_SAMPLES) {
        char *token;

        token = strtok(line, ",");
        samples[row].timestamp = atof(token);

        token = strtok(NULL, ",");
        samples[row].phase_A_voltage = atof(token);

        token = strtok(NULL, ",");
        samples[row].phase_B_voltage = atof(token);

        token = strtok(NULL, ",");
        samples[row].phase_C_voltage = atof(token);

        token = strtok(NULL, ",");
        samples[row].line_current = atof(token);

        token = strtok(NULL, ",");
        samples[row].frequency = atof(token);

        token = strtok(NULL, ",");
        samples[row].power_factor = atof(token);

        token = strtok(NULL, ",\n");
        samples[row].thd_percent = atof(token);

        row++;
    }

    fclose(fp);
    *count = row;
    return samples;
}

int write_results(const char *filename, WaveformSample *samples, int count) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not create file %s\n", filename);
        return 0;
    }

    fprintf(fp, "========================================\n");
    fprintf(fp, "  Power Quality Analysis Report\n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "Total samples analysed: %d\n\n", count);

    char *phase_names[] = {"Phase A", "Phase B", "Phase C"};
    int total_clipped = 0;

    for (int p = 0; p < 3; p++) {
        double rms = compute_rms(samples, count, p);
        double dc = compute_dc_offset(samples, count, p);
        double pp = compute_peak_to_peak(samples, count, p);
        int clipped = detect_clipping(samples, count, p, CLIP_THRESHOLD);
        int compliant = check_compliance(rms, NOMINAL_VOLTAGE, TOLERANCE_PERCENT);
        total_clipped = total_clipped + clipped;

        fprintf(fp, "--- %s ---\n", phase_names[p]);
        fprintf(fp, "  RMS Voltage:     %.2f V\n", rms);
        fprintf(fp, "  DC Offset:       %.4f V\n", dc);
        fprintf(fp, "  Peak-to-Peak:    %.2f V\n", pp);
        fprintf(fp, "  Clipped samples: %d\n", clipped);
        fprintf(fp, "  Compliance:      %s\n\n", compliant ? "COMPLIANT" : "NOT COMPLIANT");
    }

    fprintf(fp, "Total clipped samples (all phases): %d\n\n", total_clipped);

    double freq_min = samples[0].frequency;
    double freq_max = samples[0].frequency;
    double pf_min = samples[0].power_factor;
    double pf_max = samples[0].power_factor;
    double thd_min = samples[0].thd_percent;
    double thd_max = samples[0].thd_percent;

    for (int i = 1; i < count; i++) {
        if ((samples + i)->frequency < freq_min) freq_min = (samples + i)->frequency;
        if ((samples + i)->frequency > freq_max) freq_max = (samples + i)->frequency;
        if ((samples + i)->power_factor < pf_min) pf_min = (samples + i)->power_factor;
        if ((samples + i)->power_factor > pf_max) pf_max = (samples + i)->power_factor;
        if ((samples + i)->thd_percent < thd_min) thd_min = (samples + i)->thd_percent;
        if ((samples + i)->thd_percent > thd_max) thd_max = (samples + i)->thd_percent;
    }

    fprintf(fp, "--- Summary Statistics ---\n");
    fprintf(fp, "  Frequency range:     %.3f Hz to %.3f Hz\n", freq_min, freq_max);
    fprintf(fp, "  Power factor range:  %.3f to %.3f\n", pf_min, pf_max);
    fprintf(fp, "  THD range:           %.2f%% to %.2f%%\n", thd_min, thd_max);

    fprintf(fp, "\n========================================\n");
    fprintf(fp, "  End of Report\n");
    fprintf(fp, "========================================\n");

    fclose(fp);
    return 1;
}
