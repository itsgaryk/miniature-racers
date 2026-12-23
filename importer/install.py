"""Lay out the files that the rebuilt game needs, taken from the player's own copy."""
import csv
import hashlib
import ntpath
import wave
from dataclasses import dataclass
from pathlib import Path

from .disc import RAW_SECTOR

FILE_LIST = Path(__file__).with_name("files.csv")
REGISTRY_FILE = "mm3.reg"
# The rebuilt game is a 32-bit program, so 64-bit Windows shows it the second key.
REGISTRY_KEYS = (r"HKEY_LOCAL_MACHINE\SOFTWARE\Toolbox Design\Micro Machines V3",
                 r"HKEY_LOCAL_MACHINE\SOFTWARE\WOW6432Node\Toolbox Design\Micro Machines V3")


@dataclass
class GameFile:
    source: str  # path on the disc
    target: str  # path in the folder that the game runs from
    size: int
    sha1: str


@dataclass
class Report:
    written: int
    missing: list  # source paths
    different: list
    music: int


def read_file_list(path=FILE_LIST):
    with open(path, newline="", encoding="utf-8") as file:
        return [GameFile(row["source"], row["target"], int(row["size"]), row["sha1"])
                for row in csv.DictReader(file)]


def install(source, output, files, with_music=True):
    """Copy the files, checking each one, and save the music tracks as WAV.

    A file that differs from the known release is reported and not written.
    """
    report = Report(0, [], [], 0)
    for file in files:
        data = source.read(file.source)
        if data is None:
            report.missing.append(file.source)
        elif len(data) != file.size or hashlib.sha1(data).hexdigest() != file.sha1:
            report.different.append(file.source)
        else:
            target = output / file.target
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
            report.written += 1
    if with_music:
        for track in source.music:
            write_music(track, output / "music" / f"track{track.number:02d}.wav")
            report.music += 1
    return report


def write_music(track, target):
    target.parent.mkdir(parents=True, exist_ok=True)
    with open(track.image, "rb") as image, wave.open(str(target), "wb") as wav:
        wav.setnchannels(2)
        wav.setsampwidth(2)
        wav.setframerate(44100)
        wav.setnframes((track.end - track.start) // 4)
        image.seek(track.start)
        remaining = track.end - track.start
        while remaining:
            data = image.read(min(remaining, RAW_SECTOR * 512))
            if not data:
                raise OSError(f"{track.image.name} ended early")
            wav.writeframesraw(data)
            remaining -= len(data)


def registry_text(windows_folder):
    """Return a .reg file that tells the game where its files are.

    The game joins file names straight onto these values, so they must end in a backslash.
    """
    folder = ntpath.join(windows_folder, "").replace("\\", "\\\\")
    lines = ["Windows Registry Editor Version 5.00", ""]
    for key in REGISTRY_KEYS:
        lines += [f"[{key}]", f'"Path"="{folder}"', f'"Drive"="{folder}"', ""]
    return "\r\n".join(lines)
