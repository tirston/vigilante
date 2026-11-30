# Gravar o ESP32 no Linux — passo a passo real

Registro da primeira gravação (30/11/2026, Fase 0), com os comandos usados e o que apareceu na tela. Serve de guia para regravar e de material para o diário e as publicações.

Computador: desktop com Ubuntu. Placa: ESP32 devkit 38 pinos, USB-C, conversor CP2102. Nada ligado nos pinos.

## 1. Instalar o PlatformIO

```bash
curl -fsSL -o get-platformio.py https://raw.githubusercontent.com/platformio/platformio-core-installer/master/get-platformio.py
python3 get-platformio.py
mkdir -p ~/.local/bin
ln -sf ~/.platformio/penv/bin/pio ~/.local/bin/pio
pio --version
```

Saída: `PlatformIO Core, version 6.2.0`

## 2. Clonar e compilar (sem a placa ligada)

```bash
git clone https://github.com/tirston/vigilante
cd vigilante/firmware/esp32
pio run
```

A primeira compilação baixa as ferramentas do ESP32 e leva uns 3 minutos. Compilou de primeira, sem mudar o código:

```
RAM:   [==        ]  15.4% (used 50556 bytes from 327680 bytes)
Flash: [========  ]  77.4% (used 1015019 bytes from 1310720 bytes)
======================== [SUCCESS] Took 198.69 seconds ========================
```

## 3. Permissão da porta USB

```bash
curl -fsSL https://raw.githubusercontent.com/platformio/platformio-core/develop/platformio/assets/system/99-platformio-udev.rules | sudo tee /etc/udev/rules.d/99-platformio-udev.rules > /dev/null
sudo udevadm control --reload-rules && sudo udevadm trigger
```

## 4. Achar a placa

```bash
ls /dev/ttyUSB*          # a placa aparece como /dev/ttyUSB0
sudo dmesg | tail -15    # mostra o que o Linux viu ao ligar o cabo
```

**Tropeço: cabo só de carga.** Com o primeiro cabo USB-C, o LED da placa acendia, mas o Linux não via nada: não surgia `/dev/ttyUSB0` nem linha nova no `dmesg`. Trocando o cabo:

```
usb 1-10: Product: CP2102 USB to UART Bridge Controller
usb 1-10: Manufacturer: Silicon Labs
cp210x 1-10:1.0: cp210x converter detected
usb 1-10: cp210x converter now attached to ttyUSB0
```

Dica: o `pio device list` mostra só portas seriais. As dezenas de `/dev/ttyS*` são portas internas do PC e não interessam.

## 5. Gravar

```bash
pio run -t upload
```

**Tropeço: gravação caindo.** Na velocidade original (460800) deu:

```
Connecting..........
A fatal error occurred: No more data to read from the serial port.
[FAILED]
```

Baixando `upload_speed` para 115200 no `platformio.ini`, gravou sem precisar apertar o botão BOOT:

```
Wrote 1026576 bytes (674912 compressed) at 0x00010000 in 60.5 seconds (135.8 kbit/s).
Hash of data verified.
========================= [SUCCESS] Took 77.62 seconds =========================
```

## 6. Conferir na serial

```bash
pio device monitor
```

Apertando o botão EN (reinicia a placa), apareceram algumas linhas `rst:ets Jul 29 2019` repetidas, que são reinícios enquanto o botão estava apertado, e depois:

```
entry 0x4008059c
Vigilante pronto. Wi-Fi "Vigilante" -> http://192.168.4.1
```

## 7. Abrir no celular

Wi-Fi **Vigilante** (senha `vigilante123`), manter conectado mesmo sem internet, desligar os dados móveis e abrir `http://192.168.4.1`.
