# 07 — Interfaces

`mini_ui.rs` implementa estado, hit testing e renderização sem janela. O programa produz `before.ppm` e `after.ppm` e imprime `count=3`. GTK4 e Qt6 oferecem implementações de contador com toolkit.

```sh
mkdir -p build
rustc --edition=2021 mini_ui.rs -o build/mini_ui
./build/mini_ui
rustc --edition=2021 --test mini_ui.rs -o build/test-ui
./build/test-ui
cc -std=gnu11 -Wall -Wextra -O2 gtk_button.c -o build/gtk_button $(pkg-config --cflags --libs gtk4)
c++ -std=c++17 -Wall -Wextra -O2 qt_button.cpp -o build/qt_button $(pkg-config --cflags --libs Qt6Widgets)
```

Execute no diretório deste experimento e submeta as compilações pelo `job-guard`. GTK4 e Qt6 exigem seus pacotes de desenvolvimento e uma sessão gráfica; essas variantes não foram verificadas no material de origem. `mini_ui.rs` também está em `05-wayland` como módulo do cliente interativo.
