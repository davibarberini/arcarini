#!/bin/sh
# Abre o Arcarini na tela HDMI.
set -eu
if [ "$(id -u)" -ne 0 ]; then
  exec sudo "$0" "$@"
fi

systemctl stop arcarini 2>/dev/null || true
systemctl unmask getty@tty1.service 2>/dev/null || true

if [ ! -x /usr/local/bin/arcarini ]; then
  echo "falta o programa. rode: sudo ./deploy/install-deps.sh" >&2
  exit 1
fi

root="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
config=/etc/arcarini/config.json
if [ ! -f "$config" ]; then
  config="$root/config.json"
fi

export SDL_VIDEODRIVER=kmsdrm
ttydev="$(tty 2>/dev/null || true)"
case "$ttydev" in
  /dev/tty[0-9]*)
    exec /usr/local/bin/arcarini --fullscreen --config "$config"
    ;;
esac
exec openvt -c 1 -f -s -- env SDL_VIDEODRIVER=kmsdrm /usr/local/bin/arcarini --fullscreen --config "$config"
