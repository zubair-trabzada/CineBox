# CineBox

**Plan a camera move in plain English. Preview it in 3D. Export a silent MP4.**

CineBox is a small, local C++17 renderer for planning shots. Ask Codex to build a scene, change one camera, or move a reveal by 12 frames. The editable film stays on your computer. You can also write C++ and run the same commands yourself.

## Download CineBox

**One command with Git**

Paste this line into Terminal or PowerShell. It creates a `CineBox` folder in your current directory.

```sh
git clone https://github.com/zubair-trabzada/CineBox.git
```

**[Download the ZIP instead](https://github.com/zubair-trabzada/CineBox/archive/refs/heads/main.zip)** and extract the whole folder. No Git required.

## Try your first shot

1. Double-click **START-HERE.html** inside the downloaded folder. Choose a film, pick a shot, or switch the whale reveal between 24 mm and 50 mm. Watching the examples needs only a browser that plays H.264 video.
2. Open the same folder in Codex. Copy a prompt from the viewer, or paste this one.

> Run CineBox in preview mode. Show me The Reply, then render shot 6 again at 50 mm so I can compare it with the original 24 mm shot. Ask before installing anything.

The first render compiles the film. See [Setup](#setup) for the tools your system needs. New videos appear in **renders/**. The viewer always plays the bundled examples. Open your new MP4 directly to see your changes.

[![The lighthouse keeper watches a whale surface above a sea of clouds](docs/the_reply.jpg)](examples/the_reply.mp4)

## Make your own film

> Use CineBox to create a 10-second film in a new folder. A bright orange glider dives through a stone arch above a river and climbs into the sunset. Use three shots at 24 fps. Render a preview, check each cut, then export the finished 1080p MP4. Keep the sample films untouched.

Codex edits ordinary C++ files using the project’s [agent instructions](AGENTS.md). The renderer uses your CPU and makes no network requests. You don't need a discrete GPU, an API key, a 3D editor, or a video generation account.

## Two films to explore

| Film | What to watch | Timing |
| --- | --- | --- |
| [The Reply](examples/the_reply.mp4) | A lighthouse keeper signals a sky whale. The whale first appears at frame 288. | 25 seconds · 9 shots |
| [Air Run](examples/air_run.mp4) | A small plane threads a series of rings. The camera follows, tracks sideways, then pulls back. | 8 seconds · 3 shots |
| [The breach at 50 mm](examples/breach_50mm.mp4) | The same action as shot 6 of The Reply, with a tighter lens. | 4 seconds · 1 shot |

All three examples are silent 1920 × 1080 H.264 MP4s at 24 fps. Their simple shapes and flat colors make staging and movement easy to read.

## Setup

You only need development tools when rendering or changing films. These launchers never install packages.

| System | What to have ready | Run a small preview |
| --- | --- | --- |
| macOS | Apple Command Line Tools. If missing, run `xcode-select --install` and finish the installer. The Mac uses its built-in video encoder. | `sh cinebox air_run --preview` |
| Windows 10/11 | Either Visual Studio Build Tools with **Desktop development with C++** or a recent MinGW-w64 g++. Add FFmpeg with libx264 to PATH. Reopen PowerShell after setup. | `.\cinebox.cmd air_run --preview` |
| Linux | A C++17 compiler with filesystem support and FFmpeg with libx264. On Ubuntu or Debian, `sudo apt install g++ ffmpeg` supplies both. | `sh cinebox air_run --preview` |

Run commands from the project folder. On Windows, replace `sh cinebox` in the examples below with `.\cinebox.cmd`. If you use WSL, follow the Linux instructions.

## Direct from the command line

```sh
sh cinebox --films
sh cinebox the_reply --list
sh cinebox the_reply --preview
sh cinebox the_reply --shot 6 --lens 24
sh cinebox the_reply --shot 6 --lens 50
sh cinebox the_reply --frame 288 --full
sh cinebox air_run --full --out renders/flight.mp4
```

| Control | Effect |
| --- | --- |
| No arguments | Render The Reply at 1280 × 720 |
| `--list` | Print the inclusive frame range, lens and name of each shot |
| `--shot 6` | Render only shot 6, with its original animation timing |
| `--frame 288` | Write a single BMP from the absolute timeline. The first frame is 0 |
| `--lens 50` | Override the lens in millimeters for this run. Accepts whole numbers from 5 to 300 |
| `--preview` or `--full` | Use 640 × 360 or 1920 × 1080 |
| `--out PATH` | Set a new output filename. Use .mp4 for film or .bmp for a still |

Rerunning the same command replaces the previous render with the same name. Give takes different filenames with `--out` to keep both. Paths are relative to the project folder unless absolute.

## Change the code

1. Copy [starter/film.cpp](starter/film.cpp) into a new folder such as `films/my_film/film.cpp`. Use letters, numbers and underscores in the folder name.
2. Change the output ID from `starter` to `my_film` in `film()`. Each shot has a duration in frames, a lens in millimeters, and a name.
3. In `draw()`, set the camera, clear the scene, then draw objects. Distances are in meters. Y points up. The lens uses a 36 mm wide camera gate.
4. Run `sh cinebox my_film --preview`. Revise the scene and run again. To export, use `sh cinebox my_film --full`.

In a shot, `f.u` runs from 0 to 1. Across the film, `f.index` counts frames from zero and `f.time` measures elapsed seconds. The shot number `f.shot` starts at 1. Use `f.lens` in the camera to keep the lens override working.

[Air Run](films/air_run/film.cpp) fits in one source file. [The Reply](films/the_reply/film.cpp) separates the camera, [keeper](films/the_reply/keeper.hpp), [whale](films/the_reply/whale.hpp) and [environment](films/the_reply/world.hpp). The [renderer](src/cinebox.hpp) provides boxes, spheres, cylinders, triangles, atmospheric haze, glows, depth testing and perspective projection.

## If something goes wrong

- **The viewer opens as code or videos are missing.** Extract the ZIP first and open the HTML file in a browser. Keep the examples and docs folders next to it. GitHub’s file preview does not run the viewer.
- **Copy is blocked.** Select the displayed prompt and copy it with your keyboard.
- **macOS reports that the encoder is unavailable.** Restricted shells can block Apple’s encoder. The launcher tries FFmpeg on PATH or an existing imageio-ffmpeg installation. To select FFmpeg directly, use `CINEBOX_ENCODER=ffmpeg sh cinebox --preview`. A still frame or shot list needs no video encoder.
- **Windows cannot find the compiler.** Run from a Visual Studio x64 Native Tools prompt or put g++ on PATH. Check `ffmpeg -version` in the same terminal.
- **A change did not appear.** Confirm the film name with `--films` and check the saved path. The samples in the viewer stay unchanged. Delete only the generated `.build` directory to force a rebuild.

On macOS or Linux, `sh tests/smoke.sh` checks the shot lists, deterministic image rendering, lens changes, invalid inputs and a short video export.

## License

The code, example films and viewer are available under the [MIT License](LICENSE).
