# kaleicubring
raylib + libxmp demo with a chained 9-phase visual timeline.

## Layout

    tracker_spiral/
    ├── config/params.toml
    ├── include/  (app.h params.h music.h timeline.h visuals.h box_scene.h fragments.h)
    ├── shaders/tunnel_timeline.fs
    ├── src/      (main.c app.c params.c music.c timeline.c visuals.c box_scene.c fragments.c)
    ├── CMakeLists.txt
    ├── Makefile
    └── README.md

## Timeline

| # | Phase           | Default |
|---|-----------------|---------|
| 0 | Intro cubes     | 8 s     |
| 1 | Tracker start   | 4 s     |
| 2 | Marble rotate   | 8 s     |
| 3 | Marble worm     | 8 s     |
| 4 | Checker rotate  | 8 s     |
| 5 | Checker worm    | 8 s     |
| 6 | Box reveal      | 6 s     |
| 7 | Explosion       | 10 s    |
| 8 | Box implode     | 8 s     |

All timings configurable in `config/params.toml` – no recompile needed.

## Build

```bash
sudo apt install build-essential cmake pkg-config libxmp-dev libraylib-dev
make build
```

## Run

```bash
make run                          # no music
make run MODULE=path/to/music.xm  # with tracker module
```

## Test

```bash
make test
```