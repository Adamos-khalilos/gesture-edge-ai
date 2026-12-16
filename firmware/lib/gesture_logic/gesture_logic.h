#pragma once
#include <stddef.h>

// Index of the highest score. First index wins on ties.
// Returns -1 if scores is NULL or n == 0.
int gl_argmax(const float* scores, size_t n);

// True if the window length matches what the model expects.
bool gl_window_size_ok(size_t len, size_t expected);

// True for any label except "idle". NULL gives false.
bool gl_is_gesture(const char* label);

// Builds the serial result line. Same return value as snprintf.
// Returns -1 if buf is NULL or buf_len is 0.
int gl_format_result(char* buf, size_t buf_len,
                     const char* input_name, const char* label,
                     float score, int dsp_ms, int nn_ms);
