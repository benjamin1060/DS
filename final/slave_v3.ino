#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "sufjan stevens";
const char* password = "sufjanstevens";

WiFiUDP udp;

IPAddress masterIP(10, 231, 8, 37);
unsigned int localPort = 4210;

#define L2 2
#define L5 5
#define L6 18

char incomingPacket[255];

void setup() {

    Serial.begin(115200);

    pinMode(L2, OUTPUT);
    pinMode(L5, OUTPUT);
    pinMode(L6, OUTPUT);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }

    udp.begin(localPort);

    delay(3000);

    digitalWrite(L2, HIGH);

    delay(2000);

    udp.beginPacket(masterIP, 4210);
    udp.print("REQUEST");
    udp.endPacket();

    Serial.println("REQUEST SENT");
}

void loop() {

    int packetSize = udp.parsePacket();

    if (packetSize) {

        int len = udp.read(incomingPacket, 255);

        if (len > 0) {
            incomingPacket[len] = 0;
        }

        String msg = String(incomingPacket);

        if (msg == "RESPONSE") {

            digitalWrite(L5, HIGH);

            delay(3000);

            digitalWrite(L5, LOW);

            digitalWrite(L6, HIGH);

            udp.beginPacket(masterIP, 4210);
            udp.print("ACK");
            udp.endPacket();

            Serial.println("ACK SENT");
        }
    }
}