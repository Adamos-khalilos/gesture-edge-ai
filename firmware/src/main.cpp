#include <Arduino.h>
#include <gesture-recognition_inferencing.h>
#include "test_vectors.h"
#include "gesture_logic.h"

#define LED_PIN 2

struct TestCase {
  const char *name;
  const float *data;
  size_t len;
};

static const TestCase cases[] = {
  {"circle", vec_circle, sizeof(vec_circle) / sizeof(float)},
  {"swipe",  vec_swipe,  sizeof(vec_swipe)  / sizeof(float)},
  {"shake",  vec_shake,  sizeof(vec_shake)  / sizeof(float)},
  {"idle",   vec_idle,   sizeof(vec_idle)   / sizeof(float)},
};

static const float *current_data;

static int get_data(size_t offset, size_t length, float *out_ptr) {
  memcpy(out_ptr, current_data + offset, length * sizeof(float));
  return 0;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  delay(500);
  Serial.println("Edge AI gesture recognition - simulated ESP32");
  Serial.printf("Model expects %d values per window\n",
                EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE);
}

void loop() {
  for (const TestCase &tc : cases) {
    if (!gl_window_size_ok(tc.len, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE)) {
      Serial.printf("[%s] wrong size: %d (expected %d)\n",
                    tc.name, (int)tc.len, EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE);
      continue;
    }
    current_data = tc.data;

    signal_t signal;
    signal.total_length = EI_CLASSIFIER_DSP_INPUT_FRAME_SIZE;
    signal.get_data = &get_data;

    ei_impulse_result_t result;
    EI_IMPULSE_ERROR err = run_classifier(&signal, &result, false);
    if (err != EI_IMPULSE_OK) {
      Serial.printf("[%s] inference error %d\n", tc.name, err);
      continue;
    }

    float scores[EI_CLASSIFIER_LABEL_COUNT];
    for (size_t i = 0; i < EI_CLASSIFIER_LABEL_COUNT; i++) {
      scores[i] = result.classification[i].value;
    }
    int best = gl_argmax(scores, EI_CLASSIFIER_LABEL_COUNT);
    if (best < 0) continue;
    const char *label = result.classification[best].label;

    char line[128];
    gl_format_result(line, sizeof(line), tc.name, label, scores[best],
                     (int)result.timing.dsp, (int)result.timing.classification);
    Serial.println(line);

    digitalWrite(LED_PIN, gl_is_gesture(label));  // LED on for any gesture
    delay(1500);
  }
  Serial.println("---");
}