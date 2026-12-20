# 08 — Display direto

`drm_query.c` consulta recursos DRM. `kms.c` cria um dumb buffer e altera o scanout; `fb.c` escreve no framebuffer legado. Os dois últimos podem substituir a imagem na tela e exigem um ambiente de laboratório dedicado.

```sh
mkdir -p build
cc -std=gnu11 -Wall -Wextra -O2 drm_query.c -o build/drm_query $(pkg-config --cflags libdrm)
./build/drm_query /dev/dri/cardN
cc -std=gnu11 -Wall -Wextra -O2 kms.c -o build/kms $(pkg-config --cflags --libs libdrm)
cc -std=gnu11 -Wall -Wextra -O2 fb.c -o build/fb
```

Execute no diretório deste experimento e submeta as compilações pelo `job-guard`. A consulta requer `libdrm-dev`; `kms` também usa libdrm. **Não execute `kms` nem `fb` na sessão desktop de trabalho.** Use VM ou VT dedicado. `fb` não restaura o conteúdo anterior; `kms` tenta restaurar o modo, mas uma falha pode impedir isso. A consulta DRM e os programas de acesso direto não foram verificados em execução no material de origem.
