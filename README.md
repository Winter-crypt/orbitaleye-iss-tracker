# OrbitalEye · ISS tracker for ESP32 CYD

![OrbitalEye running on ESP32 CYD](docs/orbitaleye-demo.jpeg)

Track the International Space Station on a 320 × 240 touchscreen. Follow its ground track on a world map, check the crew aboard the station and estimate when the ISS will pass near your location.

## 📷 Demo

![OrbitalEye demo](docs/orbitaleye-demo2.jpeg)

## Hardware

| Component | Specification |
| --- | --- |
| Board | ESP32-2432S028R (Cheap Yellow Display) |
| Screen | ILI9341 TFT, 320 × 240 |
| Touch | XPT2046 |
| Toolchain | PlatformIO, Arduino ESP32 |

The six tabs show the map, telemetry, geographic region, crew, system status and upcoming passes. For the original 128 × 64 OLED version, see [v1](https://github.com/Winter-crypt/orbitaleye-iss-tracker/tree/v1).

## Local pass estimates

Set `USER_LAT` and `USER_LON` in your private `src/secrets.h` in decimal degrees. The template uses Rome as an example. The device estimates nearby passes from the latest position, a simplified orbit and a distance threshold. These estimates do not account for sunlight, weather or the local horizon.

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
