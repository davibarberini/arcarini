#!/bin/sh
# Sessão de quiosque. cage mostra uma janela por vez: o shell some enquanto o jogo ocupa a tela.
set -u
uid=$(id -u)
runtime="${XDG_RUNTIME_DIR:-/run/user/$uid}"
if [ ! -d "$runtime" ]; then
  mkdir -p "$runtime"
  chmod 700 "$runtime"
fi
export XDG_RUNTIME_DIR="$runtime"
export SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-wayland}"
mkdir -p /var/lib/arcarini
cd /var/lib/arcarini

i=0
while [ "$i" -lt 20 ]; do
  if [ -e /dev/dri/card0 ] || [ -e /dev/dri/card1 ]; then
    break
  fi
  i=$((i + 1))
  sleep 1
done

while true; do
  if command -v cage >/dev/null 2>&1; then
    cage -d -- /usr/local/bin/arcarini --fullscreen --config /etc/arcarini/config.json
    code=$?
  else
    SDL_VIDEODRIVER=kmsdrm /usr/local/bin/arcarini --fullscreen --config /etc/arcarini/config.json
    code=$?
  fi
  echo "cage saiu com $code" >&2
  if [ "$code" -eq 0 ]; then
    exit 0
  fi
  handoff=""
  if [ -f /var/lib/arcarini/handoff.sh ]; then
    handoff=/var/lib/arcarini/handoff.sh
  elif [ -f /tmp/arcarini-handoff.sh ]; then
    handoff=/tmp/arcarini-handoff.sh
  fi
  if [ "$code" -eq 42 ] && [ -n "$handoff" ]; then
    setsid sh "$handoff" >/var/lib/arcarini/game.log 2>&1 &
    pid=$!
    /usr/local/bin/arcarini --watch-quit "$pid" &
    watcher=$!
    wait "$pid" || true
    kill "$watcher" 2>/dev/null || true
    wait "$watcher" 2>/dev/null || true
  fi
  sleep 2
done
