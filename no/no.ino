#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BluetoothSerial.h>

Adafruit_SSD1306 display(128, 64, &Wire, 16);
BluetoothSerial SerialBT;

String ultimo_botao = "---";
unsigned long ultimo_bt = 0;
String bt_buffer = "";

void setup() {
    Serial.begin(115200);

    SerialBT.begin("Heltec_Controle");
    Serial.println("Bluetooth pronto!");

    Wire.begin(4, 15);
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Aguardando BT...");
    display.display();
}

void checar_bt() {
    while (SerialBT.available()) {
        char c = SerialBT.read();
        if (c == '\n') {
            bt_buffer.trim();
            if (bt_buffer.length() > 0) {
                ultimo_botao = bt_buffer;
                ultimo_bt = millis();
                Serial.println("Botao: " + bt_buffer);
            }
            bt_buffer = "";
        } else {
            bt_buffer += c;
        }
    }
}

void atualiza_display() {
    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Botao pressionado:");

    display.setTextSize(3);
    display.setCursor(0, 20);
    display.println(ultimo_botao);

    display.display();
}

void loop() {
    checar_bt();

    if (millis() - ultimo_bt > 2000)
        ultimo_botao = "---";

    static unsigned long ultimo_display = 0;
    if (millis() - ultimo_display > 100) {
        atualiza_display();
        ultimo_display = millis();
    }
}
