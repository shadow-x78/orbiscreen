#!/usr/bin/env bash
# ─────────────────────────────────────────────
# Orbiscreen - Commit Message Policy Checker
# https://github.com/shadow-x78/orbiscreen
# ─────────────────────────────────────────────

set -euo pipefail

release_pattern='^orbiscreen \| v[0-9]+\.[0-9]+\.[0-9]+ \| (feat|fix|chore|docs|build|refactor|test): .+$'
change_pattern='^orbiscreen \| (feat|fix|chore|docs|build|refactor|test): .+$'

usage() {
    printf 'usage: %s --file <commit-msg-file>\n' "$0" >&2
    printf '       %s --range <git-rev-range>\n' "$0" >&2
    exit 2
}

validate_subject() {
    local subject="$1"
    if [[ "$subject" =~ $release_pattern || "$subject" =~ $change_pattern ]]; then
        return 0
    fi
    return 1
}

check_file() {
    local file="$1"
    local subject=""
    if [ ! -f "$file" ]; then
        printf 'commit-message: file not found: %s\n' "$file" >&2
        exit 2
    fi
    while IFS= read -r line; do
        case "$line" in
            ''|'#'*) continue ;;
        esac
        subject="$line"
        break
    done < "$file"
    if [ -z "$subject" ]; then
        printf 'commit-message: empty commit message\n' >&2
        exit 1
    fi
    if ! validate_subject "$subject"; then
        printf '::error::commit subject does not follow Orbiscreen convention: %s\n' "$subject" >&2
        printf 'Expected: orbiscreen | <type>: <summary>\n' >&2
        printf '      or: orbiscreen | vX.Y.Z | <type>: <summary>\n' >&2
        exit 1
    fi
}

check_range() {
    local range="$1"
    local failed=0
    local count=0
    while IFS= read -r line; do
        [ -n "$line" ] || continue
        local sha="${line%% *}"
        local subject="${line#* }"
        count=$((count + 1))
        if ! validate_subject "$subject"; then
            printf '::error commit %s does not follow Orbiscreen convention: %s\n' "${sha:0:7}" "$subject" >&2
            failed=1
        fi
    done < <(git log --no-merges --format='%H %s' "$range")
    if [ "$failed" -ne 0 ]; then
        exit 1
    fi
    if [ "$count" -eq 0 ]; then
        exit 0
    fi
}

case "${1:-}" in
    --file)
        [ "$#" -eq 2 ] || usage
        check_file "$2"
        ;;
    --range)
        [ "$#" -eq 2 ] || usage
        check_range "$2"
        ;;
    *)
        usage
        ;;
esac
