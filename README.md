# Arcarini

Shell de console em C++20 e SDL2. A tela lógica é 1280×720 e escala com vizinho mais próximo. No Mac a janela é redimensionável. No Orange Pi o processo sobe em tela cheia dentro do `cage`.

## macOS

```sh
brew install cmake pkgconf sdl2 sdl2_image sdl2_ttf sdl2_mixer
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/arcarini --mock-system
```

`--mock-system` simula Bluetooth, Wi-Fi, volume e energia. Sem a flag, no Linux o shell fala com `bluetoothctl`, `nmcli`, `wpctl`/`amixer` e `systemctl`.

```sh
./build/arcarini --mock-system --screenshot /tmp/arcarini-home.bmp --screen home
```

Telas do screenshot: `home`, `settings`, `wifi`, `volume`, `system`.

## Linux desktop

```sh
sudo apt install build-essential cmake pkg-config \
  libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/arcarini --mock-system
```

Para usar o hardware de verdade, rode sem `--mock-system`. O usuário precisa dos grupos `input`, `bluetooth` e `netdev`.

## Controles

Setas ou WASD, Enter ou Z confirmam, Esc ou X voltam, Tab abre opções. No controle: A confirma, B volta, Start abre opções, Y busca, ombros trocam a aba. Segurar Select+Start, ou o botão Guide, por 1,5 s encerra o jogo e devolve o menu. No modo dev, Esc também encerra o jogo.

## Biblioteca

Cada jogo é uma pasta em `games/<id>/` com `game.json` e `cover.png`.

```json
{
  "id": "exemplo",
  "title": "Exemplo",
  "runtime": "web",
  "entry": ".",
  "args": [],
  "workingDir": "",
  "env": {}
}
```

`runtime` é `web`, `native` ou `command`. `entry` é a pasta estática, a URL, o binário ou o comando. Ragdoll Sports, Asterlite, Luchada e Fuzuê apontam para os jogos publicados. `signal` é um binário nativo gerado pelo CMake em `games/signal/signal`.

`config.json` escolhe o navegador. Com `command` vazio, o shell procura `cog` e depois Chromium. `{url}` vira o endereço local. `launchMode` `inprocess` esconde o shell e espera o jogo. `handoff` encerra o shell com código 42 e deixa o script de sessão no lugar.

## Orange Pi Zero 2W

Debian ou Armbian ARM64, usuário `arcarini` no tty1, sem desktop.

```sh
sudo ./deploy/install-deps.sh
sudo reboot
```

O script instala SDL2, BlueZ, NetworkManager, `cage` e `cog` (ou Chromium), compila em Release, copia a config de `deploy/config.orangepi.json` para `/etc/arcarini/config.json` e habilita `arcarini.service`. A sessão é `cage -d -s -- arcarini --fullscreen`.

Reiniciar e desligar passam pelo polkit (`deploy/49-arcarini.rules`). `uinput` e os event devices ficam no grupo `input` (`deploy/99-arcarini-input.rules`).

Boot silencioso, em `/boot/armbianEnv.txt` (ou a linha do kernel da imagem):

```
extraargs=quiet loglevel=3 console=tty1 vt.global_cursor_default=0
```

O instalador desativa `getty@tty1`. Não edite o bootloader se a placa ainda não sobe por serial.

## Controle de celular

A pasta `virtual-gamepad/` descreve o device `uinput` e o pacote JSON. O daemon BLE ou WebSocket fica para uma etapa seguinte. O kernel é quem entrega o controle aos jogos.
