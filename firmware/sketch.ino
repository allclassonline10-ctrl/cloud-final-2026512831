
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

#include "mbedtls/md.h"
#include "mbedtls/base64.h"

// ==================================================
// 1. WIFI CONFIGURATION
// ==================================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// ==================================================
// 2. AZURE IOT HUB CONFIGURATION
// ==================================================

const char* IOT_HUB_HOST = "nazmul-iot87.azure-devices.net";
const char* DEVICE_ID = "s02-2026512831";

// Put your NEW regenerated Primary Key here.
const char* DEVICE_KEY = "PASTE_ACTIVE_IOT_HUB_DEVICE_PRIMARY_KEY_HERE";

const char* SCENARIO = "S02";

// ==================================================
// 3. SENSOR CONFIGURATION
// ==================================================

#define DHTPIN 21
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const unsigned long SEND_INTERVAL_MS = 45000;
const unsigned long SAS_TTL_SECONDS = 3600;
const unsigned long RECONNECT_INTERVAL_MS = 5000;

// ==================================================
// 4. DIGICERT GLOBAL ROOT G2
// ==================================================

static const char ROOT_CA[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
)EOF";

// ==================================================
// 5. MQTT VARIABLES
// ==================================================

WiFiClientSecure net;
PubSubClient mqtt(net);

char mqttUsername[200];
char telemetryTopic[250];
char sasToken[400];

unsigned long sasExpiry = 0;
unsigned long lastSendMs = 0;
unsigned long lastReconnectMs = 0;
unsigned long messageCount = 0;

bool firstReadingPending = true;

// ==================================================
// 6. URL ENCODING
// ==================================================

void urlEncode(
    const char* input,
    char* output,
    size_t outputSize
) {
    static const char hex[] = "0123456789ABCDEF";

    size_t j = 0;

    for (size_t i = 0; input[i] != '\0'; i++) {

        unsigned char c = (unsigned char)input[i];

        bool safe =
            (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') ||
            c == '-' || c == '_' ||
            c == '.' || c == '~';

        size_t required = safe ? 1 : 3;

        if (j + required >= outputSize) {
            output[0] = '\0';
            return;
        }

        if (safe) {
            output[j++] = (char)c;
        } else {
            output[j++] = '%';
            output[j++] = hex[c >> 4];
            output[j++] = hex[c & 0x0F];
        }
    }

    output[j] = '\0';
}

// ==================================================
// 7. SAS TOKEN GENERATION
// ==================================================

bool generateSasToken(
    const char* host,
    const char* deviceId,
    const char* base64Key,
    unsigned long expiry,
    char* output,
    size_t outputSize
) {
    char resourceUri[160];

    snprintf(
        resourceUri,
        sizeof(resourceUri),
        "%s/devices/%s",
        host,
        deviceId
    );

    char encodedUri[256];

    urlEncode(
        resourceUri,
        encodedUri,
        sizeof(encodedUri)
    );

    if (encodedUri[0] == '\0') return false;

    char stringToSign[300];

    snprintf(
        stringToSign,
        sizeof(stringToSign),
        "%s\n%lu",
        encodedUri,
        expiry
    );

    unsigned char key[64];
    size_t keyLen = 0;

    int result = mbedtls_base64_decode(
        key,
        sizeof(key),
        &keyLen,
        (const unsigned char*)base64Key,
        strlen(base64Key)
    );

    if (result != 0 || keyLen == 0) {
        Serial.println("SAS key decoding failed.");
        return false;
    }

    unsigned char hmac[32];

    const mbedtls_md_info_t* md =
        mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    if (md == NULL) return false;

    if (mbedtls_md_hmac(
        md,
        key,
        keyLen,
        (const unsigned char*)stringToSign,
        strlen(stringToSign),
        hmac
    ) != 0) {
        return false;
    }

    unsigned char signature[64];
    size_t signatureLength = 0;

    if (mbedtls_base64_encode(
        signature,
        sizeof(signature),
        &signatureLength,
        hmac,
        sizeof(hmac)
    ) != 0) {
        return false;
    }

    signature[signatureLength] = '\0';

    char encodedSignature[150];

    urlEncode(
        (const char*)signature,
        encodedSignature,
        sizeof(encodedSignature)
    );

    int n = snprintf(
        output,
        outputSize,
        "SharedAccessSignature sr=%s&sig=%s&se=%lu",
        encodedUri,
        encodedSignature,
        expiry
    );

    return n > 0 && (size_t)n < outputSize;
}

// ==================================================
// 8. WIFI CONNECTION
// ==================================================

bool connectWiFi() {

    Serial.println("\nConnecting to Wi-Fi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long start = millis();

    while (
        WiFi.status() != WL_CONNECTED &&
        millis() - start < 20000
    ) {
        delay(500);
        Serial.print(".");
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nWi-Fi connection failed.");
        return false;
    }

    Serial.println("\nWi-Fi connected.");
    Serial.println(WiFi.localIP());

    return true;
}

// ==================================================
// 9. TIME SYNCHRONIZATION
// ==================================================

bool syncTime() {

    configTime(
        0,
        0,
        "pool.ntp.org",
        "time.google.com"
    );

    Serial.print("Synchronizing time");

    unsigned long start = millis();

    time_t now = time(nullptr);

    while (
        now < 1700000000 &&
        millis() - start < 30000
    ) {
        delay(500);
        Serial.print(".");
        now = time(nullptr);
    }

    if (now < 1700000000) {
        Serial.println("\nTime synchronization failed.");
        return false;
    }

    Serial.println("\nTime synchronized.");

    return true;
}

// ==================================================
// 10. AZURE MQTT CONNECTION
// ==================================================

bool connectIoTHub() {

    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    time_t now = time(nullptr);

    if (now < 1700000000) {
        Serial.println("Invalid system time.");
        return false;
    }

    sasExpiry =
        (unsigned long)now +
        SAS_TTL_SECONDS;

    if (!generateSasToken(
        IOT_HUB_HOST,
        DEVICE_ID,
        DEVICE_KEY,
        sasExpiry,
        sasToken,
        sizeof(sasToken)
    )) {
        Serial.println("SAS generation failed.");
        return false;
    }

    Serial.println("Connecting to Azure IoT Hub...");

    net.stop();

    if (mqtt.connect(
        DEVICE_ID,
        mqttUsername,
        sasToken
    )) {

        Serial.println("Azure IoT Hub connected!");

        firstReadingPending = true;

        return true;
    }

    Serial.printf(
        "MQTT connection failed. State: %d\n",
        mqtt.state()
    );

    char errorBuffer[150] = {0};

    int tlsError = net.lastError(
        errorBuffer,
        sizeof(errorBuffer)
    );

    Serial.printf(
        "TLS Error Code: %d\n",
        tlsError
    );

    Serial.printf(
        "TLS Error Details: %s\n",
        errorBuffer
    );

    return false;
}

// ==================================================
// 11. SEND TELEMETRY
// ==================================================

void sendTelemetry() {

    if (!mqtt.connected()) return;

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
        Serial.println("DHT22 sensor read failed.");
        return;
    }

    messageCount++;

    char payload[300];

    int n = snprintf(
        payload,
        sizeof(payload),
        "{\"deviceId\":\"%s\","
        "\"scenario\":\"%s\","
        "\"temperature\":%.1f,"
        "\"humidity\":%.1f,"
        "\"msgCount\":%lu,"
        "\"timestamp\":%lu}",
        DEVICE_ID,
        SCENARIO,
        temperature,
        humidity,
        messageCount,
        (unsigned long)time(nullptr)
    );

    if (n <= 0 || (size_t)n >= sizeof(payload)) {
        Serial.println("Payload creation failed.");
        return;
    }

    bool success = mqtt.publish(
        telemetryTopic,
        payload
    );

    Serial.printf(
        "[%s] %s\n",
        success ? "SENT" : "FAILED",
        payload
    );
}

// ==================================================
// 12. SETUP
// ==================================================

void setup() {

    Serial.begin(115200);
    delay(1000);

    Serial.println("\n================================");
    Serial.println("SenseCloud - S02 Oyster Mushroom Farm");
    Serial.println("ESP32-S3 -> Azure IoT Hub");
    Serial.println("================================");

    dht.begin();

    if (!connectWiFi()) {
        Serial.println("Wi-Fi unavailable. Restarting.");
        delay(3000);
        ESP.restart();
    }

    if (!syncTime()) {
        Serial.println("Time unavailable. Restarting.");
        delay(3000);
        ESP.restart();
    }

    snprintf(
        mqttUsername,
        sizeof(mqttUsername),
        "%s/%s/?api-version=2021-04-12",
        IOT_HUB_HOST,
        DEVICE_ID
    );

    snprintf(
        telemetryTopic,
        sizeof(telemetryTopic),
        "devices/%s/messages/events/"
        "$.ct=application%%2Fjson&$.ce=utf-8",
        DEVICE_ID
    );

    net.setCACert(ROOT_CA);
    net.setHandshakeTimeout(30);

    mqtt.setServer(IOT_HUB_HOST, 8883);
    mqtt.setBufferSize(1024);
    mqtt.setKeepAlive(60);
    mqtt.setSocketTimeout(30);

    Serial.println("TLS certificate loaded.");
    Serial.println("MQTT configuration completed.");
    Serial.println("S02 Firmware initialized.");

    lastReconnectMs = millis() - RECONNECT_INTERVAL_MS;
}

// ==================================================
// 13. MAIN LOOP
// ==================================================

void loop() {

    // Maintain Wi-Fi connection

    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("Wi-Fi disconnected.");

        mqtt.disconnect();

        if (!connectWiFi()) {
            delay(2000);
            return;
        }

        if (!syncTime()) {
            delay(2000);
            return;
        }

        lastReconnectMs = 0;
    }

    // SAS token renewal

    if (
        mqtt.connected() &&
        (unsigned long)time(nullptr) >= sasExpiry - 300
    ) {
        Serial.println("SAS token renewal required.");

        mqtt.disconnect();

        lastReconnectMs = 0;
    }

    // MQTT reconnect only when disconnected

    if (!mqtt.connected()) {

        if (
            millis() - lastReconnectMs >=
            RECONNECT_INTERVAL_MS
        ) {
            lastReconnectMs = millis();

            connectIoTHub();
        }

        return;
    }

    // Maintain MQTT connection.
    // Do not treat mqtt.loop() return value alone
    // as proof of disconnection.

    mqtt.loop();

    // Check actual connection state

    if (!mqtt.connected()) {

        Serial.println("MQTT connection lost.");

        mqtt.disconnect();

        lastReconnectMs = 0;

        return;
    }

    // Send first reading after connection,
    // then every 45 seconds.

    unsigned long now = millis();

    if (
        firstReadingPending ||
        now - lastSendMs >= SEND_INTERVAL_MS
    ) {

        sendTelemetry();

        lastSendMs = now;
        firstReadingPending = false;
    }
}