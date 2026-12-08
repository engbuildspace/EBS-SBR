
#include <Arduino.h>
#include "LineFollowing.h"

void setup() {
    Serial.begin(115200);
    delay(1000);

    const float testCases[6][6] = {
        {1, 0, 0, 0, 0, 0}, // Far left
        {1, 1, 0, 0, 0, 0}, // Left edge, 2 sensors
        {0, 1, 1, 0, 0, 0}, // Slight left
        {0, 1, 1, 1, 0, 0}, // Wider detection, left
        {0, 0, 1, 1, 0, 0}, // Centre
        {0, 0, 0, 1, 1, 1}, // Wider detection, right
        {0, 0, 0, 1, 1, 0}, // Slight right
        {0, 0, 0, 0, 1, 1}, // Right edge, 2 sensors
        {0, 0, 0, 0, 0, 1}, // Far right
        {0, 0, 0, 0, 0, 0}  // Line lost
    };

    const int numTests =
        sizeof(testCases) / sizeof(testCases[0]);

    const float Kp = 0.2f;

    for (int i = 0; i < numTests; i++) {
        LineResult result =
            calculateLineFollowing(testCases[i], Kp);

        Serial.printf(
            "Test %d | Detected: %d | Error: %.2f | Steering: %.2f\n",
            i + 1,
            result.lineDetected,
            result.error,
            result.steering
        );
    }
}

void loop() {
    // No motor control yet
}
