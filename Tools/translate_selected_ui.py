#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Translate selected UI locale JSON files from en.json.

Uses Google Translate's public endpoint for developer-time generation only.
The application itself remains offline and reads static JSON files.
"""

from __future__ import annotations

import argparse
import json
import re
import time
import urllib.parse
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOC = ROOT / "HiScript" / "Localization"
BASE = json.loads((LOC / "en.json").read_text(encoding="utf-8-sig"))
TARGETS = {
    "zh-CN": "zh-CN",
    "hi": "hi",
    "es": "es",
    "fr": "fr",
    "ar": "ar",
    "bn": "bn",
    "pt-BR": "pt",
    "ur": "ur",
    "uz": "uz",
    "ky": "ky",
    "kk": "kk",
    "tg": "tg",
    "fa": "fa",
}
PLACEHOLDER_RE = re.compile(r"\{\d+\}")
DELIM = "\n<<<HISCRIPT_SPLIT>>>\n"


def protect(s: str):
    reps: list[tuple[str, str]] = []

    def repl(m):
        token = f"__PH{len(reps)}__"
        reps.append((token, m.group(0)))
        return token

    return PLACEHOLDER_RE.sub(repl, s), reps


def unprotect(s: str, reps):
    for token, val in reps:
        s = s.replace(token, val).replace(token.lower(), val)
    return s


def translate_chunk(texts: list[str], tl: str) -> list[str]:
    protected = []
    repl_sets = []
    for text in texts:
        p, reps = protect(text)
        protected.append(p)
        repl_sets.append(reps)
    joined = DELIM.join(protected)
    try:
        q = urllib.parse.urlencode(
            {"client": "gtx", "sl": "en", "tl": tl, "dt": "t", "q": joined}
        )
        url = "https://translate.googleapis.com/translate_a/single?" + q
        raw = urllib.request.urlopen(url, timeout=30).read().decode("utf-8")
        arr = json.loads(raw)
        translated = "".join(part[0] for part in arr[0] if part and part[0])
        parts = translated.split("<<<HISCRIPT_SPLIT>>>")
        if len(parts) != len(texts):
            # Some languages add spaces/newlines around the delimiter.
            parts = re.split(r"\s*<<<\s*HISCRIPT_SPLIT\s*>>>\s*", translated)
        if len(parts) != len(texts):
            return texts
        return [unprotect(part.strip(), reps) for part, reps in zip(parts, repl_sets)]
    except Exception:
        return texts


def translate_all(values: list[str], tl: str) -> list[str]:
    out: list[str] = []
    chunk_size = 35
    for i in range(0, len(values), chunk_size):
        out.extend(translate_chunk(values[i : i + chunk_size], tl))
        time.sleep(0.1)
    return out


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--codes", default=",".join(TARGETS.keys()))
    args = parser.parse_args()
    selected = [c.strip() for c in args.codes.split(",") if c.strip()]
    keys = list(BASE.keys())
    values = [BASE[k] for k in keys]
    for code in selected:
        tl = TARGETS[code]
        translated = translate_all(values, tl)
        data = {k: v for k, v in zip(keys, translated)}
        target = LOC / f"{code}.json"
        target.write_text(
            json.dumps(data, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
            encoding="utf-8-sig",
        )
        print(code, len(data))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
