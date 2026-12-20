# 02 — Rasterização

`raster.c` desenha linhas com Bresenham e um cartão com distância assinada, sombra e mistura alfa. Produz `raster.ppm` (480×280).

```sh
mkdir -p build
cc -std=gnu11 -Wall -Wextra -O2 raster.c -o build/raster -lm
./build/raster
```

Execute no diretório deste experimento. Submeta a compilação pelo `job-guard`. A mistura é feita diretamente nos valores RGB codificados; o exemplo é didático.
