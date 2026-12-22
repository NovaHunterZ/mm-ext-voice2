# mm-ext-voice2

CS2 (Source 2) Metamod:Source port of [sm-ext-voice](https://github.com/srcdslab/sm-ext-voice) for **VoxRelay**, targeting 64-bit Windows (`voice2.dll`) and Linux (`voice2.so`).

Maintained by **SyntX34** and **Denied** for the **Nova Zombie** community.

## Features

- Non-blocking TCP server (Winsock2 on Windows, `poll` on Linux) accepting up to 16 simultaneous PCM16 audio streams.
- Fixed-size PCM16 mixing ring buffer (`RingBuffer`) with odd-byte remainder handling and sample clamping.
- IPv4 CIDR whitelist enforcement (`127.0.0.1` is always allowed).
- Configurable via `addons/voice2/config.cfg` and CS2Fixes-style `CConVar<T>` declarations (`mm_voice_*`).
- Cross-platform CMake build + GitHub Actions CI for both `windows-x64` and `linux-x86_64`.

## Installation

Extract the release archive into your server's `game/csgo/` directory:

```text
game/csgo/
  addons/
    metamod/
      voice.vdf
    voice2/
      config.cfg
      bin/
        win64/
          voice2.dll
        linuxsteamrt64/
          voice2.so
```

## Configuration

All options live in `addons/voice2/config.cfg` and map to `mm_voice_*` convars:

| Key / ConVar | Default | Range / Notes |
| --- | --- | --- |
| `mm_voice_logging` | `0` | Log client connections (`0`/`1`) |
| `mm_voice_addr` | `127.0.0.1` | TCP listen IP address |
| `mm_voice_port` | `27020` | TCP listen port (`1025–65535`) |
| `mm_voice_sample_rate_hz` | `22050` | Sample rate in Hz (`11050–48000`) |
| `mm_voice_bit_rate_kbps` | `64` | Bit rate in kbps per channel (`24–128`) |
| `mm_voice_frame_size` | `512` | Frame size per packet |
| `mm_voice_packet_size` | `64` | Packet size for voice data |
| `mm_voice_complexity` | `10` | Encoder complexity (`0–10`) |
| `mm_voice_call_original_broadcast` | `1` | Call original broadcast handler (`0`/`1`) |
| `mm_voice_debug_celt_data` | `""` | Debug-only hex voice payload |
| `mm_voice_whitelisted_ips` | `172.17.0.0/16` | Comma-separated CIDR/IP whitelist |

## Building & Testing

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

This builds `voice_core`, the `voice2` shared library (`voice2.dll` / `voice2.so`), and the `test_ringbuffer` and `test_config` unit tests.

## Current Status

- Core ring buffer, config parser, CIDR whitelist, TCP server, `ISmmPlugin` metadata/convar declarations, packaging, and CI are implemented and passing tests.
- Live CS2 server loading requires linking `alliedmodders/metamod-source` + `alliedmodders/hl2sdk` (`cs2` branch), hooking the resolved `CSVCMsg_VoiceData` broadcast path, and linking the voice encoder.

## License

MIT — see [LICENSE](LICENSE).
