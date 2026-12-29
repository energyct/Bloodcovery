#!/usr/bin/env bash
set -euo pipefail

XWIN_VERSION="0.10.0"
XWIN_ARCHIVE="xwin-${XWIN_VERSION}-x86_64-unknown-linux-musl.tar.gz"
XWIN_URL="https://github.com/Jake-Shadle/xwin/releases/download/${XWIN_VERSION}/${XWIN_ARCHIVE}"
XWIN_SHA256="d870eb4b2f390878af6da1ccd3cf321d22fcb72720984853b4be732ae597fc88"
XWIN_SDK_DIR="${1:-/tmp/xwin/sdk}"
MARKER="${XWIN_SDK_DIR}/.xwin-ok-${XWIN_VERSION}-26100"

if [ ! -f "${MARKER}" ]; then
  WORK_DIR="$(mktemp -d "${RUNNER_TEMP:-/tmp}/xwin-bin.XXXXXX")"
  cleanup() {
    rm -rf "${WORK_DIR}"
    if [ ! -f "${MARKER}" ]; then
      rm -rf "${XWIN_SDK_DIR}"
    fi
  }
  trap cleanup EXIT

  curl -fsSL --retry 3 --retry-delay 5 "${XWIN_URL}" -o "${WORK_DIR}/${XWIN_ARCHIVE}"
  echo "${XWIN_SHA256}  ${WORK_DIR}/${XWIN_ARCHIVE}" | sha256sum -c -
  tar -xzf "${WORK_DIR}/${XWIN_ARCHIVE}" -C "${WORK_DIR}"

  XWIN_BIN="$(find "${WORK_DIR}" -type f -name xwin | head -n 1)"
  test -n "${XWIN_BIN}"
  chmod +x "${XWIN_BIN}"

  mkdir -p "${XWIN_SDK_DIR}"
  "${XWIN_BIN}" \
    --accept-license \
    --manifest-version 17 \
    --sdk-version 10.0.26100 \
    --arch x86_64 \
    --http-retry 3 \
    --temp \
    splat \
    --output "${XWIN_SDK_DIR}"

  rm -rf "${WORK_DIR}"
  trap - EXIT
fi

for pair in \
  "include:${XWIN_SDK_DIR}/sdk/Include" \
  "lib:${XWIN_SDK_DIR}/sdk/Lib" \
  ".:${XWIN_SDK_DIR}/sdk/include/10.0.26100.0" \
  ".:${XWIN_SDK_DIR}/sdk/lib/10.0.26100.0"
do
  target="${pair%%:*}"
  dst="${pair#*:}"
  if [ -d "${dst}" ] && [ ! -L "${dst}" ]; then
    echo "ERROR: ${dst} exists as a real directory; refusing to nest symlink" >&2
    exit 1
  fi
  ln -sfn "${target}" "${dst}"
done

for req in \
  "${XWIN_SDK_DIR}/crt/lib/x86_64/msvcrt.lib" \
  "${XWIN_SDK_DIR}/sdk/lib/ucrt/x86_64/ucrt.lib" \
  "${XWIN_SDK_DIR}/sdk/lib/um/x86_64/kernel32.lib" \
  "${XWIN_SDK_DIR}/sdk/include/um/windows.h"
do
  if [ ! -f "${req}" ]; then
    echo "ERROR: missing required xwin file: ${req}" >&2
    exit 1
  fi
done

touch "${MARKER}"
echo "XWIN_OK ${XWIN_SDK_DIR}"
