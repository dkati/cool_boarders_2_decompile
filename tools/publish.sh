#!/bin/sh
# make publish V=1.1.0: everything for a release on GitHub in one go.
#   1. checks: on main, nothing uncommitted (docs/TODO.md may be), the tag is new, gh is logged in
#   2. the number into VERSION, both programs built (make release) and tested (make test)
#   3. release notes: what is new since the last release, and the list of what the game has (README)
#   4. the commit "Version 1.1.0", the tag v1.1.0, both pushed, and the release with the zip
# make publish V=1.1.0 DRY=1 does 1 to 3 only and puts VERSION back: nothing is committed, pushed or published.
set -e
cd "$(dirname "$0")/.."
version=$1
dry=$2
fail() { echo "publish: $*"; exit 1; }

case "$version" in
'') fail "which version? make publish V=1.1.0 (now: $(tr -d ' \r\n' < VERSION))" ;;
*[!0-9.]* | .* | *. | *..*) fail "\"$version\" is not a version like 1.1.0" ;;
esac
tag="v$version"

# ---- 1. checks ----
[ "$(git rev-parse --abbrev-ref HEAD)" = main ] || fail "not on the branch main"
dirty=$(git status --porcelain --untracked-files=no | grep -v ' docs/TODO.md$' || true)
[ -z "$dirty" ] || fail "commit or put away these changes first:
$dirty"
git fetch -q origin main
[ "$(git rev-list --count HEAD..origin/main)" = 0 ] || fail "GitHub has commits that are not here: git pull first"
if git rev-parse -q --verify "refs/tags/$tag" > /dev/null || git ls-remote --exit-code --tags origin "refs/tags/$tag" > /dev/null 2>&1; then
    fail "the tag $tag is there already: choose another number"
fi
gh auth status > /dev/null 2>&1 || fail "gh is not logged in: run gh auth login"
last=$(git describe --tags --abbrev=0 --match 'v[0-9]*' 2> /dev/null || true)

# ---- 2. build and test ----
printf '%s\n' "$version" > VERSION
committed=
put_back() { [ -z "$committed" ] && git checkout -q -- VERSION; return 0; } # unless it is in the commit
trap put_back EXIT
make release
make test

# ---- 3. release notes ----
zip="release/cool_boarders_2_v$version.zip"
[ -f "$zip" ] || fail "no $zip"
notes=release/notes_$version.md
{
    echo "Cool Boarders 2 for Windows, version $version. There is no game data in here: you need your own disc of the US"
    echo "version. Unzip, put the .cue and .bin files of your disc into original_rom, start cb2.exe. The read-me in the zip"
    echo "says more."
    echo
    if [ -n "$last" ]; then
        echo "## New since $last"
        echo
        git log --no-merges --format='- %s' "$last..HEAD"
        echo
    fi
    echo "## What this version has"
    echo
    sed -n '/^\*\*Graphics\*\*/,/^\*\*Todo list/p' README.md | grep -v '^\*\*Todo list'
} > "$notes"
echo
echo "notes: $notes"

if [ -n "$dry" ]; then
    echo
    echo "DRY=1: nothing was committed, pushed or published. The zip and the notes are in release/."
    exit 0
fi

# ---- 4. publish ----
git add VERSION
git commit -q -m "Version $version"
committed=1
git tag -a "$tag" -m "Cool Boarders 2 $version"
git push -q origin main "$tag"
gh release create "$tag" "$zip" --title "Cool Boarders 2 $version" --notes-file "$notes"
echo
echo "published: $(gh release view "$tag" --json url -q .url)"
