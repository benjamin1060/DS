#include <WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "sufjan stevens";
const char* password = "sufjanstevens";

WiFiUDP udp;

IPAddress slaveIP;
unsigned int localPort = 4210;

#define L1 2
#define L3 4
#define L4 5
#define L7 18

char incomingPacket[255];

void setup() {
    Serial.begin(115200);

    pinMode(L1, OUTPUT);
    pinMode(L3, OUTPUT);
    pinMode(L4, OUTPUT);
    pinMode(L7, OUTPUT);

    digitalWrite(L1, HIGH);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }

    udp.begin(localPort);

    Serial.println("MASTER READY");
    Serial.println(WiFi.localIP());
}

void loop() {

    int packetSize = udp.parsePacket();

    if (packetSize) {

        int len = udp.read(incomingPacket, 255);

        if (len > 0) {
            incomingPacket[len] = 0;
        }

        String msg = String(incomingPacket);

        slaveIP = udp.remoteIP();

        if (msg == "REQUEST") {

            digitalWrite(L3, HIGH);
            delay(2000);
            digitalWrite(L3, LOW);

            digitalWrite(L4, HIGH);

            udp.beginPacket(slaveIP, 4210);
            udp.print("RESPONSE");
            udp.endPacket();

            delay(3000);

            digitalWrite(L4, LOW);
        }

        if (msg == "ACK") {

            digitalWrite(L7, HIGH);

            udp.beginPacket(slaveIP, 4210);
            udp.print("ACK_OK");
            udp.endPacket();

            Serial.println("HANDSHAKE DONE");
        }
    }
}