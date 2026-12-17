# Тестер внутреннего сопротивления 18650

Wemos D1 mini (ESP8266): V0 без нагрузки → импульс через 2.7 Ом (MOSFET CEP703AL) → V1,
R = (V0 − V1) / I. Серия из 3 замеров, в ответ наименьший.
Схема и пайка: [docs/assembly.html](docs/assembly.html) — пошаговая интерактивная инструкция.
GitHub не показывает HTML как страницу: откройте файл, нажмите «Download raw file»
и откройте скачанный файл в браузере.

| Папка | Что |
|---|---|
| `battery_ir_tester/` | прошивка (`.ino` + `page.h`) |
| `web/index.html` | страница платы и приложения; `python3 make_page.py` → `page.h` |
| `android/` | приложение (Java без Gradle): `bash android/build.sh` |
| `case/` | задание на корпус и `check_overhangs.py` |
| `docs/` | инструкция по сборке и пайке |

## Прошивка
```bash
python3 make_page.py
arduino-cli compile --fqbn esp8266:esp8266:d1_mini battery_ir_tester
arduino-cli upload  --fqbn esp8266:esp8266:d1_mini -p /dev/ttyUSB0 battery_ir_tester
arduino-cli monitor -p /dev/ttyUSB0 --config baudrate=115200   # v, t, r, ?
```
Wi-Fi платы: «IR-Tester», пароль `18650test`, http://192.168.4.1

API (его ждёт `web/index.html`):
- `GET /api/state` → `{b,v,bat,busy,shots,n,code,v0,v1,i,r,rs[3],fs,calV,rLoad}`; `r`, `rs` в мОм,
  `b` — номер загрузки, `n` — номер теста, `bat` 0/1/2, `busy` — номер идущего замера.
- `POST /api/test` → состояние или `{wait:1}` (резистор остывает).
- `POST /api/cal?meas=4.12` (по мультиметру) или `?fs=6.49&calV=1&rLoad=2.75`, `?reset=1`.

Коды: 0 норма, 1 ниже 2.8 В, 2 выше 4.35 В, 3 нет просадки (нагрузка), 4 разброс > max(8 мОм, 15%) —
проверьте контакт, 5 банку сняли. Страницу без платы можно посмотреть: `web/index.html?demo`.

## Приложение
Само подключается к IR-Tester только для себя (WifiNetworkSpecifier), интернет телефона остаётся.
`bash android/build.sh && adb install -r android/build/ir-tester.apk`

`android/prebuilt/IR-tester.apk` — рабочая сборка от 14.12.2026, снятая с телефона (подписана
старым ключом «irtester», которого больше нет). Новая сборка подписывается другим ключом, поэтому
перед установкой старое приложение нужно удалить — журнал банок в нём при этом сотрётся.
