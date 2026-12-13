#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
field="${1:-all}"
python3 - "$field" <<'PY'
import json
import sys

data = json.load(open("version.json", encoding="utf-8"))
field = sys.argv[1]
if field == "version":
    print(data["version"])
elif field == "code":
    print(data["versionCode"])
elif field == "tag":
    print(data["tag"])
elif field == "all":
    print(f'VERSION={data["version"]}')
    print(f'VERSION_CODE={data["versionCode"]}')
    print(f'TAG={data["tag"]}')
else:
    raise SystemExit(f"unknown version field: {field}")
PY
