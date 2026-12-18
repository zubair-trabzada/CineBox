#!/usr/bin/env bash
# CineBox local installer. Works with Bash 3.2+, including macOS and Git Bash.
# Run from a checkout with ./install.sh or pipe the complete script into bash.
set -euo pipefail

check_project() {
    local root=$1 file
    for file in cinebox cinebox.cmd src/main.cpp films/the_reply/film.cpp \
                START-HERE.html AGENTS.md examples/the_reply.mp4 examples/air_run.mp4; do
        if [[ ! -s "$root/$file" ]]; then
            printf 'CineBox is missing %s. Please download a fresh copy.\n' "$file" >&2
            return 1
        fi
    done
}

download_project() (
    # A separate subshell scopes cleanup to this download.
    local url='https://codeload.github.com/zubair-trabzada/CineBox/tar.gz/refs/heads/main'
    local tool stage
    if [[ -e CineBox || -L CineBox ]]; then
        printf '%s\n' 'A CineBox path already exists here. Nothing was changed.' \
          'Open your existing project in Codex, or run this command in a different folder.' >&2
        exit 1
    fi
    for tool in curl tar mktemp; do
        if ! command -v "$tool" >/dev/null; then
            printf 'Missing %s. Download the ZIP from the CineBox README instead.\n' "$tool" >&2
            exit 1
        fi
    done
    stage=$(mktemp -d './.cinebox-install.XXXXXXXX')
    trap 'rm -rf -- "$stage"' EXIT
    printf 'Downloading CineBox and its example films…\n'
    curl -q -fsSL --proto '=https' --retry 2 "$url" -o "$stage/source.tar.gz"
    mkdir "$stage/CineBox"
    LC_ALL=C tar -xzf "$stage/source.tar.gz" -C "$stage/CineBox" --strip-components=1
    check_project "$stage/CineBox"
    # Move the complete folder into place. Never merge with an existing project.
    mv -n "$stage/CineBox" .
    if [[ -d "$stage/CineBox" ]]; then
        printf 'CineBox appeared during the download. The existing folder was preserved.\n' >&2
        exit 1
    fi
)

setup_renderer() {
    local platform=$1
    if [[ "$platform" == windows ]]; then
        printf 'Checking the Windows C++ build…\n'
        MSYS2_ARG_CONV_EXCL='*' cmd.exe /d /c 'cinebox.cmd --list' </dev/null || return 1
    else
        if [[ "$platform" == mac ]] && ! xcode-select -p >/dev/null 2>&1; then
            printf 'To render, run xcode-select --install and finish the Apple installer.\n'
            return 1
        fi
        if ! command -v "${CXX:-c++}" >/dev/null 2>&1; then
            printf 'Rendering needs a C++17 compiler. Check Setup in README.md.\n'
            return 1
        fi
        printf 'Compiling the default film and checking its shot list…\n'
        sh ./cinebox --list </dev/null || return 1
    fi
    if [[ "$platform" != mac ]] && ! command -v ffmpeg >/dev/null 2>&1; then
        printf 'The C++ build passed. For MP4 export, add FFmpeg with libx264 to PATH.\n'
    else
        printf 'The C++ build passed.\n'
    fi
}

main() {
    local script=$1 platform directory
    case "$(uname -s)" in
        Darwin) platform=mac ;;
        Linux) platform=linux ;;
        MINGW*|MSYS*|CYGWIN*) platform=windows ;;
        *) printf 'Use macOS, Linux or Git Bash on Windows.\n' >&2; return 1 ;;
    esac
    if [[ -n "$script" && -f "$script" ]]; then
        # Manual install uses the checkout beside this script, even when offline.
        cd -- "$(dirname -- "$script")"
        check_project .
    else
        download_project
        cd ./CineBox
    fi
    directory=$PWD
    if [[ "$platform" == windows ]] && command -v cygpath >/dev/null; then
        directory=$(cygpath -w "$PWD")
    fi
    printf 'CineBox is installed in %s\n' "$directory"
    if ! setup_renderer "$platform"; then
        printf '%s\n' 'The offline viewer is ready. Rendering still needs setup.' \
          'After checking Setup in README.md, run bash install.sh inside the project.'
    fi
    printf '\nOpen this folder in Codex: %s\n' "$directory"
    printf 'Double-click START-HERE.html to watch the films and copy a prompt.\n'
}

# Keep execution at the end so an incomplete download cannot start installation.
main "${BASH_SOURCE[0]:-}"
