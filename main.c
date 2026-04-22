#include <stdio.h>
#include "waveform.h"
#include "io.h"

int main() {
    printf("=== Power Quality Waveform Analyser ===\n\n");

    printf("WaveformSample struct size: %lu bytes\n", sizeof(WaveformSample));
    printf("Each sample holds 8 fields of type double.\n");

    printf("\nProgram finished.\n");
    return 0;
}
