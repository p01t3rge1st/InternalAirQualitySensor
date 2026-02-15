# ESP32 Air Quality Monitor

Projekt PlatformIO dla ESP32 z czujnikami powietrza podłączonymi przez I2C.

## Czujniki
- SSD1309 OLED Display (128x64)
- SGP30 (VOC i eCO2)
- SCD30 (CO2)
- HW-611 (SHT31 - temperatura i wilgotność)

## Wymagania
- ESP32 z USB-C
- PlatformIO (zainstalowane w venv)

## Budowanie i wgrywanie
1. Aktywuj venv: `source venv/bin/activate`
2. Build: `pio run`
3. Upload: `pio run --target upload`

## Wyświetlanie danych
Dane są wyświetlane na OLED co 2 sekundy:
- Temperatura (°C)
- Wilgotność (%)
- TVOC (ppb)
- eCO2 (ppm)
- CO2 (ppm)

Dane również wysyłane przez Serial.

## Następne kroki
- Dodać WiFi
- Wysyłać dane do Linuxa w sieci (MQTT/HTTP)