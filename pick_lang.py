#!/usr/bin/env python3
"""Pick a random programming language from CLI args, stdin, or a file."""

from __future__ import annotations

import argparse
import secrets
import sys
from pathlib import Path

DEFAULT_FILE = Path(__file__).resolve().parent / "languages.txt"


def parse_lines(lines: list[str]) -> list[str]:
    """Strip whitespace and ignore blank lines or '#' comments."""
    items: list[str] = []
    for raw in lines:
        line = raw.strip()
        if line and not line.startswith("#"):
            items.append(line)
    return items


def load_candidates(args: argparse.Namespace) -> tuple[list[str], Path | None]:
    """Load language candidates from positional args, stdin, or a file."""
    if args.languages:
        return [lang.strip() for lang in args.languages if lang.strip()], None

    if not sys.stdin.isatty():
        return parse_lines(sys.stdin.read().splitlines()), None

    file_path = Path(args.file) if args.file else DEFAULT_FILE
    if not file_path.exists():
        raise FileNotFoundError(f"Language list file not found: {file_path}")
    return parse_lines(file_path.read_text(encoding="utf-8").splitlines()), file_path


def comment_out_choice(file_path: Path, choice: str) -> None:
    """Comment out the first matching entry in file_path so it isn't picked again."""
    lines = file_path.read_text(encoding="utf-8").splitlines()
    updated: list[str] = []
    marked = False
    for raw in lines:
        if not marked and raw.strip() == choice:
            updated.append(f"# {raw.strip()} (used)")
            marked = True
        else:
            updated.append(raw)
    file_path.write_text("\n".join(updated) + "\n", encoding="utf-8")


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Randomly select your next Advent of Code language."
    )
    parser.add_argument(
        "languages",
        nargs="*",
        help="Optional list of languages (overrides stdin and --file).",
    )
    parser.add_argument(
        "-f",
        "--file",
        help=f"Path to a newline-separated language list (default: {DEFAULT_FILE.name}).",
    )
    parser.add_argument(
        "-x",
        "--exclude",
        action="append",
        default=[],
        help="Language to exclude (case-insensitive, repeatable).",
    )
    parser.add_argument(
        "--mark-used",
        action="store_true",
        help="Comment out the selected language in the input file.",
    )
    args = parser.parse_args()

    try:
        candidates, source_file = load_candidates(args)
    except FileNotFoundError as exc:
        print(exc, file=sys.stderr)
        return 1

    excluded = {item.strip().lower() for item in args.exclude}
    pool = [lang for lang in candidates if lang.lower() not in excluded]

    if not pool:
        print("No languages left to choose from.", file=sys.stderr)
        return 1

    choice = secrets.choice(pool)
    print(choice)

    if args.mark_used and source_file is not None:
        comment_out_choice(source_file, choice)

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
