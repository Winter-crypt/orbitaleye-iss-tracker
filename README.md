# OrbitalEye · ISS tracker for ESP32 OLED

![OrbitalEye](assets/banner.png)

Follow the ISS on a rotating globe, view its coordinates and see who's aboard. This branch supports the original ESP32 DevKit with an SSD1306 OLED. For the touchscreen version, see [main](https://github.com/Winter-crypt/orbitaleye-iss-tracker).

## Hardware and controls

Connect a 128 × 64 SSD1306 display at I²C address `0x3C` with SDA on GPIO 21 and SCL on GPIO 19. Send `n` or `b` in the serial monitor to move between screens.

## Build and flash

1. Install [PlatformIO](https://platformio.org/install) and open this branch as a project.
2. Copy `src/secrets.example.h` to `src/secrets.h`. Set the Wi-Fi network and password in the local copy.
3. Connect the ESP32 via USB and run the following commands from the project directory.

```sh
pio run
pio run --target upload
pio device monitor --baud 115200
```

Keep `src/secrets.h` and compiled binaries private. Firmware contains the Wi-Fi credentials. Before sharing changes, run `git check-ignore src/secrets.h` and review `git diff --cached`.

## Data and privacy

- [Where the ISS at?](https://docs.wheretheiss.at/w/developer) provides the ISS position and timestamp for satellite 25544.
- [People in Space](https://github.com/corquaid/international-space-station-APIs) supplies crew names. The display selects people aboard the ISS, up to ten entries.
- The ESP32 synchronizes its clock with SNTP before checking HTTPS certificates against the ESP-IDF trust bundle. If telemetry is missing, check Wi-Fi, access to the time servers and the firmware's CA bundle. Redirects and invalid certificates are rejected.
- The device contacts external services, which can see its public IP. The requests contain no Wi-Fi credentials or observer coordinates. No API key is required.

## License

[MIT](LICENSE)
