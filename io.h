#ifndef IO_H
#define IO_H

#include "waveform.h"

WaveformSample *load_data(const char *filename, int *count);
int write_results(const char *filename, WaveformSample *samples, int count);

#endif
