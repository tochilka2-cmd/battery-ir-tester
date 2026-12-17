// Тестер внутреннего сопротивления (DC) банок 18650 — Wemos D1 mini (ESP8266)
//
// Схема: + магнит -> 2.7 Ом (нагрузка) -> D MOSFET CEP703AL, S -> − магнит.
//        G <- 49.5 Ом <- пин D1; G–S 15.8 кОм (подтяжка вниз).
//        + магнит (тонкий провод) -> 329 кОм -> A0; − магнит (тонкий) -> G (GND).
// A0 у D1 mini уже имеет делитель 220k/100k, вместе с 329 кОм шкала ≈ 6.49 В.
//
// Замер: V0 без нагрузки -> импульс через нагрузку -> V1.
//        I = V1 / rLoad,  R = (V0 − V1) / I.  Калибровка calV сокращается.
// Серия из 3 замеров с паузой 700 мс, в ответ — наименьший (плохой контакт
// только прибавляет сопротивление). Разброс > max(8 мОм, 15%) -> code 4.
//
// Wi-Fi: точка доступа «IR-Tester», пароль 18650test, http://192.168.4.1
// Serial 115200: v — напряжение, t — тест, r — сброс настроек, ? — помощь.
//
// API (под web/index.html):
//   GET  /api/state -> {b,v,bat,busy,shots,n,code,v0,v1,i,r,rs[3],fs,calV,rLoad}
//        b — номер загрузки (случайный), n — номер теста, r и rs — в мОм,
//        bat: 0 нет банки, 1 стоит, ждём замера, 2 замерена; busy: 1..3 — идёт замер k
//   POST /api/test  -> состояние или {wait:1}, если резистор остывает
//   POST /api/cal?meas=4.12 | fs=6.49&calV=1&rLoad=2.75 | reset=1
// Коды: 0 норма, 1 ниже 2.8 В, 2 выше 4.35 В, 3 нет просадки (нагрузка),
//       4 разброс > max(8 мОм, 15%), 5 банку сняли во время серии.

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>
#include "page.h"

// ---------- пины и константы ----------
const uint8_t PIN_GATE = D1;
const char* AP_SSID = "IR-Tester";
const char* AP_PASS = "18650test";

const float FULL_SCALE_DEFAULT = 6.49f;  // В на 1023 отсчёта A0 (329k + 220k + 100k)
const float R_LOAD_DEFAULT = 2.75f;      // Ом: 2.7 Ом + провода

const float V_PRESENT = 2.0f;    // выше — банка стоит
const float V_ABSENT = 0.6f;     // ниже — банку сняли
const float V_MIN_OK = 2.8f;     // ниже — банка переразряжена (code 1)
const float V_MAX_OK = 4.35f;    // выше — что-то не так (code 2)
const uint32_t COOL_MS = 2500;   // минимум между сериями: резистор остывает
const float I_MIN = 0.3f;        // А: меньше — нагрузка не включилась

const uint16_t PULSE_SETTLE_MS = 30;   // ждём после включения нагрузки
const uint16_t SHOT_PAUSE_MS = 700;    // пауза между замерами серии
const uint8_t SHOTS = 3;
const uint8_t SAMPLES = 16;            // отсчётов A0 на одно напряжение

// ---------- настройки в EEPROM ----------
struct Settings {
  uint32_t magic;
  float calV;    // множитель напряжения
  float rLoad;   // Ом
  float fs;      // шкала A0, В на 1023 отсчёта
};
const uint32_t MAGIC = 0x49525432;  // "IRT2"
Settings cfg;

void loadSettings() {
  EEPROM.begin(64);
  EEPROM.get(0, cfg);
  if (cfg.magic != MAGIC || !(cfg.calV > 0.5f && cfg.calV < 1.5f) ||
      !(cfg.rLoad > 0.5f && cfg.rLoad < 20.0f) || !(cfg.fs > 2.0f && cfg.fs < 20.0f)) {
    cfg = {MAGIC, 1.0f, R_LOAD_DEFAULT, FULL_SCALE_DEFAULT};
  }
}

void saveSettings() {
  cfg.magic = MAGIC;
  EEPROM.put(0, cfg);
  EEPROM.commit();
}

// ---------- измерения ----------
ESP8266WebServer server(80);

float liveV = 0;           // живое напряжение, обновляется раз в 200 мс
uint32_t lastLive = 0;

enum Code : uint8_t {
  C_OK = 0,
  C_LOW_VOLTAGE = 1,  // ниже 2.8 В — тест не делаем
  C_HIGH_VOLTAGE = 2, // выше 4.35 В — резистор на A0 / калибровка
  C_NO_CURRENT = 3,   // просадки нет — нагрузка не включилась
  C_BAD_CONTACT = 4,  // большой разброс — проверьте контакт
  C_REMOVED = 5       // банку сняли во время серии
};

struct Result {
  uint8_t code = C_OK;
  float v0 = 0, v1 = 0, i = 0, r = 0;   // r в мОм
  float rs[SHOTS] = {0, 0, 0};          // мОм
} last;

uint32_t bootId = 0;        // меняется при каждой загрузке: страница отличает новые тесты
uint32_t nTests = 0;        // номер последнего теста
uint8_t busy = 0;           // 0 или номер идущего замера 1..3
uint8_t bat = 0;            // 0 нет банки, 1 стоит и ждёт замера, 2 замерена
uint32_t presentSince = 0;
uint32_t lastSeriesEnd = 0;

float readVolts() {
  uint32_t sum = 0;
  for (uint8_t k = 0; k < SAMPLES; k++) {
    sum += analogRead(A0);
    delayMicroseconds(150);
  }
  return (sum / (float)SAMPLES) * cfg.fs / 1023.0f * cfg.calV;
}

void loadOn() { digitalWrite(PIN_GATE, HIGH); }
void loadOff() { digitalWrite(PIN_GATE, LOW); }

// Отвечать телефону, пока идёт серия (иначе страница «висит»)
void waitServing(uint32_t ms) {
  uint32_t t0 = millis();
  while (millis() - t0 < ms) {
    server.handleClient();
    yield();
  }
}

// Один замер; false — банку сняли или нет просадки (code в c)
bool oneShot(float& v0, float& v1, float& rOhm, uint8_t& c) {
  v0 = readVolts();
  if (v0 < V_PRESENT) { c = C_REMOVED; return false; }
  loadOn();
  delay(PULSE_SETTLE_MS);
  v1 = readVolts();
  loadOff();
  float i = v1 / cfg.rLoad;
  if (i < I_MIN || v0 - v1 <= 0.0005f) { c = C_NO_CURRENT; return false; }
  rOhm = (v0 - v1) / i;
  c = C_OK;
  return true;
}

void runSeries() {
  Result res;
  float v = readVolts();
  if (v < V_PRESENT) return;              // банки нет — нечего мерить
  if (v < V_MIN_OK) { res.code = C_LOW_VOLTAGE; res.v0 = v; }
  else if (v > V_MAX_OK) { res.code = C_HIGH_VOLTAGE; res.v0 = v; }
  else {
    int best = -1;
    uint8_t got = 0;
    for (uint8_t k = 0; k < SHOTS; k++) {
      busy = k + 1;
      float a, b, r; uint8_t c;
      if (!oneShot(a, b, r, c)) { res.code = c; break; }
      res.rs[k] = r * 1000.0f;
      got = k + 1;
      if (best < 0 || res.rs[k] < res.rs[best]) {
        best = k; res.v0 = a; res.v1 = b; res.i = b / cfg.rLoad; res.r = res.rs[k];
      }
      Serial.printf("  замер %u: V0 %.3f  V1 %.3f  R %.1f мОм\n", k + 1, a, b, r * 1000);
      if (k + 1 < SHOTS) waitServing(SHOT_PAUSE_MS);
    }
    if (got == SHOTS) {
      float mn = res.rs[0], mx = res.rs[0];
      for (uint8_t k = 1; k < SHOTS; k++) { mn = min(mn, res.rs[k]); mx = max(mx, res.rs[k]); }
      res.code = (mx - mn > max(8.0f, 0.15f * mn)) ? C_BAD_CONTACT : C_OK;
    }
  }
  busy = 0;
  last = res;
  nTests++;
  bat = 2;
  lastSeriesEnd = millis();
  Serial.printf("Тест #%lu: code %u  V0 %.3f  V1 %.3f  I %.2f А  R %.1f мОм  (%.1f / %.1f / %.1f)\n",
                (unsigned long)nTests, last.code, last.v0, last.v1, last.i, last.r,
                last.rs[0], last.rs[1], last.rs[2]);
}

// ---------- веб ----------
void enableCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Cache-Control", "no-store");
}

void handlePage() {
  // Кусками по 1 КБ: send_P целиком обрывался на ~2 КБ (бесконечная загрузка)
  const size_t len = strlen_P(PAGE_HTML);
  server.setContentLength(len);
  server.send(200, "text/html; charset=utf-8", "");
  char buf[1024];
  for (size_t pos = 0; pos < len; pos += sizeof(buf)) {
    size_t n = min(sizeof(buf), len - pos);
    memcpy_P(buf, PAGE_HTML + pos, n);
    server.sendContent(buf, n);
    yield();
  }
}

String stateJson() {
  char b[480];
  snprintf(b, sizeof(b),
           "{\"b\":%lu,\"v\":%.3f,\"bat\":%u,\"busy\":%u,\"shots\":%u,\"n\":%lu,\"code\":%u,"
           "\"v0\":%.4f,\"v1\":%.4f,\"i\":%.3f,\"r\":%.2f,\"rs\":[%.2f,%.2f,%.2f],"
           "\"fs\":%.3f,\"calV\":%.4f,\"rLoad\":%.4f}",
           (unsigned long)bootId, liveV, bat, busy, SHOTS, (unsigned long)nTests, last.code,
           last.v0, last.v1, last.i, last.r, last.rs[0], last.rs[1], last.rs[2],
           cfg.fs, cfg.calV, cfg.rLoad);
  return String(b);
}

void handleState() {
  enableCORS();
  server.send(200, "application/json", stateJson());
}

void handleTest() {
  enableCORS();
  if (busy) { server.send(200, "application/json", "{\"busy\":1}"); return; }
  if (lastSeriesEnd && millis() - lastSeriesEnd < COOL_MS) {
    server.send(200, "application/json", "{\"wait\":1}");
    return;
  }
  // Отвечаем сразу, а серию запускаем из loop(): страница следит за busy
  bat = 1;
  presentSince = millis() - 1000;
  server.send(200, "application/json", stateJson());
}

void handleCal() {
  enableCORS();
  if (server.hasArg("reset")) cfg = {MAGIC, 1.0f, R_LOAD_DEFAULT, FULL_SCALE_DEFAULT};
  if (server.hasArg("fs")) {
    float x = server.arg("fs").toFloat();
    if (x > 2.0f && x < 20.0f) cfg.fs = x;
  }
  if (server.hasArg("calV")) {
    float x = server.arg("calV").toFloat();
    if (x > 0.5f && x < 1.5f) cfg.calV = x;
  }
  if (server.hasArg("rLoad")) {
    float x = server.arg("rLoad").toFloat();
    if (x > 0.5f && x < 20.0f) cfg.rLoad = x;
  }
  if (server.hasArg("meas")) {   // подогнать по мультиметру
    float want = server.arg("meas").toFloat();
    float cur = readVolts();
    if (want > 2.0f && want < 4.5f && cur > 1.0f) {
      float k = cfg.calV * want / cur;
      if (k > 0.5f && k < 1.5f) cfg.calV = k;
    }
  }
  saveSettings();
  liveV = readVolts();
  server.send(200, "application/json", stateJson());
}

void handleOptions() {
  enableCORS();
  server.send(204);
}

// ---------- Serial ----------
void handleSerial() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'v': Serial.printf("V = %.3f В (fs %.3f, calV %.4f, rLoad %.3f Ом)\n",
                            readVolts(), cfg.fs, cfg.calV, cfg.rLoad); break;
    case 't': runSeries(); break;
    case 'r': cfg = {MAGIC, 1.0f, R_LOAD_DEFAULT, FULL_SCALE_DEFAULT}; saveSettings();
              Serial.println("Настройки сброшены"); break;
    case '?': Serial.println("v — напряжение, t — тест, r — сброс настроек"); break;
  }
}

void setup() {
  pinMode(PIN_GATE, OUTPUT);
  loadOff();
  Serial.begin(115200);
  delay(50);
  loadSettings();
  bootId = ESP.random() & 0x7fffffff;

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  server.on("/", HTTP_GET, handlePage);
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/test", HTTP_POST, handleTest);
  server.on("/api/test", HTTP_GET, handleTest);
  server.on("/api/cal", HTTP_POST, handleCal);
  server.on("/api/state", HTTP_OPTIONS, handleOptions);
  server.on("/api/test", HTTP_OPTIONS, handleOptions);
  server.on("/api/cal", HTTP_OPTIONS, handleOptions);
  server.onNotFound([]() { enableCORS(); server.send(404, "text/plain", "not found"); });
  server.begin();

  Serial.println();
  Serial.printf("IR-Tester готов: Wi-Fi %s / %s, http://%s\n", AP_SSID, AP_PASS,
                WiFi.softAPIP().toString().c_str());
  Serial.println("v — напряжение, t — тест, r — сброс настроек");
}

void loop() {
  server.handleClient();
  handleSerial();

  uint32_t now = millis();
  if (now - lastLive < 200) return;   // живой замер A0 не чаще раза в 200 мс
  lastLive = now;
  liveV = readVolts();

  if (liveV > V_PRESENT) {
    if (bat == 0) { bat = 1; presentSince = now; }
    // банка стоит устойчиво 1 с (и резистор остыл) — серия
    if (bat == 1 && now - presentSince >= 1000 &&
        (!lastSeriesEnd || now - lastSeriesEnd >= COOL_MS)) {
      runSeries();
    }
  } else if (liveV < V_ABSENT) {
    bat = 0;   // банку сняли — ждём следующую
  }
}
