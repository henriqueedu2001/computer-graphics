# 04 — X11

`xcb_button.c` abre uma janela X11 de 320×200. Clique no botão para incrementar o contador; uma tecla encerra o programa. Exige XCB e um servidor X11 ou XWayland.

```sh
mkdir -p build
cc -std=gnu11 -Wall -Wextra -O2 xcb_button.c -o build/xcb_button $(pkg-config --cflags --libs xcb)
./build/xcb_button
```

Execute no diretório deste experimento e submeta a compilação pelo `job-guard`.
