# 01 — Pixels

Os programas C e Rust escrevem uma imagem RGB de 320×200 em PPM P6, sem biblioteca gráfica.

```sh
mkdir -p build
cc -std=c11 -Wall -Wextra pixels.c -o build/pixels
./build/pixels                         # pixels.ppm
rustc --edition=2021 pixels.rs -o build/pixels-rs
./build/pixels-rs                      # pixels-rust.ppm
```

Execute no diretório deste experimento. Submeta as compilações pelo `job-guard`. Os arquivos PPM gerados são ignorados pelo Git.
