#!/usr/bin/env python3
"""
All repository checks of Display Warden in one script. Runs on GitHub for every push and pull request,
and on any PC with Python 3.8 or newer:

    python3 .github/check.py              (all checks)
    python3 .github/check.py --fix-bars   (rewrite the language bars, then check)

It ends with "All good" or names the checks that failed. Steps:

- repo:         no built files or layouts in the repository, no Windows user folders or private e-mail
                addresses, source files in plain ASCII.
- versions:     the version in src/version.h matches README.md, CHANGELOG.md and SECURITY.md.
- texts:        every language in src/strings.c has every text of src/strings.h, with the same
                placeholders (%s) as English.
- stats:        the "Project statistics" table in README.md is up to date (.github/project-stats.py --write).
- translations: every language has every translated doc and wiki page, made from the current English
                text (the checksum in its first line), and the language bars link all of them.
"""
import hashlib
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Languages of the docs and wiki, in the order of the language bar (by number of speakers, as in the
# other projects of the maintainer). English is the main version.
LANGS = [
    ("zh-Hans", "\u7b80\u4f53\u4e2d\u6587"),
    ("hi", "\u0939\u093f\u0928\u094d\u0926\u0940"),
    ("es", "Espa\u00f1ol"),
    ("ar", "\u0627\u0644\u0639\u0631\u0628\u064a\u0629"),
    ("fr", "Fran\u00e7ais"),
    ("bn", "\u09ac\u09be\u0982\u09b2\u09be"),
    ("pt", "Portugu\u00eas"),
    ("ru", "\u0420\u0443\u0441\u0441\u043a\u0438\u0439"),
    ("id", "Bahasa Indonesia"),
    ("ur", "\u0627\u0631\u062f\u0648"),
    ("de", "Deutsch"),
    ("ja", "\u65e5\u672c\u8a9e"),
    ("it", "Italiano"),
    ("pl", "Polski"),
    ("nl", "Nederlands"),
]
DOCS = ["README.md", "CONTRIBUTING.md", "SECURITY.md", "ACCESSIBILITY.md", "CODE_OF_CONDUCT.md"]
PAGES = ["Home", "FAQ", "Troubleshooting"]

errors = []


def fail(step, msg):
    errors.append(f"[{step}] {msg}")


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8", newline="") as f:
        return f.read().replace("\r\n", "\n")


def write(path, text):
    with open(os.path.join(ROOT, path), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def exists(path):
    return os.path.isfile(os.path.join(ROOT, path))


def tracked_files():
    try:
        out = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
        files = [f for f in out.splitlines() if f]
        if files:
            return files
    except (OSError, subprocess.CalledProcessError):
        pass
    result = []
    for base, dirs, names in os.walk(ROOT):
        dirs[:] = [d for d in dirs if d not in (".git", "build", "dist")]
        for n in names:
            result.append(os.path.relpath(os.path.join(base, n), ROOT).replace(os.sep, "/"))
    return result


# ---- repo ------------------------------------------------------------------------------------------
def check_repo():
    files = tracked_files()
    for f in files:
        if re.search(r"\.(exe|dll|obj|o|res|dat|zip|pyc)$", f, re.I):
            fail("repo", f"{f}: built files and saved layouts do not belong in the repository")
        if f.startswith(("build/", "dist/")):
            fail("repo", f"{f}: build output does not belong in the repository")
    text_ext = (".c", ".h", ".rc", ".sh", ".py", ".yml", ".yaml", ".md", ".manifest", ".txt")
    user_folder = re.compile(r"[A-Za-z]:\\+Users\\+(?!<|%|\.\.\.|Public\\|USERNAME|you\\|name\\)[^\\\s`\"']+", re.I)
    email = re.compile(r"[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}")
    allowed_mail = ("noreply@example.invalid", "noreply@github.com", "noreply@anthropic.com")
    for f in files:
        if not f.endswith(text_ext) or not exists(f):
            continue
        t = read(f)
        if f != ".github/check.py":
            for m in user_folder.finditer(t):
                fail("repo", f"{f}: a Windows user folder ({m.group(0)}), use %USERPROFILE% or C:\\Users\\<you>")
        for m in email.finditer(t):
            if m.group(0).lower() not in allowed_mail and not m.group(0).lower().endswith("@users.noreply.github.com"):
                fail("repo", f"{f}: an e-mail address ({m.group(0)})")
        if f.startswith(("src/", "tests/", ".github/")) or f.endswith((".sh", ".rc")):
            for n, line in enumerate(t.split("\n"), 1):
                if any(ord(c) > 127 for c in line):
                    fail("repo", f"{f}:{n}: not plain ASCII (write non-ASCII letters as \\x escapes)")
                    break


# ---- versions --------------------------------------------------------------------------------------
def version():
    m = re.search(r'^#define DW_VERSION\s+"(\d+\.\d+\.\d+)"', read("src/version.h"), re.M)
    return m.group(1) if m else None


def check_versions():
    v = version()
    if not v:
        fail("versions", "src/version.h: no DW_VERSION")
        return
    h = read("src/version.h")
    parts = v.split(".")
    for name, part in zip(("MAJOR", "MINOR", "PATCH"), parts):
        m = re.search(rf"^#define DW_VERSION_{name}\s+(\d+)", h, re.M)
        if not m or m.group(1) != part:
            fail("versions", f"src/version.h: DW_VERSION_{name} does not match {v}")
    if f'#define DW_VERSION_W     L"{v}"' not in h:
        fail("versions", f"src/version.h: DW_VERSION_W does not match {v}")
    readmes = ["README.md"] + [f"translations/{c}/README.md" for c, _ in LANGS]
    for r in readmes:
        if exists(r) and f"**Version {v}**" not in read(r):
            fail("versions", f"{r}: the line **Version {v}** is missing")
    m = re.search(r"^## (\d+\.\d+\.\d+)", read("CHANGELOG.md"), re.M)
    if not m or m.group(1) != v:
        fail("versions", f"CHANGELOG.md: the newest entry must be ## {v}")
    series = ".".join(parts[:2]) + ".x"
    for s in ["SECURITY.md"] + [f"translations/{c}/SECURITY.md" for c, _ in LANGS]:
        if exists(s) and f"| {series} |" not in read(s):
            fail("versions", f"{s}: the supported version {series} is missing in the table")


# ---- texts -----------------------------------------------------------------------------------------
def check_texts():
    header = read("src/strings.h")
    enum = re.search(r"typedef enum \{(.*?)\} DwString;", header, re.S)
    keys = [k for k in re.findall(r"\b(S_[A-Z_]+)\b", enum.group(1)) if k != "S_COUNT"] if enum else []
    if not keys:
        fail("texts", "src/strings.h: no texts found")
        return
    src = read("src/strings.c")
    blocks = re.findall(r'\{\s*"([A-Za-z-]+)",\s*LANG_\w+,\s*\{(.*?)\}\s*\}', src, re.S)
    if len(blocks) != len(re.findall(r'\{\s*"[^"]*",\s*LANG_\w+,', src)):
        fail("texts", "src/strings.c: a language block has a code this check cannot read (letters and - only)")
    if not blocks or blocks[0][0] != "en":
        fail("texts", "src/strings.c: English must be the first language")
        return

    def parse(body):
        out = {}
        for key, value in re.findall(r"\[(S_[A-Z_]+)\]\s*=\s*((?:L\"(?:[^\"\\]|\\.)*\"\s*)+),", body):
            out[key] = "".join(re.findall(r'L"((?:[^"\\]|\\.)*)"', value))
        return out

    english = parse(blocks[0][1])
    for code, body in blocks:
        texts = parse(body)
        for k in keys:
            if k not in texts:
                fail("texts", f"src/strings.c: language {code} has no {k}")
            elif re.findall(r"%[a-zA-Z]", texts[k]) != re.findall(r"%[a-zA-Z]", english.get(k, "")):
                fail("texts", f"src/strings.c: {code} {k} has other placeholders than English")
        for k in texts:
            if k not in keys:
                fail("texts", f"src/strings.c: {code} has {k}, which strings.h does not know")
    doc_codes = {"en"} | {c for c, _ in LANGS}
    for code, _ in blocks:
        if code not in doc_codes:
            fail("texts", f"src/strings.c: language {code} is not in LANGS of .github/check.py")


# ---- stats ---------------------------------------------------------------------------------------
def check_stats():
    import importlib.util
    spec = importlib.util.spec_from_file_location("stats", os.path.join(ROOT, ".github", "project-stats.py"))
    stats = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(stats)
    readme = read("README.md")
    m = re.search(r"<!-- stats -->.*?<!-- /stats -->", readme, re.S)
    if not m:
        fail("stats", "README.md: no <!-- stats --> section")
    elif m.group(0) != stats.section(stats.collect()):
        fail("stats", "README.md: the project statistics are not up to date (python3 .github/project-stats.py --write)")


# ---- translations ----------------------------------------------------------------------------------
def checksum(text):
    t = re.sub(r"<!-- languages -->.*?<!-- /languages -->\n?", "", text, flags=re.S)
    t = re.sub(r"<!-- stats -->.*?<!-- /stats -->\n?", "", t, flags=re.S)
    t = re.sub(r"\d+\.\d+\.\d+", "X.Y.Z", t)
    return hashlib.sha256(t.encode("utf-8")).hexdigest()[:16]


def bar(items):
    return "<!-- languages -->\n" + " \u00b7 ".join(
        f"**{label}**" if current else f"[{label}]({target})" for label, target, current in items
    ) + "\n<!-- /languages -->"


def doc_bar(doc, code):
    if code is None:
        return bar([("English", "", True)] + [(n, f"translations/{c}/{doc}", False) for c, n in LANGS])
    return bar([("English", f"../../{doc}", False)] + [(n, f"../{c}/{doc}", c == code) for c, n in LANGS])


def page_bar(page, code):
    if code is None:
        return bar([("English", "", True)] + [(n, f"{page}-{c}", False) for c, n in LANGS])
    return bar([("English", page, False)] + [(n, f"{page}-{c}", c == code) for c, n in LANGS])


BAR_RE = re.compile(r"<!-- languages -->\n(?:.*?\n)?<!-- /languages -->", re.S)


def check_bar(path, want, fix):
    t = read(path)
    m = BAR_RE.search(t)
    if not m:
        fail("translations", f"{path}: no language bar (<!-- languages --> ... <!-- /languages -->)")
    elif m.group(0) != want:
        if fix:
            write(path, t[:m.start()] + want + t[m.end():])
        else:
            fail("translations", f"{path}: the language bar is not up to date (run with --fix-bars)")


def check_translation(path, name, english, fix):
    if not exists(path):
        fail("translations", f"{path} is missing")
        return False
    first = read(path).split("\n", 1)[0]
    m = re.match(r"<!-- translation: (\S+) ([0-9a-f]{16}) -->$", first)
    if not m or m.group(1) != name:
        fail("translations", f"{path}: the first line must be <!-- translation: {name} <checksum> -->")
    elif m.group(2) != checksum(english):
        fail("translations", f"{path}: the English {name} changed since this translation was made "
                             f"(update it, then set the checksum to {checksum(english)})")
    return True


def check_translations(fix):
    for doc in DOCS:
        if not exists(doc):
            fail("translations", f"{doc} is missing")
            continue
        check_bar(doc, doc_bar(doc, None), fix)
        english = read(doc)
        for code, _ in LANGS:
            path = f"translations/{code}/{doc}"
            if check_translation(path, doc, english, fix):
                check_bar(path, doc_bar(doc, code), fix)
    for page in PAGES:
        path = f"wiki/{page}.md"
        if not exists(path):
            fail("translations", f"{path} is missing")
            continue
        check_bar(path, page_bar(page, None), fix)
        english = read(path)
        for code, _ in LANGS:
            tpath = f"wiki/{code}/{page}-{code}.md"
            if check_translation(tpath, f"{page}.md", english, fix):
                check_bar(tpath, page_bar(page, code), fix)


def main():
    fix = "--fix-bars" in sys.argv
    steps = [("repo", check_repo), ("versions", check_versions), ("texts", check_texts), ("stats", check_stats),
             ("translations", lambda: check_translations(fix))]
    for name, step in steps:
        before = len(errors)
        step()
        print(f"{name:13} {'ok' if len(errors) == before else 'FAILED'}")
    if errors:
        print()
        print("\n".join(errors))
        sys.exit(1)
    print("All good")


if __name__ == "__main__":
    main()
