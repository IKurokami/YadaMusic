#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p .build
xcrun --sdk macosx swiftc -swift-version 5 -whole-module-optimization \
  YadaMusic/Core/*.swift Tests/CoreTests.swift -o .build/CoreTests
.build/CoreTests
plutil -lint Info.plist YadaMusic.xcodeproj/project.pbxproj
xcodebuild -project YadaMusic.xcodeproj -scheme YadaMusic \
  -configuration Debug -destination 'generic/platform=iOS Simulator' \
  -derivedDataPath .build/DerivedData CODE_SIGNING_ALLOWED=NO build
