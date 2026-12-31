#!/bin/bash
# Collects the source code of everything in the ready-made Wine package into release/wine-macos-x86_64-sources.tar.
# The licences (LGPL, GPL) require it to be offered next to the package. package.sh runs this.
set -euo pipefail
. "$(dirname "${BASH_SOURCE[0]}")/env.sh"
. "$ROOT/scripts/package-parts.sh"
die() { echo "ERROR: $*" >&2; exit 1; }
SRC="${WINE_GIT:-$ROOT/wine-src}"; OUT="$ROOT/release"; NAME=wine-macos-x86_64-sources; DL="$ROOT/cache/sources"
COMMIT="$(sed -n 's/^WINE_COMMIT=//p' "$ROOT/scripts/build-wine.sh")"
git -C "$SRC" cat-file -e "$COMMIT^{commit}" 2>/dev/null || die "Wine commit $COMMIT is not in $SRC"
mkdir -p "$OUT" "$DL"; STAGE="$(mktemp -d "$OUT/sources.XXXXXX")"; D="$STAGE/$NAME"
mkdir -p "$D/libraries" "$D/recipes" "$D/build"

# Fetch one library: the address and checksum come from the recipe Homebrew built the installed version with.
fetch() {
  local f="$1" recipe sum url file
  recipe="$(brew --prefix "$f")/.brew/$f.rb"; [ -f "$recipe" ] || die "no recipe for $f"
  ! grep -qE '^ *patch ' "$recipe" || die "Homebrew patches $f; add the patch to this script first"
  sum="$(sed -nE 's/^ *sha256 "([0-9a-f]{64})".*/\1/p' "$recipe" | head -1)"
  url="$(sed -nE 's/^ *url "(https[^"]+)".*/\1/p' "$recipe" | head -1)"; file="$f-$(basename "$url")"; file="${file/#$f-$f-/$f-}"
  if ! echo "$sum  $DL/$file" | shasum -a 256 -c --status 2>/dev/null; then
    for u in "$url" $(sed -nE 's/^ *mirror "(https[^"]+)".*/\1/p' "$recipe"); do
      curl -fsSL --connect-timeout 15 --max-time 300 -o "$DL/$file" "$u" && echo "$sum  $DL/$file" | shasum -a 256 -c --status && break
    done
  fi
  echo "$sum  $DL/$file" | shasum -a 256 -c --status || die "could not get the right source of $f"
  cp "$DL/$file" "$D/libraries/"; cp "$recipe" "$D/recipes/"; echo "  $file"
}
echo "Collecting source code ..."
pids=(); for f in $PARTS; do fetch "$f" & pids+=($!); done
for p in "${pids[@]}"; do wait "$p" || die "a download failed, see above"; done

git -C "$SRC" archive --prefix="wine-$COMMIT/" "$COMMIT" | xz -T0 -6 > "$D/wine-$COMMIT.tar.xz"
cp "$ROOT/LICENSE" "$D/"; cp -R "$ROOT/wine-patches" "$D/"; cp "$ROOT"/scripts/{build-wine,package,package-parts,collect-sources,env}.sh "$D/build/"
cat > "$D/README.txt" <<T
Source code for wine-macos-x86_64.tar.xz (sha256 $(cut -d' ' -f1 "$OUT/wine-macos-x86_64.tar.xz.sha256"))

wine-$COMMIT.tar.xz   Wine, unchanged
wine-patches/   the changes to Wine; apply them in order with "git apply"
libraries/      the bundled libraries and tools, unchanged, as downloaded from their projects
recipes/        the Homebrew recipes they were built with
build/          the scripts that build Wine and make the package

Homebrew adds no patches to these versions. MoltenVK's recipe names the exact revisions of the Khronos parts it includes
(Apache 2.0 and MIT licences).
T
tar -C "$STAGE" --uid 0 --gid 0 --uname root --gname wheel -cf "$OUT/$NAME.tar" "$NAME"
(cd "$OUT" && shasum -a 256 "$NAME.tar" > "$NAME.tar.sha256"); rm -rf "$STAGE"
ls -lh "$OUT/$NAME.tar"
