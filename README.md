# Edge AI Gesture Recognition on ESP32 (simulated)

Phone accelerometer data -> Edge Impulse -> quantized int8 model -> ESP32 firmware (PlatformIO) -> Wokwi simulation.

## What it does
Classifies 4 gestures (circle, swipe, shake, idle) from 2-second accelerometer windows.
The firmware runs the Edge Impulse pipeline (Spectral Analysis + small dense network) on a simulated ESP32 and lights an LED for any gesture other than idle.

## Pipeline
1. Data: about 11.5 min recorded with a phone accelerometer (62.5 Hz, 3 axes, 10 s samples), automatic 80/20 train/test split.
2. Impulse: 2000 ms window, 200 ms stride, Spectral Analysis, dense NN (20 and 10 neurons).
3. Deployment: Arduino library, int8 quantized, EON Compiler.
4. Firmware: PlatformIO + Arduino framework on ESP32, simulated in Wokwi.

## Results
| Metric | Value |
|---|---|
| Validation accuracy | 95.7% |
| Test accuracy (int8, unseen data) | 85.71% |
| Estimated latency, ESP32 240 MHz (DSP + NN) | about 30 ms |
| Estimated model RAM / flash | 2.2 KB / 15.1 KB |
| Full firmware build (Arduino core + SDK) | RAM 7.4%, Flash 28.9% |

Latency and memory for the model are Edge Impulse estimates for an ESP32 at 240 MHz.
In the Wokwi run, the logged timings were DSP about 28 ms and NN about 4 ms. These are simulated, not measured on real silicon.

## Known limitations
- Slow, gentle circles can be mistaken for idle, and fast swipes for shake (see confusion matrix).
- Data comes from one person and one phone, with a small test set.
- The simulation replays four recorded windows instead of reading a live sensor.

## Next steps
- Record more low-amplitude and mixed-speed samples and retrain.
- Run on a real ESP32 with an MPU6050 and measure the real latency.

## How to run
1. Install VS Code with the PlatformIO and Wokwi extensions.
2. Open the `firmware` folder, build, then run `Wokwi: Start Simulator`.
3. To regenerate the test windows from Edge Impulse raw features, put them in `firmware/vectors/*.txt` and run `python make_vectors.py`.
## Screenshots
![Confusion matrix on the test set (int8)](images/confusion_matrix_test_int8.png)
![Wokwi serial output](images/wokwi_serial_output.png)