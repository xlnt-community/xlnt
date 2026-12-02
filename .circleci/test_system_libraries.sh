#!/usr/bin/env bash
set -euo pipefail

if [[ $# -ne 2 || ( $1 != ON && $1 != OFF ) ]]; then
    echo "Usage: $0 ON|OFF INSTALL_PREFIX" >&2
    exit 2
fi

scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT
mkdir "$scratch/consumer"
install_prefix=$2

cat > "$scratch/consumer/CMakeLists.txt" <<'EOF'
cmake_minimum_required(VERSION 3.13)
project(xlnt_consumer LANGUAGES CXX)
find_package(Xlnt CONFIG REQUIRED)
add_executable(xlnt_consumer main.cpp)
target_link_libraries(xlnt_consumer PRIVATE xlnt::xlnt)
EOF
cat > "$scratch/consumer/main.cpp" <<'EOF'
#include <xlnt/xlnt.hpp>

int main()
{
    xlnt::workbook workbook;
    return workbook.active_sheet().title().empty();
}
EOF
cmake -S "$scratch/consumer" -B "$scratch/consumer-build" \
    -DXlnt_DIR="$install_prefix/lib/cmake/xlnt"
cmake --build "$scratch/consumer-build"
"$scratch/consumer-build/xlnt_consumer"

export PKG_CONFIG_PATH="$install_prefix/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
export LD_LIBRARY_PATH="$install_prefix/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
pkg_config_args=(--cflags --libs xlnt)
if [[ $1 == ON ]]; then
    pkg_config_args+=(--static)
fi
pkg_config_output=$(pkg-config "${pkg_config_args[@]}")
read -r -a pkg_config_flags <<< "$pkg_config_output"
"${CXX:-c++}" "$scratch/consumer/main.cpp" -o "$scratch/pkg-config-consumer" "${pkg_config_flags[@]}"
"$scratch/pkg-config-consumer"
