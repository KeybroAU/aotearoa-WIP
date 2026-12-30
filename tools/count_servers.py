#!/usr/bin/env python3
"""Count public DayZ servers running the Keybros mods, from the DZSA Launcher server list."""
import argparse
import csv
import datetime
import json
import pathlib
import sys
import urllib.request

URL = "https://dayzsalauncher.com/api/v1/launcher/servers/dayz"
IDS = pathlib.Path(__file__).with_name("keybros_workshop_ids.json")


def load_servers(source):
    if source:
        data = json.loads(pathlib.Path(source).read_text(encoding="utf-8"))
    else:
        request = urllib.request.Request(URL, headers={"User-Agent": "dayz-mod-counter"})
        with urllib.request.urlopen(request, timeout=60) as response:
            data = json.load(response)
    # An empty or changed reply must not be recorded as "nobody uses the mods".
    if not isinstance(data, dict) or data.get("status") != 0:
        raise ValueError("the server list did not report success")
    servers = data.get("result")
    if not isinstance(servers, list) or not servers:
        raise ValueError("the server list came back empty")
    return servers


def count(servers, ids):
    """Return ({mod id: matching servers}, servers running at least one)."""
    per_mod = {mod_id: [] for mod_id in ids}
    any_mod = []
    for server in servers:
        running = {str(mod.get("steamWorkshopId")) for mod in server.get("mods") or []}
        hits = running & per_mod.keys()
        for mod_id in hits:
            per_mod[mod_id].append(server)
        if hits:
            any_mod.append(server)
    return per_mod, any_mod


def players(servers):
    return sum(int(server.get("players") or 0) for server in servers)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--list", action="store_true", help="also print server names")
    parser.add_argument("--csv", help="add today's counts to this file")
    parser.add_argument("--file", help="read a saved server list instead of downloading it")
    args = parser.parse_args()

    ids = json.loads(IDS.read_text(encoding="utf-8"))
    try:
        servers = load_servers(args.file)
    except (OSError, ValueError) as error:
        sys.exit(f"Could not read the server list: {error}")

    per_mod, any_mod = count(servers, ids)
    rows = [(mod_id, name, per_mod[mod_id]) for mod_id, name in ids.items()]
    rows.append(("any", "Any Keybros mod", any_mod))
    print(f"{len(servers)} servers on the list")
    for _, name, matches in rows:
        print(f"{name}: {len(matches)} servers, {players(matches)} players online")
        if args.list:
            for server in matches:
                print(f"  {server.get('name')}")

    if args.csv:
        path = pathlib.Path(args.csv)
        new = not path.exists()
        with path.open("a", newline="", encoding="utf-8") as handle:
            writer = csv.writer(handle)
            if new:
                writer.writerow(["time_utc", "workshop_id", "mod", "servers", "players"])
            now = datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%d %H:%M")
            for mod_id, name, matches in rows:
                writer.writerow([now, mod_id, name, len(matches), players(matches)])


if __name__ == "__main__":
    main()
