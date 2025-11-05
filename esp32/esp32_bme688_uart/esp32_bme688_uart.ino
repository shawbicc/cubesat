#include <Wire.h>
#include <Adafruit_BME680.h>
#include <HardwareSerial.h>

#define SEALEVELPRESSURE_HPA (1013.25)

// BME688 object
Adafruit_BME680 bme;

// UART for Pixhawk
HardwareSerial pixhawkSerial(1);  // Use UART1
#define RXD1 16  // ESP32 RX (connect to Pixhawk TX)
#define TXD1 17  // ESP32 TX (connect to Pixhawk RX)

void setup() {
  Serial.begin(115200);
  Wire.begin(5, 4); // SDA, SCL
  pixhawkSerial.begin(57600, SERIAL_8N1, RXD1, TXD1);

  Serial.println("BME688 to Pixhawk UART bridge");

  // Initialize BME688
  if (!bme.begin(0x77)) {
    Serial.println("Could not find a valid BME688 sensor, check wiring!");
    while (1);
  }

  // Sensor settings
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); // 320°C for 150 ms
}

void loop() {
  if (!bme.performReading()) {
    Serial.println("Failed to perform BME688 reading");
    delay(2000);
    return;
  }

  // Collect data
  float temperature = bme.temperature;   // °C
  float humidity    = bme.humidity;      // %
  float pressure    = bme.pressure / 100.0; // hPa
  float gas_res     = bme.gas_resistance / 1000.0; // KΩ

  // Format data as CSV line
  String data = String(temperature, 2) + "," + 
                String(humidity, 2) + "," + 
                String(pressure, 2) + "," + 
                String(gas_res, 2) + "\n";

  // Send to Pixhawk
  pixhawkSerial.print(data);

  // Debug
  Serial.print("Sent to Pixhawk: ");
  Serial.print(data);

  delay(1000);  // 1 second interval
}
