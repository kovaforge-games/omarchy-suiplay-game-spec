#!/bin/bash
# Builds Pad Check and installs or updates it for the current user.
#   ./install.sh            install or update
#   ./install.sh --remove   remove the game (saves and settings stay)
set -euo pipefail
cd "$(dirname "$0")"

id=io.github.kovaforge_games.PadCheck
app=$HOME/Games/$id
menu=${XDG_DATA_HOME:-$HOME/.local/share}/applications

if [[ ${1:-} == --remove ]]; then
  rm -rf "$app" "$app.new"
  rm -f "$menu/$id.desktop"
  echo "Removed."
  exit
fi

# I3: build beside the installed game, then swap, so a failure changes nothing.
rm -rf "$app.new"
mkdir -p "$app.new" "$menu"
read -ra sdl <<<"$(pkg-config --cflags --libs sdl3)"
cc -O2 -march=x86-64-v3 -Wall -Wextra -o "$app.new/pad-check" main.c "${sdl[@]}"
if [[ -d $app ]]; then
  mv -T --exchange "$app.new" "$app" # one step, so there is always a whole game
  rm -rf "$app.new"
else
  mv -T "$app.new" "$app"
fi

cat >"$menu/$id.desktop" <<END
[Desktop Entry]
Type=Application
Name=Pad Check
Comment=Shows what the controller sends
Exec="$app/pad-check"
Icon=input-gaming
Categories=Game;
Terminal=false
StartupWMClass=$id
END
echo "Installed. Start Pad Check from the app menu."
