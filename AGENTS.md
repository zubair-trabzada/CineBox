# Working in CineBox

CineBox is a local C++17 3D previsualization tool. The audience may have no programming experience. If asked to create or change a film, actually render the result and show it. Keep explanations short.

## First run

- Work from this directory. Use `sh cinebox` on macOS or Linux and `.\cinebox.cmd` in Windows PowerShell. Both compile the chosen film.
- Use `--films` to list the projects and `<film> --list` for a shot table. The default film is `the_reply`.
- Inspect the existing compiler and encoder first. Ask before installing tools. Still frames work without FFmpeg. On macOS the system encoder is built in, with a fallback to an existing FFmpeg installation.
- Keep the workflow local unless the user explicitly asks for a separate service. Never send their movie, private notes or credentials to another service as part of a normal render.

## Making a film

1. For a new idea, use a short lowercase folder name under `films/`. Copy `starter/film.cpp` into it and set the output ID in `film()` to match the folder. For a remix, copy the requested example directory with all its headers. Preserve the bundled scenes unless asked to change them.
2. Turn the user's idea into a shot table. Default to 24 fps and 16:9. Calculate whole frames that sum to the requested duration. Shots are one-based, timeline frames are zero-based and ranges printed by the launcher are inclusive.
3. Implement `Film film()` and `void draw(Scene&, const Frame&)` in `film.cpp`. Keep extras in adjacent .hpp files. Inspect `src/cinebox.hpp` for the supported shapes. Use actual 3D geometry and a coherent coordinate system. Keep user-editable numbers near the top.
4. Set `s.lookAt(eye, target, f.lens)` before `s.clear()`. Use `f.u` for the local shot progress and `f.time` or `f.index` for motion spanning several shots. Animate from time, never from the last rendered frame. Several frames can render concurrently.
5. Render the hardest shot first with `sh cinebox my_film --shot 2 --preview`. Use `--frame N` for individual stills. Review the beginning, middle and end of each shot and both sides of cuts. Check subject visibility, camera clipping, continuity and timing. Fix problems in the film before changing the engine.
6. Render the requested deliverable. Default to `--preview` for quick experiments and `--full` for final 1080p. Compare lenses with `--shot 6 --lens 24` and `--shot 6 --lens 50` on The Reply. No source changes are needed for a lens-only comparison.
7. Save new work in `renders/`. Use distinct names with `--out` for takes worth keeping. Check the actual output and give the user a playable link plus a short account of what changed. The built-in viewer is a gallery of the bundled examples. It does not automatically discover new films.

For engine changes, run `sh tests/smoke.sh` where available. Keep builds, machine-specific paths, temporary files and personal details out of release packages.
