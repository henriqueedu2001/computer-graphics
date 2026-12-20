# Registro dos experimentos

Os oito diretórios numerados reúnem os 16 arquivos de código de `mouth/examples/`. A fonte original permanece fora do Git. Há 17 cópias porque `mini_ui.rs` fica tanto em `05-wayland` (módulo exigido por `wayland_ui.rs`) quanto em `07-ui` (experimento isolado). A organização preservou os bytes de todos os fontes.

## Verificação da organização — 20/12/2026

- O build pelo `job-guard` terminou com sucesso em 13 alvos: dois em `01`, um em `02`, um em `03`, um em `04`, três em `05`, dois em `06`, dois em `07` e um em `08`.
- Os geradores C e Rust de `01` produziram PPMs idênticos; `02` produziu um PPM de 480×280. `03` imprimiu a mensagem esperada. `07` imprimiu `count=3` e passou os quatro testes de interação.
- `drm_query.c`, `kms.c`, `gtk_button.c` e `qt_button.cpp` não foram compilados: faltavam `libdrm-dev`, GTK4 e Qt6 de desenvolvimento. São itens não avaliados, não falhas observadas.
- Os clientes X11 e Wayland, o leitor evdev e os programas KMS/fbdev não foram executados. A sessão local era X11; execução de KMS/fbdev na sessão desktop foi descartada por poder tomar o controle do display.
- Não houve tentativa fracassada de inferência ou execução. A compilação, os testes e a comparação de cópias foram concluídos sem erros.

O futuro `09-hdmi` permanece separado desta etapa. O método de desenho e a seleção da saída dependem de inspeção da sessão e dos monitores conectados.
