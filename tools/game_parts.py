#!/usr/bin/env python3
"""src/game.c includes its parts from src/game/*.c. "join" puts their text into src/game.c, for tools
that read only that file (make -f ps1.mk split); "restore" brings the file back."""
import os
import re
import sys

MAIN, KEPT = "src/game.c", "build/game.c.kept"

if sys.argv[1:] == ["join"]:
    text = open(MAIN, encoding="utf-8").read()
    os.makedirs("build", exist_ok=True)
    open(KEPT, "w", encoding="utf-8", newline="\n").write(text)
    text = re.sub(r'^#include "(game/\w+\.c)"$', lambda m: open("src/" + m[1], encoding="utf-8").read(), text, flags=re.M)
    open(MAIN, "w", encoding="utf-8", newline="\n").write(text)
elif sys.argv[1:] == ["restore"] and os.path.exists(KEPT):
    os.replace(KEPT, MAIN)
