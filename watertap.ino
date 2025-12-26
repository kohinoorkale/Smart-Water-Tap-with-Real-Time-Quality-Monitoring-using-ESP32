#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
bool isConnected = false;

const int TDS_PIN = 34;        // Define TDS analog input pin (ADC1 pin on ESP32)
const int TURBIDITY_PIN = 35;  // Define Turbidity analog input pin (ADC1 pin on ESP32)

void setup() {
  pinMode(2, OUTPUT);
  pinMode(23, OUTPUT);
  Serial.begin(115200);
  SerialBT.begin("ESP32_BT_Device");
  pinMode(LED_BUILTIN, OUTPUT); // Set LED pin as output
  digitalWrite(LED_BUILTIN, LOW); // Turn off LED initially
  Serial.println("🔄 Waiting for Bluetooth connection...");
}

void loop() {
  if (SerialBT.hasClient()) {
    if (!isConnected) {
      isConnected = true;
      Serial.println("✅ Bluetooth Connected!");
    }
  } else {
    if (isConnected) {
      isConnected = false;
      Serial.println("❌ Bluetooth Disconnected!");
      digitalWrite(LED_BUILTIN, LOW); // Optionally turn off LED when disconnected
    }
  }

  while (SerialBT.available()) {
    char c = SerialBT.read();
    Serial.print(c);  // Print each character immediately

    // Check for 'n' command
    if (c == 'n' || c == 'N') {
      digitalWrite(2, HIGH);
      digitalWrite(23, HIGH);
      Serial.println("💡 LED ON");
    }
    if (c == 'f' || c == 'F') {
      digitalWrite(2, LOW);
      digitalWrite(23, LOW);
      Serial.println("🌑 LED OFF");
    }
  }

  // 🔍 Read TDS value and print it to Serial
  int tdsValue = analogRead(TDS_PIN);
  Serial.print("📈 TDS Analog Reading: ");
  Serial.println(tdsValue);

  // 🌫️ Read Turbidity value and print it to Serial
  int turbidityValue = analogRead(TURBIDITY_PIN);
  Serial.print("🌫️ Turbidity Analog Reading: ");
  Serial.println(turbidityValue);

  delay(1000); // Read once per second
}
