#include "HX711.h"

#define DOUT  3
#define CLK   2

HX711 scale;

float calibration_factor = 4200.0;  // Adjust during calibration

void setup() {
  Serial.begin(9600);
  scale.begin(DOUT, CLK);

  scale.set_scale();
  scale.tare();  // Reset scale to 0

  Serial.println("Weighing Scale Ready");
}

void loop() {
  scale.set_scale(calibration_factor);
  float weight = scale.get_units(10);

  Serial.print("Weight: ");
  Serial.print(weight);
  Serial.println(" g");
}
