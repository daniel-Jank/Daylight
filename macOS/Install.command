#!/bin/zsh
set -eu
cd "$(dirname "$0")"
dest="$HOME/Applications"
mkdir -p "$dest"
target="$dest/Daylight.app"
if /usr/bin/pgrep -f '/Daylight[.]app/Contents/MacOS/applet' >/dev/null; then
 echo "请先从菜单栏 ◷ 退出日序，再重新运行 Install.command。"
 exit 1
fi
stage=$(/usr/bin/mktemp -d "$dest/.Daylight-build.XXXXXXXX")
build="$stage/Daylight.app"
/usr/bin/osacompile -l JavaScript -s -o "$build" "$PWD/Daylight.js"
plist="$build/Contents/Info.plist"
/usr/libexec/PlistBuddy -c "Set :LSUIElement true" "$plist" 2>/dev/null || /usr/libexec/PlistBuddy -c "Add :LSUIElement bool true" "$plist"
/usr/libexec/PlistBuddy -c "Set :CFBundleIdentifier local.daylight.timer" "$plist" 2>/dev/null || /usr/libexec/PlistBuddy -c "Add :CFBundleIdentifier string local.daylight.timer" "$plist"
/usr/libexec/PlistBuddy -c "Set :CFBundleShortVersionString 1.2" "$plist" 2>/dev/null || /usr/libexec/PlistBuddy -c "Add :CFBundleShortVersionString string 1.2" "$plist"
cp NOTICE.txt LICENSE-OpenSans.txt "$build/Contents/Resources/"
/usr/bin/codesign --force --sign - "$build"
/usr/bin/codesign --verify "$build"
if [[ -e "$target" ]]; then
 if ! /usr/bin/osadecompile "$target" 2>/dev/null | /usr/bin/grep -q 'local.daylight.timer.plist'; then
  echo "原目录有同名应用，无法确认是否为日序。新版本已生成在 $build，未覆盖原应用。"
  exit 1
 fi
 backup="$stage/Daylight-old.app"
 mv "$target" "$backup"
 echo "旧版备份位于 $backup"
fi
if ! mv "$build" "$target"; then
 if [[ -n "${backup:-}" && ! -e "$target" ]]; then mv "$backup" "$target"; fi
 exit 1
fi
rmdir "$stage" 2>/dev/null || true
/usr/bin/open "$target"
