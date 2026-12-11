#!/bin/sh
# Sessão de quiosque. cage mostra uma janela por vez: o shell some enquanto o jogo ocupa a tela.
set -u
export XDG_RUNTIME_DIR="${XDG_RUNTIME_DIR:-/run/user/$(id -u)}"
export SDL_VIDEODRIVER="${SDL_VIDEODRIVER:-wayland}"
mkdir -p /var/lib/arcarini

while true; do
  cage -d -s -- /usr/local/bin/arcarini --fullscreen --config /etc/arcarini/config.json
  code=$?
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
done
