#!/bin/sh
# Dependências de runtime e build para Debian/Armbian ARM64 (Orange Pi Zero 2W).
set -eu

if [ "$(id -u)" -ne 0 ]; then
  echo "execute com sudo" >&2
  exit 1
fi

export DEBIAN_FRONTEND=noninteractive
if ! apt-get update; then
  echo "um repositório falhou; seguindo com os que responderam" >&2
fi
# -t bullseye evita o espelho de segurança quando ele responde 404.
apt-get install -y -t bullseye \
  build-essential cmake pkg-config \
  libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev \
  libsdl2-2.0-0 libsdl2-image-2.0-0 libsdl2-ttf-2.0-0 libsdl2-mixer-2.0-0 \
  bluez \
  network-manager \
  alsa-utils

for pkg in pipewire pipewire-bin wireplumber policykit-1 polkitd seatd cage; do
  if apt-cache show "$pkg" >/dev/null 2>&1; then
    apt-get install -y -t bullseye "$pkg" || echo "pulando $pkg" >&2
  fi
done

apt-get install -y -t bullseye xinit xserver-xorg openbox x11-xkb-utils ca-certificates libgl1-mesa-dri || echo "xinit ausente" >&2
if apt-cache show chromium-browser >/dev/null 2>&1; then
  apt-get install -y -t bullseye chromium-browser || echo "chromium-browser ausente" >&2
elif apt-cache show chromium >/dev/null 2>&1; then
  apt-get install -y -t bullseye chromium || echo "chromium ausente" >&2
else
  echo "instale chromium-browser ou chromium" >&2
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
cmake -S "$ROOT" -B "$ROOT/build" -DCMAKE_BUILD_TYPE=Release -DARCARINI_TESTS=OFF
cmake --build "$ROOT/build" -j"$(nproc)"
cmake --install "$ROOT/build" --prefix /usr/local

install -m 0644 "$ROOT/deploy/config.orangepi.json" /etc/arcarini/config.json
install -m 0644 "$ROOT/gamecontrollerdb.txt" /etc/arcarini/gamecontrollerdb.txt
install -m 0755 "$ROOT/deploy/arcarini-session.sh" /usr/local/bin/arcarini-session
install -m 0755 "$ROOT/deploy/arcarini-browser.sh" /usr/local/bin/arcarini-browser
install -m 0644 "$ROOT/deploy/arcarini.service" /etc/systemd/system/arcarini.service
if [ -d /etc/polkit-1/rules.d ]; then
  install -m 0644 "$ROOT/deploy/49-arcarini.rules" /etc/polkit-1/rules.d/49-arcarini.rules
fi
if [ -d /etc/udev/rules.d ]; then
  install -m 0644 "$ROOT/deploy/99-arcarini-input.rules" /etc/udev/rules.d/99-arcarini-input.rules
  udevadm control --reload-rules || true
fi

systemctl enable bluetooth.service NetworkManager.service || true
systemctl stop arcarini 2>/dev/null || true
systemctl disable arcarini 2>/dev/null || true
systemctl unmask getty@tty1.service 2>/dev/null || true
echo "arcarini instalado. abra com: sudo ./deploy/run.sh"
