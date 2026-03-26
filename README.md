# ascii-c

Small C programs that render **images / video / live camera** as ASCII art in your terminal.

## Projects

- **`img-ascii/`**: load an image (PNG/JPG/etc) and print ASCII to stdout.
- **`video-ascii/`**: convert a video into PNG frames, then play them back as ASCII.
- **`camera-ascii/`**: stream your macOS camera to ASCII in real time (Objective‑C + AVFoundation).

## Requirements

- **macOS** (camera demo uses AVFoundation frameworks)
- **C compiler**: `gcc` or `clang`
- **`ffmpeg`** (only for `video-ascii/` to extract frames)

The repo vendors `stb_image` / `stb_image_write` headers in each subfolder.

## Quickstart

### Image → ASCII (`img-ascii`)

Build:

```bash
cd img-ascii
gcc main.c stb_impl.c -o main
```

Run:

```bash
./main image1.png
```

### Video → ASCII (`video-ascii`)

1) Extract frames (creates `video-ascii/frames/frame_0001.png`, ...):

```bash
cd video-ascii
./frames.sh video1.mp4
```

2) Build and run:

```bash
gcc main.c stb_impl.c -o main
./main
```

Notes:
- Playback uses terminal cursor control (`\033[H`) to redraw frames.
- Frame delay is currently `usleep(30000)` (~30 fps).

### Live camera → ASCII (`camera-ascii`, macOS)

Build:

```bash
cd camera-ascii
gcc main.c stb_impl.c camera.m \
  -framework AVFoundation \
  -framework CoreMedia \
  -framework CoreVideo \
  -framework Foundation \
  -o main
```

Run:

```bash
./main
```

Notes:
- The first time you run it, macOS may prompt for **camera permission** for your terminal app (Terminal/iTerm).
- Output uses `\033[2J` once (clear screen) and then `\033[H` to redraw.

## How it works (high level)

- Loads pixels (or receives frames), **rescales** them to your current terminal size, then converts to **grayscale** and maps brightness to a character ramp:
  - `@%#*+=-:. `

## Troubleshooting

- **`./main: command not found` / permission denied**: make sure you built it and `./main` exists; run `chmod +x run.sh` if needed.
- **Video has no `frames/`**: run `./frames.sh <video>` first (requires `ffmpeg`).
- **Camera is black / no permission prompt**: check macOS Settings → Privacy & Security → Camera and allow your terminal.

## License / credits

- `stb_image.h` and `stb_image_write.h` are from the public-domain / MIT-licensed stb single-header libraries (see headers for exact license text).

