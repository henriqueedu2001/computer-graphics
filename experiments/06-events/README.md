# 06 — Eventos

`poll_timer.c` espera por timer e stdin com `poll`; Enter encerra. `evdev.c` lê eventos de um dispositivo de entrada indicado pelo usuário.

```sh
mkdir -p build
cc -std=gnu11 -Wall -Wextra -O2 poll_timer.c -o build/poll_timer
./build/poll_timer
cc -std=gnu11 -Wall -Wextra -O2 evdev.c -o build/evdev
./build/evdev /dev/input/eventN
```

Execute no diretório deste experimento e submeta as compilações pelo `job-guard`. Use `evdev` somente em dispositivo próprio e ambiente isolado; não altere permissões para contornar o controle da sessão.
