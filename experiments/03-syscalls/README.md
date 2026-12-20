# 03 — Syscalls

`raw_hello.rs` usa `write` e `exit` diretamente pela ABI de syscalls Linux x86-64, sem `std` ou libc.

```sh
mkdir -p build
rustc --edition=2021 -C panic=abort -C link-arg=-nostartfiles raw_hello.rs -o build/raw_hello
./build/raw_hello
```

Execute no diretório deste experimento e submeta a compilação pelo `job-guard`. O código é específico da arquitetura Linux x86-64.
