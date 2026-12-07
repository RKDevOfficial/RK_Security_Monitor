#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "dashboard.h"

// Change this demonstration password before regular use.
const char* ssid = "RK_Security";
const char* password = "ESP32Test123";
WebServer server(80);
const uint32_t SCAN_INTERVAL = 30000;
const int MAX_RESULTS = 60;
String results = "[]";
int detected = 0, shown = 0;
bool scanning = false, hasScan = false, scanFailed = false;
uint32_t lastFinish = 0;

String quoteJSON(const String& s) {
    String out = "\"";
    for (size_t i = 0; i < s.length(); ++i) {
        unsigned char c = s[i];
        if (c == '"' || c == '\\') { out += '\\'; out += (char)c; }
        else if (c < 32) { char b[7]; snprintf(b, sizeof(b), "\\u%04x", (unsigned)c); out += b; }
        else { out += (char)c; }
    }
    out += '"';
    return out;
}
const char* security(wifi_auth_mode_t mode) {
    switch (mode) {
        case WIFI_AUTH_OPEN: return "Open";
        case WIFI_AUTH_WEP: return "WEP";
        case WIFI_AUTH_WPA_PSK: return "WPA";
        case WIFI_AUTH_WPA2_PSK: return "WPA2";
        case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/WPA2";
        case WIFI_AUTH_WPA3_PSK: return "WPA3";
        case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/WPA3";
        default: return "Other";
    }
}
const char* risk(wifi_auth_mode_t mode) {
    switch (mode) {
        case WIFI_AUTH_OPEN: case WIFI_AUTH_WEP: return "high";
        case WIFI_AUTH_WPA_PSK: case WIFI_AUTH_WPA_WPA2_PSK: return "legacy";
        case WIFI_AUTH_WPA2_PSK: case WIFI_AUTH_WPA3_PSK: case WIFI_AUTH_WPA2_WPA3_PSK: return "modern";
        default: return "review";
    }
}
void finishScan(int n) {
    if (n < 0) {
        scanFailed = true;
        Serial.println("Scan failed; keeping previous results.");
    } else {
        String next = "[";
        next.reserve(14000);
        int count = min(n, MAX_RESULTS);
        for (int i = 0; i < count; ++i) {
            if (i) next += ',';
            wifi_auth_mode_t mode = WiFi.encryptionType(i);
            next += "{\"ssid\":"; next += quoteJSON(WiFi.SSID(i));
            next += ",\"bssid\":"; next += quoteJSON(WiFi.BSSIDstr(i));
            next += ",\"rssi\":"; next += String(WiFi.RSSI(i));
            next += ",\"channel\":"; next += String(WiFi.channel(i));
            next += ",\"security\":"; next += quoteJSON(security(mode));
            next += ",\"risk\":"; next += quoteJSON(risk(mode));
            next += '}';
        }
        next += ']';
        results = next;
        detected = n; shown = count;
        hasScan = true; scanFailed = false;
        Serial.printf("Scan complete: %d networks (%d displayed)\n", detected, shown);
    }
    WiFi.scanDelete();
    scanning = false;
    lastFinish = millis();
}
void startScan() {
    if (scanning) return;
    scanFailed = false;
    // Asynchronous, include hidden networks, passive listening.
    int n = WiFi.scanNetworks(true, true, true, 300);
    if (n == WIFI_SCAN_RUNNING) scanning = true;
    else finishScan(n);
}
void statusAPI() {
    String json;
    json.reserve(results.length() + 256);
    json = "{\"networks\":"; json += results;
    json += ",\"detected\":"; json += detected;
    json += ",\"shown\":"; json += shown;
    json += ",\"devices\":"; json += String(WiFi.softAPgetStationNum());
    json += ",\"scanning\":"; json += scanning ? "true" : "false";
    json += ",\"hasScan\":"; json += hasScan ? "true" : "false";
    json += ",\"failed\":"; json += scanFailed ? "true" : "false";
    json += '}';
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "application/json", json);
}
void setup() {
    Serial.begin(115200);
    WiFi.mode(WIFI_AP_STA);
    WiFi.disconnect(false, false);
    if (!WiFi.softAP(ssid, password)) { Serial.println("Access point startup failed"); return; }
    server.on("/", HTTP_GET, [](){ server.send_P(200, "text/html; charset=utf-8", DASHBOARD); });
    server.on("/api/networks", HTTP_GET, statusAPI);
    server.on("/api/scan", HTTP_POST, [](){
        if (!scanning && (uint32_t)(millis() - lastFinish) >= 5000) startScan();
        server.send(202, "application/json", "{\"ok\":true}");
    });
    server.begin();
    Serial.println("RK SECURITY MONITOR");
    Serial.println(WiFi.softAPIP());
    startScan();
}
void loop() {
    server.handleClient();
    if (scanning) {
        int n = WiFi.scanComplete();
        if (n != WIFI_SCAN_RUNNING) finishScan(n);
    } else if ((uint32_t)(millis() - lastFinish) >= SCAN_INTERVAL) startScan();
    delay(2);
}
