#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Georgios Kouros
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail

repo_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
prefix="${HOME}/.local/opt/okulair"
build_dir="${repo_dir}/build-install"
build_dir_explicit=false
jobs=4
install_deps=false
qt_major=6

usage() {
    cat <<'HELP'
Usage: install-okulair.sh [OPTIONS]

Build and install the desktop application with AI and PDF support.

  --install-deps     Install Ubuntu/Debian build dependencies using apt (sudo)
  --ubuntu-24.04     Use the experimental Ubuntu 24.04 Qt 5 / KDE 5 port
  --prefix PATH      Installation directory (default: ~/.local/opt/okulair)
  --build-dir PATH   Build directory (default: <checkout>/build-install)
  --jobs N          Parallel build jobs (default: 4)
  -h, --help        Show this help

Requires CMake 3.22+, Qt 6.8+, KDE Frameworks 6.13+, and Poppler 25.03+.
The selected distribution must provide sufficiently recent dependencies.
The experimental --ubuntu-24.04 option uses the Qt 5 / KDE 5 packages and
defaults to <checkout>/build-install-qt5; PDF signing is disabled.
HELP
}

while (($#)); do
    case "$1" in
        --install-deps) install_deps=true; shift ;;
        --ubuntu-24.04) qt_major=5; shift ;;
        --prefix|--build-dir|--jobs)
            if (($# < 2)) || [[ -z "$2" || "$2" == --* ]]; then
                echo "Missing value for $1" >&2
                exit 2
            fi
            case "$1" in
                --prefix) prefix=$2 ;;
                --build-dir) build_dir=$2; build_dir_explicit=true ;;
                --jobs) jobs=$2 ;;
            esac
            shift 2 ;;
        -h|--help) usage; exit 0 ;;
        *) echo "Unknown option: $1" >&2; usage >&2; exit 2 ;;
    esac
done

if [[ ! "$jobs" =~ ^[1-9][0-9]*$ ]]; then
    echo '--jobs must be a positive integer' >&2
    exit 2
fi
if [[ "$qt_major" == 5 ]] && ! "$build_dir_explicit"; then
    build_dir="${repo_dir}/build-install-qt5"
fi
# Resolve relative paths before CMake interprets them against the build directory.
prefix=$(realpath -m -- "$prefix")
build_dir=$(realpath -m -- "$build_dir")

if "$install_deps"; then
    command -v apt-get >/dev/null || { echo 'Dependency installation requires apt-get.' >&2; exit 1; }
    privilege=()
    if ((EUID != 0)); then
        command -v sudo >/dev/null || { echo 'Dependency installation requires sudo.' >&2; exit 1; }
        privilege=(sudo)
    fi
    "${privilege[@]}" apt-get update
    if [[ "$qt_major" == 5 ]]; then
        "${privilege[@]}" apt-get install --no-install-recommends \
            build-essential cmake pkg-config gettext dbus-daemon extra-cmake-modules \
            qtbase5-dev qtbase5-private-dev libqt5svg5-dev libqt5x11extras5-dev \
            libkf5archive-dev libkf5bookmarks-dev libkf5completion-dev \
            libkf5config-dev libkf5configwidgets-dev libkf5coreaddons-dev \
            libkf5crash-dev libkf5i18n-dev libkf5kio-dev libkf5threadweaver-dev \
            libkf5windowsystem-dev libkf5xmlgui-dev libkf5iconthemes-dev \
            libkf5parts-dev libkf5textwidgets-dev libkf5widgetsaddons-dev \
            libkf5itemviews-dev libpoppler-qt5-dev libfreetype-dev libssl-dev \
            breeze-icon-theme
    else
        "${privilege[@]}" apt-get install --no-install-recommends \
        build-essential cmake pkg-config gettext dbus-daemon \
        extra-cmake-modules qt6-base-dev qt6-base-private-dev libqt6svg6-dev \
        libkf6archive-dev libkf6bookmarks-dev libkf6completion-dev \
        libkf6config-dev libkf6configwidgets-dev libkf6coreaddons-dev \
        libkf6crash-dev libkf6i18n-dev libkf6kio-dev libkf6threadweaver-dev \
        libkf6windowsystem-dev libkf6xmlgui-dev libkf6iconthemes-dev \
        libkf6parts-dev libkf6colorscheme-dev libkf6textwidgets-dev \
        libkf6widgetsaddons-dev libpoppler-qt6-dev libssl-dev
    fi
fi

command -v cmake >/dev/null || { echo 'CMake is missing. Install dependencies first (see --help).' >&2; exit 1; }
cmake -S "$repo_dir" -B "$build_dir" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DKDE_INSTALL_USE_QT_SYS_PATHS=OFF \
    "-DOKULAIR_QT_MAJOR=$qt_major" \
    -DBUILD_TESTING=OFF -DOKULAR_UI=desktop -DOKULAIR_AI=ON \
    "-DFORCE_NOT_REQUIRED_DEPENDENCIES=KF${qt_major}Wallet;KF${qt_major}DocTools;Qt${qt_major}Qml;TIFF;LibSpectre;KExiv2Qt${qt_major};DjVuLibre;EPub;Discount" \
    "-DCMAKE_DISABLE_FIND_PACKAGE_Qt${qt_major}TextToSpeech=ON" \
    "-DCMAKE_DISABLE_FIND_PACKAGE_KF${qt_major}Purpose=ON" \
    "-DCMAKE_DISABLE_FIND_PACKAGE_KF${qt_major}DocTools=ON"
cmake --build "$build_dir" --parallel "$jobs"
cmake --install "$build_dir"

# Keep the generated runtime environment with the installation, independent of
# the checkout. It supplies KDE data directories and Qt plugin search paths.
install -m 644 "$build_dir/prefix.sh" "$prefix/okulair-env.sh"
{
    printf '#!/usr/bin/env bash\nset -eo pipefail\n'
    printf 'source %q\n' "$prefix/okulair-env.sh"
    printf 'export OKULAIR_DESKTOP_FILE=org.okulair.OkulAIr\n'
    printf 'export RESOURCE_NAME=org.okulair.OkulAIr\n'
    printf 'if command -v dbus-run-session >/dev/null 2>&1; then\n'
    printf '    exec dbus-run-session -- %q "$@"\n' "$prefix/bin/okular"
    printf 'fi\n'
    printf 'exec %q "$@"\n' "$prefix/bin/okular"
} > "$prefix/bin/okulair"
chmod +x "$prefix/bin/okulair"

# Register the private-prefix installation with the desktop session.
# Desktop Entry Exec arguments have both a value escaping layer and a quoting layer.
# Keep percent signs literal so the path cannot be read as a field code.
exec_path=$(printf '%s' "$prefix/bin/okulair" | sed -e 's/\\/\\\\\\\\/g' -e 's/["$`]/\\\\&/g' -e 's/%/%%/g')
icon_path="$prefix/share/icons/hicolor/128x128/apps/okulair.png"
icon_path=${icon_path//\\/\\\\}
applications_dir="${XDG_DATA_HOME:-$HOME/.local/share}/applications"
mkdir -p "$applications_dir"
cat > "$applications_dir/org.okulair.OkulAIr.desktop" <<DESKTOP
[Desktop Entry]
Type=Application
Name=OkulAIr
Comment=Read and annotate documents with AI assistance
Exec="$exec_path" %U
Icon=$icon_path
Terminal=false
Categories=Office;Viewer;
StartupWMClass=org.okulair.OkulAIr
DESKTOP
printf '\nInstalled OkulAIr. Launch with:\n  %q /path/to/paper.pdf\n' "$prefix/bin/okulair"
