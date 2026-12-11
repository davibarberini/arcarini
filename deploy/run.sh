#!/bin/sh
# Abre o Arcarini em janela e fica neste terminal até sair.
set -u
if [ "$(id -u)" -ne 0 ]; then
  exec sudo "$0" "$@"
fi

systemctl stop arcarini 2>/dev/null || true
systemctl unmask getty@tty1.service 2>/dev/null || true
killall arcarini chromium-browser chromium 2>/dev/null || true

if [ ! -x /usr/local/bin/arcarini ]; then
  echo "falta o programa. rode: sudo ./deploy/install-deps.sh" >&2
  exit 1
fi

root="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
mkdir -p /etc/arcarini /etc/X11/xorg.conf.d /tmp/.X11-unix /tmp/arcarini-chromium
chmod 1777 /tmp/.X11-unix 2>/dev/null || true
chmod 777 /tmp/arcarini-chromium 2>/dev/null || true
install -m 0755 "$root/deploy/arcarini-browser.sh" /usr/local/bin/arcarini-browser
install -m 0755 "$root/deploy/arcarini-x.sh" /usr/local/bin/arcarini-x
install -m 0644 "$root/deploy/config.orangepi.json" /etc/arcarini/config.json
cat > /etc/X11/xorg.conf.d/10-arcarini.conf << 'EOF'
Section "ServerFlags"
  Option "DontZap" "false"
EndSection
Section "InputClass"
  Identifier "arcarini-keyboard"
  MatchIsKeyboard "on"
  Option "XkbOptions" "terminate:ctrl_alt_bksp"
EndSection
EOF

games="$root/games"
if [ ! -d "$games" ]; then
  games=/usr/local/share/arcarini/games
fi
config=/etc/arcarini/config.json

started_x=0
cleanup() {
  killall chromium-browser chromium chrome 2>/dev/null || true
  if [ "$started_x" -eq 1 ]; then
    killall Xorg xinit 2>/dev/null || true
  fi
}
trap 'cleanup; exit 130' INT TERM
trap cleanup EXIT

echo "Menu e jogo abrem em janela."
echo "Fechar a janela volta ao menu. Ctrl+Alt+Backspace ou Ctrl+C devolve o terminal."

status=0
if [ -n "${DISPLAY:-}" ]; then
  /usr/local/bin/arcarini --windowed --config "$config" --games "$games" || status=$?
else
  if ! command -v xinit >/dev/null 2>&1; then
    echo "instale xinit, openbox e chromium-browser" >&2
    exit 1
  fi
  started_x=1
  xinit "$root/deploy/arcarini-x.sh" "$config" "$games" -- :0 -nolisten tcp || status=$?
fi
echo "arcarini encerrou ($status)."
exit "$status"
