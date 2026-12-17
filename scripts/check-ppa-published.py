#!/usr/bin/env python3
import json
import sys
import urllib.request

URL = (
    "https://api.launchpad.net/1.0/~shadow-x78/+archive/ubuntu/ppa"
    "?ws.op=getPublishedSources&ws.size=300&exact_match=true"
)

UNPUBLISHABLE = {"Superseded", "Deleted", "Obsolete"}

def upstream_version(debian_version: str) -> str:
    return debian_version.split("~", 1)[0].split("-", 1)[0]

def main() -> int:
    if len(sys.argv) != 2:
        return 2
    version = sys.argv[1]
    try:
        with urllib.request.urlopen(URL, timeout=20) as response:
            data = json.load(response)
    except (OSError, ValueError):
        return 2
    statuses = [
        entry.get("status", "")
        for entry in data.get("entries", [])
        if entry.get("source_package_name") == "orbiscreen"
        and upstream_version(str(entry.get("source_package_version", ""))) == version
    ]
    if not statuses:
        return 1
    if "Published" in statuses:
        return 0
    if all(status in UNPUBLISHABLE for status in statuses):
        return 4
    return 3

if __name__ == "__main__":
    sys.exit(main())
