# VoipClient

A lightweight command-line VoIP client for Windows built on [PJSIP](https://www.pjsip.org/). It supports two modes: waiting to receive incoming calls (with auto-answer), and dialing an extension or SIP URI.

## Requirements

- Windows (x64 or x86)
- Visual Studio 2022 (v145 toolset)
- [PJPROJECT 2.15.1](https://www.pjsip.org/download.htm) built and installed to `C:\pjproject-2.15.1\`

## Building

1. Open `VoipClient.slnx` in Visual Studio 2022.
2. Select your desired configuration (`Debug` or `Release`) and platform (`x64` or `x86`).
3. Build the solution (`Ctrl+Shift+B`).

> **Note:** The project expects PJPROJECT headers and `.lib` files to be present under `C:\pjproject-2.15.1\`. Adjust the include/library paths in the project properties if your installation differs.

## Usage

```
voip-client <mode> [target]
```

### Receiver Mode (auto-answer)

Listens for incoming SIP calls and answers them automatically.

```
voip-client recv
```

### Caller Mode

Dials an extension number or a full SIP URI.

```
voip-client call <extension | sip-uri>
```

**Examples:**

```
voip-client call 2002
voip-client call sip:2002@192.168.1.50
```

When dialing by extension number alone, the client automatically prepends `sip:` and appends the configured server address. Update the `SERVER` constant in `main.cpp` to match your FreePBX or SIP server IP.

## Configuration

| Setting | Location | Default |
|---|---|---|
| SIP server IP | `main.cpp` → `SERVER` constant | `192.168.1.50` |

## Project Structure

```
VoipClient/
├── main.cpp          # Entry point, argument parsing, mode dispatch
├── VoipClient.hpp    # Class declaration
├── VoipClient.cpp    # PJSIP init, account creation, call logic
└── VoipClient.vcxproj
```

## License

This project is unlicensed. See [PJSIP's license](https://www.pjsip.org/licensing.htm) for terms covering the underlying library.
