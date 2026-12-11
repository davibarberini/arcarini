#!/bin/sh
# Dependências de runtime e build para Debian/Armbian ARM64 (Orange Pi Zero 2W).
set -eu

if [ "$(id -u)" -ne 0 ]; then
  echo "execute com sudo" >&2
  exit 1
fi

export DEBIAN_FRONTEND=noninteractive
apt-get update
apt-get install -y \
  build-essential cmake pkg-config git \
  libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev \
  libsdl2-2.0-0 libsdl2-image-2.0-0 libsdl2-ttf-2.0-0 libsdl2-mixer-2.0-0 \
  bluez \
  network-manager \
  pipewire-bin wireplumber alsa-utils \
  polkitd \
  seatd

apt-get install -y cage || echo "cage ausente; o shell usa a tela direto pelo DRM"

if apt-cache show cog >/dev/null 2>&1; then
  apt-get install -y cog
elif apt-cache show chromium >/dev/null 2>&1; then
  apt-get install -y chromium
elif apt-cache show chromium-browser >/dev/null 2>&1; then
  apt-get install -y chromium-browser
else
  echo "instale cog ou chromium manualmente" >&2
fi

if ! id arcarini >/dev/null 2>&1; then
  useradd --create-home --shell /bin/bash --groups input,video,audio,render,netdev,bluetooth arcarini || \
    useradd --create-home --shell /bin/bash arcarini
fi
for group in input video audio render netdev bluetooth; do
  if getent group "$group" >/dev/null; then
    usermod -aG "$group" arcarini || true
  fi
done

install -d -o arcarini -g arcarini /var/lib/arcarini /etc/arcarini
ROOT="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
cmake -S "$ROOT" -B "$ROOT/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$ROOT/build" -j"$(nproc)"
cmake --install "$ROOT/build" --prefix /usr/local

install -m 0644 "$ROOT/deploy/config.orangepi.json" /etc/arcarini/config.json
install -m 0644 "$ROOT/gamecontrollerdb.txt" /etc/arcarini/gamecontrollerdb.txt
install -m 0755 "$ROOT/deploy/arcarini-session.sh" /usr/local/bin/arcarini-session
install -m 0644 "$ROOT/deploy/arcarini.service" /etc/systemd/system/arcarini.service
if [ -d /etc/polkit-1/rules.d ]; then
  install -m 0644 "$ROOT/deploy/49-arcarini.rules" /etc/polkit-1/rules.d/49-arcarini.rules
fi
if [ -d /etc/udev/rules.d ]; then
  install -m 0644 "$ROOT/deploy/99-arcarini-input.rules" /etc/udev/rules.d/99-arcarini-input.rules
  udevadm control --reload-rules || true
fi

systemctl enable bluetooth.service NetworkManager.service || true
systemctl disable getty@tty1.service || true
systemctl mask getty@tty1.service || true
systemctl daemon-reload
systemctl enable arcarini.service
echo "arcarini instalado. reinicie para subir o console no tty1."
