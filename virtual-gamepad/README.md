# Controle virtual

O shell não envia input para os jogos. No Linux, um daemon futuro escreve num device `uinput` e o kernel publica `/dev/input/event*`. SDL, a Gamepad API do navegador e binários nativos passam a ver um controle comum.

`IVirtualGamepad` é a única superfície que o daemon precisa:

- `open` / `close`
- `setButton` / `setAxis`
- `flush` (emite `EV_SYN`)

`createVirtualGamepad()` devolve a implementação `uinput` no Linux e uma memória no macOS. Os botões seguem a especificação de gamepad do kernel (`BTN_SOUTH`, `BTN_EAST`, `BTN_NORTH`, `BTN_WEST`, ombros, select, start, guide e d-pad), então o SDL 2 mapeia o device sem um GUID extra.

## WebSocket

Uma mensagem JSON por frame:

```json
{"type":"pad","buttons":{"south":true,"start":false},"axes":{"lx":0.0,"ly":0.0,"rx":0.0,"ry":0.0,"lt":0.0,"rt":0.0}}
```

Sticks vão de -1 a 1. Gatilhos vão de 0 a 1. `parsePadPacket` + `applyPad` traduzem isso para o device.

Botões: `south`, `east`, `west`, `north`, `l`, `r`, `select`, `start`, `guide`, `lstick`, `rstick`, `up`, `down`, `left`, `right`.

## BLE

O mesmo daemon pode, no lugar do socket, ler HID ou GATT. O contrato não muda: cada relatório vira `setButton` / `setAxis` / `flush`. O celular aparece como controle do sistema, no shell e dentro do jogo.
