#!/usr/bin/env python3

"""
Usage: python3 make_tutors.py OUTPUT_FILE

Build a primary store of move-tutors in the repository and what moves they teach.
"""

from itertools import chain

import glob
import json
import pathlib
import re
import sys
import typing

CONFIG_ENABLED_PAT = re.compile(r"^#define P_LEARNSET_HELPER_TEACHABLE\s+(?P<cfg_val>[^ ]*)", flags=re.MULTILINE)
INCFILE_HAS_TUTOR_PAT = re.compile(r"special ChooseMonForMoveTutor")
INCFILE_HAS_TUTOR_PAT2 = re.compile(r"chooseboxmon SELECT_PC_MON_MOVE_TUTOR")
INCFILE_MOVE_PAT = re.compile(r"setvar VAR_0x8005, (MOVE_[A-Z_]*)")
INCFILE_MOVE_PAT2 = re.compile(r"move_tutor (MOVE_[A-Z_]*)")

def enabled() -> bool:
    """
    Check if the user has explicitly enabled this opt-in helper.
    """
    with open("./include/config/pokemon.h", "r") as cfg_pokemon_fp:
        cfg_pokemon = cfg_pokemon_fp.read()
        cfg_defined = CONFIG_ENABLED_PAT.search(cfg_pokemon)
        return cfg_defined is not None and cfg_defined.group("cfg_val") in ("TRUE", "1")

def extract_repo_tutors() -> typing.Generator[str, None, None]:
    """
    Yield MOVE constants which are *likely* assigned to a move tutor. This isn't
    foolproof, but it's suitable.
    """
    for inc_fname in chain(glob.glob("./data/scripts/*.inc"), glob.glob("./data/maps/*/scripts.inc")):
        with open(inc_fname, "r") as inc_fp:
            incfile = inc_fp.read()
            if not INCFILE_HAS_TUTOR_PAT.search(incfile) and not INCFILE_HAS_TUTOR_PAT2.search(incfile):
                continue

            for move in INCFILE_MOVE_PAT.finditer(incfile):
                yield move.group(1)

            for move in INCFILE_MOVE_PAT2.finditer(incfile):
                yield move.group(1)

def dump_output(file, data):
    with open(file, "w") as fp:
        fp.write(data)

def main():
    if not enabled():
        quit()

    if len(sys.argv) < 2:
        print("Missing required arguments", file=sys.stderr)
        print(__doc__, file=sys.stderr)
        quit(1)

    OUTPUT_FILE = pathlib.Path(sys.argv[1])

    assert OUTPUT_FILE.parent.exists(), f"parent of {OUTPUT_FILE=} does not exist"

        # Sostituzioni personalizzate dei duplicati per Pokemon Trainer Red.
    replacements = [
        "MOVE_BIDE",
        "MOVE_FRUSTRATION",
        "MOVE_NATURAL_GIFT",
        "MOVE_RAGE",
        "MOVE_FIRE_PLEDGE",
        "MOVE_GRASS_PLEDGE",
        "MOVE_WATER_PLEDGE",
        "MOVE_X_SCISSOR",
        "MOVE_BURN_UP",
        "MOVE_HAPPY_HOUR",
        "MOVE_TRICK",
        "MOVE_ROOST",
        "MOVE_TRICK_ROOM",
        "MOVE_HEAL_BELL",
        "MOVE_HELPING_HAND",
    ]

    original_tutors = sorted(list(extract_repo_tutors()))
    seen = set()
    tutors_list = []
    replacement_index = 0

    for move in original_tutors:
        if move in seen:
            if replacement_index >= len(replacements):
                raise RuntimeError("Troppi duplicati nei tutor")
            tutors_list.append(replacements[replacement_index])
            replacement_index += 1
        else:
            seen.add(move)
            tutors_list.append(move)

    if replacement_index != len(replacements):
        raise RuntimeError("Numero duplicati tutor cambiato")

    if len(tutors_list) != len(set(tutors_list)):
        raise RuntimeError("Duplicati residui nei tutor")

    tutors_list.sort()
    new_tutors = json.dumps(tutors_list, indent=2)
    old_tutors = ""
    if OUTPUT_FILE.exists() and OUTPUT_FILE.is_file():
        with open(OUTPUT_FILE, "r") as fp:
            old_tutors = fp.read()

    dump_output(OUTPUT_FILE, new_tutors)

    if new_tutors != old_tutors:
        pathlib.Path("./tools/learnset_helpers/make_teachables.py").touch()

if __name__ == "__main__":
    main()
