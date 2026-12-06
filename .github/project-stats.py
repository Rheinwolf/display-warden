#!/usr/bin/env python3
"""
Project statistics of Display Warden: files, size, lines of code, texts, tests, docs, history.

    python3 .github/project-stats.py                 summary (with history), for the end of a work session
    python3 .github/project-stats.py --since v0.1.0  ... plus what is new since a commit or tag
    python3 .github/project-stats.py --markdown      the table for the README section "Project statistics"
    python3 .github/project-stats.py --write         write that table into README.md

Counts the files git knows (tracked plus new, not ignored). .github/check.py checks that the README table
is up to date.
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
START = "<!-- stats -->"
END = "<!-- /stats -->"


def git(*args):
    try:
        return subprocess.run(["git", "-C", ROOT, "-c", "core.quotepath=off", *args],
                              capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError):
        return ""


def files():
    out = git("ls-files", "-co", "--exclude-standard")
    names = sorted({f for f in out.splitlines() if f and os.path.isfile(os.path.join(ROOT, f))})
    if names:
        return names
    result = []
    for base, dirs, ns in os.walk(ROOT):
        dirs[:] = [d for d in dirs if d not in (".git", "build", "dist")]
        result += [os.path.relpath(os.path.join(base, n), ROOT).replace(os.sep, "/") for n in ns]
    return sorted(result)


def lines(f):
    with open(os.path.join(ROOT, f), encoding="utf-8", errors="replace") as h:
        return h.read().replace("\r\n", "\n").split("\n")[:-1] or [""]


def size(fs):
    return sum(os.path.getsize(os.path.join(ROOT, f)) for f in fs)


def n(x):
    return f"{x:,}"


def c_stats(fs):
    """Lines of code, comments and blank lines of C files, and the number of functions."""
    code = comment = blank = funcs = 0
    for f in fs:
        in_block = False
        for line in lines(f):
            s = line.strip()
            if in_block:
                comment += 1
                in_block = "*/" not in s
            elif not s:
                blank += 1
            elif s.startswith("/*"):
                comment += 1
                in_block = "*/" not in s
            elif s.startswith("//"):
                comment += 1
            else:
                code += 1
        funcs += len(re.findall(r"^[A-Za-z][\w \*]*\b(\w+)\([^;{]*\)\s*\n?\{", "\n".join(lines(f)), re.M))
    return code, comment, blank, funcs


def collect():
    fs = files()
    src = [f for f in fs if f.startswith("src/") and f.endswith((".c", ".h"))]
    tests = [f for f in fs if f.startswith("tests/")]
    checks = [f for f in fs if f.startswith(".github/") and f.endswith((".py", ".yml")) and "ISSUE_TEMPLATE" not in f]
    docs = [f for f in fs if f.endswith(".md") and not f.startswith(("translations/", "wiki/")) and "/" not in f]
    forms = [f for f in fs if "ISSUE_TEMPLATE" in f or f.endswith("pull_request_template.md")]
    wiki = [f for f in fs if f.startswith("wiki/") and f.count("/") == 1]
    trans = [f for f in fs if f.startswith("translations/") or (f.startswith("wiki/") and f.count("/") == 2)]
    images = [f for f in fs if f.endswith((".ico", ".png", ".jpg"))]
    strings = "\n".join(lines("src/strings.c")) if "src/strings.c" in fs else ""
    langs = len(re.findall(r'\{\s*"[A-Za-z-]+",\s*LANG_\w+,', strings))
    texts = len(re.findall(r"\[S_[A-Z_]+\]\s*=", strings))
    readme_words = len(re.findall(r"\w+", "\n".join(lines("README.md")))) if "README.md" in fs else 0
    code, comment, blank, funcs = c_stats([f for f in src if f.endswith(".c")])
    header_lines = sum(len(lines(f)) for f in src if f.endswith(".h"))
    return {
        "files": fs, "size": size(fs), "src": src, "code": code, "comment": comment, "blank": blank,
        "funcs": funcs, "headers": header_lines, "langs": langs, "texts": texts,
        "tests": tests, "test_lines": sum(len(lines(f)) for f in tests),
        "test_checks": sum("\n".join(lines(f)).count("CHECK(") - 1 for f in tests if f.endswith(".c")),
        "checks": checks, "check_lines": sum(len(lines(f)) for f in checks),
        "docs": docs, "doc_lines": sum(len(lines(f)) for f in docs + forms + wiki), "forms": forms,
        "wiki": wiki, "readme_words": readme_words,
        "trans": trans, "trans_lines": sum(len(lines(f)) for f in trans),
        "trans_langs": len({f.split("/")[1] for f in trans}),
        "images": images, "image_size": size(images),
    }


def markdown(s):
    per_lang = s["texts"] // s["langs"] if s["langs"] else 0
    rows = [
        ("Program", f"{n(s['code'] + s['comment'] + s['blank'])} lines of C in {len([f for f in s['src'] if f.endswith('.c')])} files: "
                    f"{n(s['code'])} lines of code in {s['funcs']} functions, {n(s['comment'])} lines of comments and "
                    f"{n(s['blank'])} blank lines, plus {n(s['headers'])} lines in {len([f for f in s['src'] if f.endswith('.h')])} headers"),
        ("Texts", f"{s['langs']} languages with {per_lang} texts each, {s['texts']} in all"),
        ("Tests", f"{s['test_checks']} checks in {n(s['test_lines'])} lines, run on Linux (with AddressSanitizer) and on Windows"),
        ("Checks", f"what GitHub runs on every push, the same as [`.github/check.py`](.github/check.py) on a PC: "
                   f"{n(s['check_lines'])} lines in {len(s['checks'])} files"),
        ("Documentation", f"{n(s['doc_lines'])} lines in {len(s['docs']) + len(s['forms']) + len(s['wiki'])} files, forms and wiki pages "
                          f"(the README alone has {n(s['readme_words'])} words); also in {s['trans_langs']} more "
                          f"{'language' if s['trans_langs'] == 1 else 'languages'} ({n(s['trans_lines'])} lines in {len(s['trans'])} files)"),
        ("Repository", f"{len(s['files'])} files, {round(s['size'] / 1024, -1):,.0f} KB"),
    ]
    out = ["| | |", "|---|---|"] + [f"| **{k}** | {v} |" for k, v in rows]
    return "\n".join(out)


def section(s):
    version = re.search(r'#define DW_VERSION\s+"([^"]+)"', "\n".join(lines("src/version.h")))
    v = version.group(1) if version else "?"
    return (f"{START}\n{markdown(s)}\n\n*As of v{v}. Counted by "
            f"[`.github/project-stats.py`](.github/project-stats.py).*\n{END}")


def write_readme():
    path = os.path.join(ROOT, "README.md")
    for _ in range(5):   # the table is part of the README, so its own size can change the numbers
        with open(path, encoding="utf-8", newline="") as h:
            t = h.read()
        new = re.sub(re.escape(START) + r".*?" + re.escape(END), lambda m: section(collect()), t, flags=re.S)
        if new == t:
            return
        with open(path, "w", encoding="utf-8", newline="\n") as h:
            h.write(new)


def summary(since):
    s = collect()
    print(markdown(s).replace("| ", "").replace(" |", "").replace("**", "").replace("|---|---|", "").strip())
    commits = git("rev-list", "--count", "HEAD").strip()
    tags = [t for t in git("tag", "--list", "v*").split() if t]
    first = git("log", "--reverse", "--format=%ad", "--date=format:%B %d, %Y").split("\n")[0]
    if commits:
        print(f"History: {commits} commits and {len(tags)} releases since {first}")
    if since:
        new = [f for f in git("diff", "--name-only", "--diff-filter=A", since).splitlines() if f]
        new += [f for f in git("ls-files", "-o", "--exclude-standard").splitlines() if f]
        print(f"New since {since}: {len(new)} files" + (": " + ", ".join(sorted(set(new))) if new else ""))


if __name__ == "__main__":
    if "--markdown" in sys.argv:
        print(section(collect()))
    elif "--write" in sys.argv:
        write_readme()
    else:
        since = sys.argv[sys.argv.index("--since") + 1] if "--since" in sys.argv else ""
        summary(since)
