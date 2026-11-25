#!/usr/bin/env bash
set -euo pipefail

# Cursor cloud environment for NiTTY.
# The Tailscale and netcat setup matches shark5060/crowdsec-web-ui.
# This is a C/CMake Windows terminal (Visual Studio 2022/2026). A Linux cloud
# VM cannot produce the official Windows binaries, so only connectivity tools
# plus a Unix toolchain are installed for git and source-level work.

if ! command -v tailscaled >/dev/null; then
  . /etc/os-release
  curl -fsSL "https://pkgs.tailscale.com/stable/ubuntu/${VERSION_CODENAME}.noarmor.gpg" | sudo tee /usr/share/keyrings/tailscale-archive-keyring.gpg >/dev/null
  curl -fsSL "https://pkgs.tailscale.com/stable/ubuntu/${VERSION_CODENAME}.tailscale-keyring.list" | sudo tee /etc/apt/sources.list.d/tailscale.list >/dev/null
  sudo apt-get update -qq
  sudo DEBIAN_FRONTEND=noninteractive apt-get install -y tailscale
fi

if ! command -v nc >/dev/null; then
  sudo DEBIAN_FRONTEND=noninteractive apt-get install -y netcat-openbsd
fi

if ! command -v cmake >/dev/null || ! command -v gcc >/dev/null; then
  sudo apt-get update -qq
  sudo DEBIAN_FRONTEND=noninteractive apt-get install -y build-essential cmake ninja-build pkg-config perl
fi
