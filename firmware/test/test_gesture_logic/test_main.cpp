#include <unity.h>
#include <string.h>
#include "gesture_logic.h"

void setUp(void) {}
void tearDown(void) {}

// ---- gl_argmax ----
void test_argmax_picks_highest(void) {
    float s[4] = {0.1f, 0.7f, 0.1f, 0.1f};
    TEST_ASSERT_EQUAL_INT(1, gl_argmax(s, 4));
}
void test_argmax_last_index(void) {
    float s[4] = {0.1f, 0.1f, 0.2f, 0.6f};
    TEST_ASSERT_EQUAL_INT(3, gl_argmax(s, 4));
}
void test_argmax_tie_returns_first(void) {
    float s[3] = {0.5f, 0.5f, 0.0f};
    TEST_ASSERT_EQUAL_INT(0, gl_argmax(s, 3));
}
void test_argmax_all_zero(void) {
    float s[3] = {0.0f, 0.0f, 0.0f};
    TEST_ASSERT_EQUAL_INT(0, gl_argmax(s, 3));
}
void test_argmax_negative_values(void) {
    float s[3] = {-3.0f, -1.0f, -2.0f};
    TEST_ASSERT_EQUAL_INT(1, gl_argmax(s, 3));
}
void test_argmax_empty_returns_minus1(void) {
    float s[1] = {0.0f};
    TEST_ASSERT_EQUAL_INT(-1, gl_argmax(s, 0));
}
void test_argmax_null_returns_minus1(void) {
    TEST_ASSERT_EQUAL_INT(-1, gl_argmax(NULL, 4));
}

// ---- gl_window_size_ok ----
void test_window_size_match(void) {
    TEST_ASSERT_TRUE(gl_window_size_ok(600, 600));
}
void test_window_size_mismatch(void) {
    TEST_ASSERT_FALSE(gl_window_size_ok(599, 600));
    TEST_ASSERT_FALSE(gl_window_size_ok(0, 600));
}

// ---- gl_is_gesture ----
void test_idle_is_not_gesture(void) {
    TEST_ASSERT_FALSE(gl_is_gesture("idle"));
}
void test_other_labels_are_gestures(void) {
    TEST_ASSERT_TRUE(gl_is_gesture("circle"));
    TEST_ASSERT_TRUE(gl_is_gesture("swipe"));
    TEST_ASSERT_TRUE(gl_is_gesture("shake"));
}
void test_null_label_is_not_gesture(void) {
    TEST_ASSERT_FALSE(gl_is_gesture(NULL));
}

// ---- gl_format_result ----
void test_format_matches_firmware_output(void) {
    char buf[128];
    gl_format_result(buf, sizeof(buf), "circle", "circle", 0.87f, 5, 30);
    TEST_ASSERT_EQUAL_STRING(
        "Input: circle  -> Predicted: circle  (0.87) | DSP 5 ms, NN 30 ms (simulated)", buf);
}
void test_format_pads_short_labels(void) {
    char buf[128];
    gl_format_result(buf, sizeof(buf), "idle", "idle", 1.0f, 1, 2);
    TEST_ASSERT_EQUAL_STRING(
        "Input: idle    -> Predicted: idle    (1.00) | DSP 1 ms, NN 2 ms (simulated)", buf);
}
void test_format_small_buffer_is_terminated(void) {
    char buf[10];
    int n = gl_format_result(buf, sizeof(buf), "circle", "circle", 0.5f, 1, 1);
    TEST_ASSERT_TRUE(n >= (int)sizeof(buf));        // output was truncated
    TEST_ASSERT_EQUAL_INT(9, (int)strlen(buf));     // but still null-terminated
}
void test_format_null_buffer(void) {
    TEST_ASSERT_EQUAL_INT(-1, gl_format_result(NULL, 10, "a", "b", 0.5f, 1, 1));
}
void test_format_null_names_do_not_crash(void) {
    char buf[128];
    gl_format_result(buf, sizeof(buf), NULL, NULL, 0.5f, 1, 1);
    TEST_ASSERT_NOT_NULL(strstr(buf, "Input: ?"));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_argmax_picks_highest);
    RUN_TEST(test_argmax_last_index);
    RUN_TEST(test_argmax_tie_returns_first);
    RUN_TEST(test_argmax_all_zero);
    RUN_TEST(test_argmax_negative_values);
    RUN_TEST(test_argmax_empty_returns_minus1);
    RUN_TEST(test_argmax_null_returns_minus1);
    RUN_TEST(test_window_size_match);
    RUN_TEST(test_window_size_mismatch);
    RUN_TEST(test_idle_is_not_gesture);
    RUN_TEST(test_other_labels_are_gestures);
    RUN_TEST(test_null_label_is_not_gesture);
    RUN_TEST(test_format_matches_firmware_output);
    RUN_TEST(test_format_pads_short_labels);
    RUN_TEST(test_format_small_buffer_is_terminated);
    RUN_TEST(test_format_null_buffer);
    RUN_TEST(test_format_null_names_do_not_crash);
    return UNITY_END();
}