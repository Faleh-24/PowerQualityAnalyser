#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 512
#define MAX_SAMPLES 1000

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
