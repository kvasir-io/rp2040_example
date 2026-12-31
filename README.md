# rp2040_example

A small RP2040 firmware with the [Kvasir SDK](https://github.com/kvasir-io/Kvasir_SDK): it toggles a LED on GPIO2 every
250 ms and writes `LED on` / `LED off` to UART0 (GPIO0 TX, GPIO1 RX, 115200 baud) by DMA. CI builds it and runs
`blink.test.yaml` against it in the [Wokwi](https://wokwi.com) simulator.

To start a project of your own, take [rp2040_template](https://github.com/kvasir-io/rp2040_template): it has the
container, flash and log set-up and explains it.

## Build

Needs clang with an ARM target, lld, cmake, ninja, git and python. The SDK, the chip package and the drivers are cloned
on the first configure.

```
env CC=clang CXX=clang++ cmake -S . -B build -G Ninja
cmake --build build
```

That builds the variants `release`, `release_log` and `sanitize`; `debug` is built by name (`--target debug`). `build/<variant>_flash.uf2` goes onto the board
in BOOTSEL mode; with a J-Link, `cmake --build build --target flash_release_log` and `log_release_log`.

`wokwi.toml` and `diagram.json` describe the simulated board; the Wokwi extension of VS Code uses them too.

## License

MIT, see [LICENSE](LICENSE).
