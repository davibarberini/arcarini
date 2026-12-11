#!/bin/sh
# Abre a URL numa janela, na tela que já está aberta.
set -eu
url="${1:-}"
if [ -z "$url" ]; then
  echo "url ausente" >&2
  exit 1
fi
if [ -z "${DISPLAY:-}" ] && [ -z "${WAYLAND_DISPLAY:-}" ]; then
  echo "sem tela para o jogo. rode: sudo ./deploy/run.sh" >&2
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

profile=/tmp/arcarini-chromium
mkdir -p "$profile/cache"
chmod 777 "$profile" "$profile/cache" 2>/dev/null || true
export HOME="$profile"
export XDG_CONFIG_HOME="$profile"
export XDG_CACHE_HOME="$profile/cache"

exec "$browser" \
  --app="$url" \
  --no-sandbox \
  --user-data-dir="$profile" \
  --window-size=960,540 \
  --window-position=48,48 \
  --disable-dev-shm-usage \
  --autoplay-policy=no-user-gesture-required \
  --noerrdialogs \
  --disable-infobars \
  --disable-session-crashed-bubble \
  --password-store=basic
