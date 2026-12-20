# 05 — Wayland

Três clientes exploram o protocolo: `registry.rs` lista interfaces globais; `wayland_raw.c` abre uma janela simples sem libwayland; `wayland_ui.rs` liga eventos de ponteiro ao núcleo `mini_ui.rs`, mantido aqui como módulo local. A implementação também aparece em `07-ui`, onde é estudada isoladamente.

```sh
mkdir -p build
rustc --edition=2021 registry.rs -o build/registry
./build/registry
cc -std=gnu11 -Wall -Wextra -O2 wayland_raw.c -o build/wayland_raw
./build/wayland_raw
rustc --edition=2021 wayland_ui.rs -o build/wayland_ui
./build/wayland_ui
```

Execute no diretório deste experimento e submeta as compilações pelo `job-guard`. É necessária uma sessão Wayland com `WAYLAND_DISPLAY`. Os clientes implementam apenas um subconjunto do protocolo; o cliente Rust assume Linux x86-64 e ABI glibc. Nenhum cliente Wayland foi verificado em execução no material de origem.
