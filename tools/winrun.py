#!/usr/bin/env python3
"""Drive the original Battery.exe under Wine on a hidden Xvfb display.

    tools/winrun.py start [ARGS...]   Xvfb + wine Battery.exe (installed by tools/install-game.sh)
    tools/winrun.py start --exe PATH [ARGS...]   the same with another build (the hybrid of
                                      tools/vc5/hybrid.py), copied into the game folder as Hybrid.exe
    tools/winrun.py stop              end the game, wineserver and the Xvfb this tool started
    tools/winrun.py status            what runs, the window id
    tools/winrun.py shot OUT.png      the game window (menu bar and frame included)
    tools/winrun.py shot OUT.png --root    the whole display
    tools/winrun.py key NAME [HOLD]   real key down, HOLD s (default 0.12), key up; X keysym names:
                                      Return Escape space Control_L Left Right Up Down F1 ...
    tools/winrun.py hold NAME SECS    the same, for walking or charging
    tools/winrun.py keys N1 N2 ...    one tap each, 0.25 s apart
    tools/winrun.py log [N]           last N lines of the game's own battery.log (default 30)
    tools/winrun.py wait SECS

Environment: WINRUN_DISPLAY (default :94). State lives in .work/winrun.json.
The Wine prefix is .work/wine (32-bit), the game in C:\\Games\\Battery there.
"""
import json
import os
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PREFIX = ROOT / ".work" / "wine"
GAMEDIR = PREFIX / "drive_c" / "Games" / "Battery"
STATE = ROOT / ".work" / "winrun.json"
DISPLAY = os.environ.get("WINRUN_DISPLAY", ":94")
TITLE = "^Battery Check( - .*)?$"  # " - <level title>" while a level runs


def env():
    e = dict(os.environ)
    e.update(DISPLAY=DISPLAY, WINEPREFIX=str(PREFIX), WINEARCH="win32",
             WINEDEBUG=os.environ.get("WINEDEBUG", "-all"))
    return e


def load():
    try:
        return json.loads(STATE.read_text())
    except (OSError, ValueError):
        return {}


def save(st):
    STATE.parent.mkdir(parents=True, exist_ok=True)
    STATE.write_text(json.dumps(st))


def alive(pid):
    try:
        os.kill(pid, 0)
        return True
    except (OSError, TypeError):
        return False


def xdo(*args, check=True):
    r = subprocess.run(["xdotool", *args], env=env(), capture_output=True, text=True)
    if check and r.returncode:
        raise SystemExit(f"xdotool {' '.join(args)}: {r.stderr.strip() or 'failed'}")
    return r.stdout.strip()


def window():
    out = xdo("search", "--name", TITLE, check=False)
    return out.split()[0] if out else None


def start(args):
    if not (GAMEDIR / "Battery.exe").exists():
        raise SystemExit("game not installed: run tools/install-game.sh")
    exe = "Battery.exe"
    if args[:1] == ["--exe"]:
        if len(args) < 2:
            raise SystemExit("--exe needs a path")
        shutil.copyfile(args[1], GAMEDIR / "Hybrid.exe")
        exe, args = "Hybrid.exe", args[2:]
    st = load()
    if alive(st.get("xvfb")) or alive(st.get("game")):
        raise SystemExit("already running (tools/winrun.py stop first)")
    lock = Path(f"/tmp/.X{DISPLAY.lstrip(':')}-lock")
    if lock.exists():
        raise SystemExit(f"display {DISPLAY} is taken ({lock}); set WINRUN_DISPLAY")
    xvfb = subprocess.Popen(["Xvfb", DISPLAY, "-screen", "0", "1024x768x24", "-nolisten", "tcp"],
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1.0)
    log = open(ROOT / ".work" / "wine.log", "w")
    game = subprocess.Popen(["wine", exe, *args], cwd=GAMEDIR, env=env(),
                            stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    save({"xvfb": xvfb.pid, "game": game.pid, "display": DISPLAY})
    for _ in range(60):
        time.sleep(0.5)
        w = window()
        if w:
            xdo("windowactivate", "--sync", w, check=False)
            print(f"running on {DISPLAY}, window {w}")
            return
    print("no game window after 30 s; see .work/wine.log and tools/winrun.py log")


def stop():
    st = load()
    subprocess.run(["wineserver", "-k"], env=env(), capture_output=True)
    for key in ("game", "xvfb"):
        pid = st.get(key)
        if alive(pid):
            try:
                os.killpg(pid, signal.SIGTERM)
            except OSError:
                pass
    STATE.unlink(missing_ok=True)
    print("stopped")


def focus():
    w = window()
    if not w:
        raise SystemExit("no game window (tools/winrun.py status)")
    xdo("windowactivate", "--sync", w, check=False)
    xdo("windowfocus", "--sync", w, check=False)
    return w


def key(name, hold):
    focus()
    xdo("keydown", name)
    time.sleep(hold)
    xdo("keyup", name)


def shot(out, root):
    out = Path(out)
    out.parent.mkdir(parents=True, exist_ok=True)
    target = "root" if root else (window() or "root")
    subprocess.run(["import", "-window", target, str(out)], env=env(), check=True)
    print(out)


def main(a):
    if not a:
        print(__doc__.strip())
        return 2
    cmd, rest = a[0], a[1:]
    if cmd == "start":
        start(rest)
    elif cmd == "stop":
        stop()
    elif cmd == "status":
        st = load()
        print(f"display {st.get('display', DISPLAY)}  xvfb {'up' if alive(st.get('xvfb')) else 'down'}"
              f"  game {'up' if alive(st.get('game')) else 'down'}  window {window() if alive(st.get('xvfb')) else None}")
    elif cmd == "shot":
        shot(rest[0], "--root" in rest)
    elif cmd == "key":
        key(rest[0], float(rest[1]) if len(rest) > 1 else 0.12)
    elif cmd == "hold":
        key(rest[0], float(rest[1]))
    elif cmd == "keys":
        for n in rest:
            key(n, 0.12)
            time.sleep(0.25)
    elif cmd == "log":
        n = int(rest[0]) if rest else 30
        lines = (GAMEDIR / "battery.log").read_text(errors="replace").splitlines()
        print("\n".join(lines[-n:]))
    elif cmd == "wait":
        time.sleep(float(rest[0]))
    else:
        print(__doc__.strip())
        return 2
    return 0


if __name__ == "__main__":
    if not shutil.which("xdotool") or not shutil.which("wine"):
        raise SystemExit("needs wine, Xvfb, xdotool, imagemagick (tools/setup.sh)")
    sys.exit(main(sys.argv[1:]))
