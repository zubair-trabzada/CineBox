#!/bin/sh
# Run from any folder with sh tests/smoke.sh. Leaves no changes to the bundled examples.
set -eu
cd "$(dirname "$0")/.."
mkdir -p renders
tmp=$(mktemp -d renders/check.XXXXXX)
trap 'rm -f "$tmp/a.bmp" "$tmp/b.bmp" "$tmp/c.bmp" "$tmp/test.mp4"; rmdir "$tmp"' EXIT
sh cinebox --films | grep -q '^the_reply$'
sh cinebox the_reply --list | grep -q '600 frames at 24 fps'
sh cinebox air_run --list | grep -q '192 frames at 24 fps'
for name in a b; do
  sh cinebox the_reply --preview --frame 360 --out "$tmp/$name.bmp"
done
cmp "$tmp/a.bmp" "$tmp/b.bmp"
sh cinebox the_reply --preview --frame 360 --lens 50 --out "$tmp/c.bmp"
if cmp -s "$tmp/a.bmp" "$tmp/c.bmp"; then echo "Lens override had no effect"; exit 1; fi
for args in '--shot 0' '--frame 600' '--shot 7 --frame 383' '--lens 0' '--shot 10' '--preview --out bad.bmp'; do
  if sh cinebox the_reply $args >/dev/null 2>&1; then echo "Unexpected success: $args"; exit 1; fi
done
sh cinebox the_reply --preview --shot 6 --out "$tmp/test.mp4"
test -s "$tmp/test.mp4"
if command -v ffprobe >/dev/null 2>&1; then
  result=$(ffprobe -v error -select_streams v:0 -show_entries stream=width,height,nb_frames -of csv=p=0 "$tmp/test.mp4")
  test "$result" = 640,360,96
fi
echo "CineBox smoke checks passed."
