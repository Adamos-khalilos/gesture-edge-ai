#include "gesture_logic.h"
#include <stdio.h>
#include <string.h>

int gl_argmax(const float* scores, size_t n) {
    if (scores == NULL || n == 0) return -1;
    size_t best = 0;
    for (size_t i = 1; i < n; i++) {
        if (scores[i] > scores[best]) best = i;  // strict >, first wins ties
    }
    return (int)best;
}

bool gl_window_size_ok(size_t len, size_t expected) {
    return len == expected;
}

bool gl_is_gesture(const char* label) {
    if (label == NULL) return false;
    return strcmp(label, "idle") != 0;
}

int gl_format_result(char* buf, size_t buf_len,
                     const char* input_name, const char* label,
                     float score, int dsp_ms, int nn_ms) {
    if (buf == NULL || buf_len == 0) return -1;
    if (input_name == NULL) input_name = "?";
    if (label == NULL) label = "?";
    return snprintf(buf, buf_len,
                    "Input: %-7s -> Predicted: %-7s (%.2f) | DSP %d ms, NN %d ms (simulated)",
                    input_name, label, score, dsp_ms, nn_ms);
}
