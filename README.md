# Computer graphics experiments

Experimentos pequenos sobre o caminho da imagem, da memória ao monitor, em Linux. Cada diretório em [`experiments/`](experiments/) é independente e numerado na ordem de estudo.

| Experimento | Assunto | Resultado principal |
| --- | --- | --- |
| [01-pixels](experiments/01-pixels/) | Pixels em C e Rust | Imagens PPM |
| [02-raster](experiments/02-raster/) | Rasterização por software | Imagem PPM |
| [03-syscalls](experiments/03-syscalls/) | Syscalls Linux sem biblioteca padrão | Saída no terminal |
| [04-x11](experiments/04-x11/) | Janela e botão com XCB | Janela X11 |
| [05-wayland](experiments/05-wayland/) | Protocolo Wayland e janela | Registry e janelas Wayland |
| [06-events](experiments/06-events/) | Timer e eventos de entrada | Eventos no terminal |
| [07-ui](experiments/07-ui/) | Núcleo de interface, GTK e Qt | Imagens PPM e janelas |
| [08-display](experiments/08-display/) | Consulta DRM, KMS e framebuffer | Acesso ao display em ambiente isolado |

Os exemplos foram copiados do material de trabalho em `mouth/examples/`, preservado fora do Git. A documentação original e seus limites de verificação estão em `mouth/examples/README.md`. O futuro `09-hdmi` será definido e implementado em uma fase separada após identificar a saída e o controle disponível na sessão gráfica.

Cada experimento traz comandos específicos no próprio README. As linhas de compilação são os comandos a passar ao `job-guard`; por exemplo: `job-guard submit --name cg-pixels --cwd "$PWD" -- cc -std=c11 -Wall -Wextra pixels.c -o build/pixels`, a partir do diretório `01-pixels`. Use `job-guard wait JOB_ID` antes de executar o binário. Os exemplos que escrevem diretamente em KMS ou fbdev não devem ser executados na sessão de trabalho.
