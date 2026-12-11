#!/bin/sh
# Sessão X em primeiro plano: menu e jogo em janelas.
config="${1:-/etc/arcarini/config.json}"
games="${2:-}"
if command -v setxkbmap >/dev/null 2>&1; then
  setxkbmap -option terminate:ctrl_alt_bksp || true
fi
if command -v openbox >/dev/null 2>&1; then
  openbox >/tmp/arcarini-wm.log 2>&1 &
fi
if [ -n "$games" ]; then
  exec /usr/local/bin/arcarini --windowed --config "$config" --games "$games"
fi
exec /usr/local/bin/arcarini --windowed --config "$config"
