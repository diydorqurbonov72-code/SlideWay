#!/bin/bash
set -eu

exec > >(tee /tmp/sdk-install.log) 2>&1

SDK_ROOT="$HOME/android-sdk"
rm -rf "$SDK_ROOT"
mkdir -p "$SDK_ROOT/cmdline-tools"

echo "== download command line tools"
curl -fL --retry 3 -o /tmp/cmdline-tools.zip https://dl.google.com/android/repository/commandlinetools-linux-11076708_latest.zip
unzip -q /tmp/cmdline-tools.zip -d "$SDK_ROOT/cmdline-tools"
mv "$SDK_ROOT/cmdline-tools/cmdline-tools" "$SDK_ROOT/cmdline-tools/latest"

export ANDROID_HOME="$SDK_ROOT"
export ANDROID_SDK_ROOT="$SDK_ROOT"
SDKMANAGER="$SDK_ROOT/cmdline-tools/latest/bin/sdkmanager"

echo "== accept licenses"
yes | "$SDKMANAGER" --sdk_root="$SDK_ROOT" --licenses > /dev/null 2>&1 || true

echo "== install packages"
for PKG in "platform-tools" "platforms;android-33" "build-tools;33.0.2" "ndk;21.4.7075529" "cmake;3.10.2"; do
  echo "== package $PKG"
  if ! "$SDKMANAGER" --sdk_root="$SDK_ROOT" "$PKG" > /tmp/sdk-package.log 2>&1; then
    echo "FAILED_PACKAGE: $PKG"
    tr '\r' '\n' < /tmp/sdk-package.log | grep -av '^\[' | tail -40
    exit 1
  fi
done

echo "ANDROID_HOME=$SDK_ROOT" >> "$GITHUB_ENV"
echo "ANDROID_SDK_ROOT=$SDK_ROOT" >> "$GITHUB_ENV"
echo "$SDK_ROOT/cmdline-tools/latest/bin" >> "$GITHUB_PATH"
echo "== done"
