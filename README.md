# CH32H417QE LibXR Template

This project is adapted from `CH32V203C8_LibXR_Template` for CH32H417 dual-core targets.
It keeps the same CMake-based template workflow while splitting the firmware into V3F and V5F build targets.

## Build

This repository is Docker-only.
Use the `xrimage/xrimage-ch32-riscv:latest` toolchain image to configure and build the project.

Initialize submodules before the first build:

```bash
git submodule update --init --recursive
```

```bash
docker run --rm --user "$(id -u):$(id -g)" \
  -v "$PWD:/work" \
  -w /work \
  xrimage/xrimage-ch32-riscv:latest \
  sh -lc 'cmake -S . -B build && cmake --build build -j4'
```

The build enables full `libxr` support and keeps Eigen enabled in the Docker toolchain path.
All firmware artifacts are written to the repository `build/` directory.

## Output Files

- `build/CH32H417_V3F.elf`
- `build/CH32H417_V3F.hex`
- `build/CH32H417_V3F.bin`
- `build/CH32H417_V5F.elf`
- `build/CH32H417_V5F.hex`
- `build/CH32H417_V5F.bin`

## Project Layout

- `Startup/startup_ch32h417_v3f.S`: V3F startup file
- `Startup/startup_ch32h417_v5f.S`: V5F startup file
- `Link_v3f.ld`: V3F linker script
- `Link_v5f.ld`: V5F linker script
- `User/V3F/`: V3F application entry files
- `User/V5F/`: V5F application entry files

## Notes

- Local `riscv-wch-elf-*` toolchains are not supported by this repository.
- `fatal: detected dubious ownership in repository at '/work/.git'` from Docker can be ignored; it comes from `libxr` git metadata probing and does not block the build.
