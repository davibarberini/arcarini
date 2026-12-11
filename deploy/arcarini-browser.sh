#!/bin/sh
# Abre uma URL em tela cheia no HDMI, sem Wayland.
set -eu
url="${1:-}"
if [ -z "$url" ]; then
  echo "url ausente" >&2
  exit 1
fi

browser=""
for candidate in /usr/bin/chromium-browser /usr/bin/chromium /usr/bin/google-chrome; do
  if [ -x "$candidate" ]; then
    browser="$candidate"
    break
  fi
done
if [ -z "$browser" ]; then
  echo "instale chromium-browser ou chromium" >&2
  exit 1
fi

set -- "$browser" \
  --kiosk \
  --no-sandbox \
  --noerrdialogs \
  --disable-infobars \
  --disable-session-crashed-bubble \
  --autoplay-policy=no-user-gesture-required \
  --password-store=basic \
  --disable-dev-shm-usage \
  --start-fullscreen \
  --app="$url"

if [ -n "${DISPLAY:-}" ] || [ -n "${WAYLAND_DISPLAY:-}" ]; then
  exec "$@"
fi

if ! command -v xinit >/dev/null 2>&1; then
  echo "instale xinit" >&2
  exit 1
fi
exec xinit "$@" -- :0 -nolisten tcp
