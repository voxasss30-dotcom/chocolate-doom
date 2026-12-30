# Chocolate Doom Android (`arm64-v8a`)

Port native Android (`arm64-v8a`) dari [Chocolate Doom](https://github.com/chocolate-doom/chocolate-doom) menggunakan SDL2 (`SDLActivity`) dan build otomatis via GitHub Actions + GitHub Releases.

## Status Tahap 1 (Minimal Jalan)
- Target ABI: `arm64-v8a`
- Package ID: `com.local.chocolatedoom`
- Build library native: `libSDL2.so` + `libmain.so`
- `ENABLE_SDL2_MIXER=OFF` (`DISABLE_SDL2MIXER=1`)
- `ENABLE_SDL2_NET=OFF` (`DISABLE_SDL2NET=1`)
- Tanpa dependency opsional (`libpng`, `libsamplerate`, `FluidSynth`)
- Submodule `external/chocolate-doom` (`master`) dan `external/SDL2` (`SDL2`) bersih tanpa patch.

## Lokasi File WAD di HP
Salin salah satu file IWAD berikut:
- `doom1.wad` (Doom Shareware)
- `freedoom1.wad` (Freedoom Phase 1)
- `doom.wad` (Doom / Ultimate Doom)
- `doom2.wad` (Doom II)

ke folder eksternal aplikasi:
```text
/storage/emulated/0/Android/data/com.local.chocolatedoom/files/
```
(atau melalui File Manager: `Android/data/com.local.chocolatedoom/files/`).

File konfigurasi (`default.cfg`, `chocolate-doom.cfg`) dan savegame (`savegames/`) juga disimpan di folder yang sama.

## Build Otomatis (GitHub Actions)
Push tag berawalan `v*` (misal `v0.1.0`) atau jalankan manual lewat tab **Actions → Android APK Build & Release → Run workflow**.
APK (`app/build/outputs/apk/debug/*.apk`) akan diunggah sebagai artifact dan dilampirkan ke GitHub Release untuk tag `v*`.
