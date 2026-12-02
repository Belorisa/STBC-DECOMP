"""Lead lists for naming TG framework placeholders from SWON's Placement Tool build.

Tesla_pt.exe (Secret Weapons Over Normandy's internal tool build, VC7.0, docs/evidence.md) keeps the
framework's trace and assert strings. Its Ghidra export (one line per function: entry, size, name,
called entries, the strings it references joined by " || ") gives, per SWON function, the TG
methods its messages name and the source file its asserts name. This tool sets those beside our
classes' placeholders (`Unknown<ADDR>` and `VirtualSlotNN` methods, `unknownNN` members) so a
pair can be checked by hand: the bytes never compare (VC7.0 against VC6), so a pair rests on the
message text, the function's place in its file and its call structure.

    python tools/swonpair.py classes              # classes both builds name, with counts
    python tools/swonpair.py class TGSoundManager  # SWON's named methods and members, our placeholders
    python tools/swonpair.py members TGSoundManager  # the Hungarian member names SWON's asserts show
    python tools/swonpair.py file TGTimerManager.cpp # SWON's functions attributed to one source file

The export's path is `--tsv`, else config/local_paths.json's "swon_funcs" (or STBC_PATH_SWON_FUNCS); the tool stops
with a message naming the key when the file isn't there.
"""

import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import localpaths  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TSV_KEY = 'swon_funcs'

NAME_RE = re.compile(r'\b(TG\w+)::(~?\w+)')
FILE_RE = re.compile(r'(?:^|[\\/ ])(TG\w+\.cpp|tg\w+\.cpp)\b', re.I)
MEMBER_RE = re.compile(r'\b(m_[a-z]+[A-Z]\w*|ms_[a-z]+[A-Z]\w*)')
PLACEHOLDER_RE = re.compile(r'\b(\w+)::(Unknown[0-9A-F]{6,8}|VirtualSlot\d+)\b')
DECL_RE = re.compile(r'\b(Unknown[0-9A-F]{6,8}|VirtualSlot\d+)\s*\(')
MEMBER_DECL_RE = re.compile(r'\b(unknown[0-9A-F]+)\s*(?:\[[^\]]*\])?\s*;')
CLASS_RE = re.compile(r'^\s*class\s+(\w+)\b[^;]*?\{', re.M)


def tsv_path(arg=None):
    """The export's path: `arg`, else the local path "swon_funcs"; None when neither names one."""
    return arg or localpaths.get(TSV_KEY)


def load_swon(path):
    funcs = []
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            parts = line.rstrip('\n').split('\t')
            if len(parts) < 5 or not parts[4]:
                continue
            entry, size, _, calls, strings = parts[:5]
            strs = strings.split(' || ')
            names = []
            for s in strs:
                for m in NAME_RE.finditer(s):
                    if (m.group(1), m.group(2)) not in names:
                        names.append((m.group(1), m.group(2)))
            files = sorted({m.group(1) for s in strs for m in FILE_RE.finditer(s)})
            members = sorted({m.group(1) for s in strs for m in MEMBER_RE.finditer(s)})
            funcs.append({'entry': int(entry, 16), 'size': int(size), 'calls': calls,
                          'strings': strs, 'names': names, 'files': files, 'members': members})
    return funcs


def class_bodies(text):
    """Yield (class name, body text) for each class definition in a header."""
    for m in CLASS_RE.finditer(text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            if text[i] == '{':
                depth += 1
            elif text[i] == '}':
                depth -= 1
            i += 1
        yield m.group(1), text[m.end():i]


def load_ours():
    """Our placeholders: {class: {'methods': set, 'members': set}}."""
    ours = {}
    src = os.path.join(ROOT, 'src')
    for dirpath, _, names in os.walk(src):
        for n in names:
            if not n.endswith(('.h', '.cpp')):
                continue
            with open(os.path.join(dirpath, n), encoding='latin-1') as f:
                text = f.read()
            for m in PLACEHOLDER_RE.finditer(text):
                ours.setdefault(m.group(1), {'methods': set(), 'members': set()})['methods'].add(m.group(2))
            if n.endswith('.h'):
                for cls, body in class_bodies(text):
                    entry = ours.setdefault(cls, {'methods': set(), 'members': set()})
                    entry['methods'].update(DECL_RE.findall(body))
                    entry['members'].update(MEMBER_DECL_RE.findall(body))
    return ours


def own_name(func):
    """The method a function's messages name as their own: the first named method."""
    return func['names'][0] if func['names'] else None


def cmd_classes(funcs, ours):
    swon = {}
    for f in funcs:
        for cls, meth in f['names']:
            swon.setdefault(cls, set()).add(meth)
    for cls in sorted(swon):
        mine = ours.get(cls)
        if mine is None:
            continue
        print('%-28s SWON methods %3d   our placeholders: methods %3d members %3d'
              % (cls, len(swon[cls]), len(mine['methods']), len(mine['members'])))


def cmd_class(funcs, ours, cls):
    print('SWON functions naming %s:' % cls)
    for f in funcs:
        meths = [m for c, m in f['names'] if c == cls]
        if meths:
            print('  0x%06X %5d  %s  %s' % (f['entry'], f['size'], ', '.join(sorted(set(meths))),
                                           ' '.join(f['files'])))
    cmd_members(funcs, cls)
    mine = ours.get(cls, {'methods': set(), 'members': set()})
    print('our placeholders: methods %s' % ', '.join(sorted(mine['methods'])))
    print('                  members %s' % ', '.join(sorted(mine['members'])))


def cmd_members(funcs, cls):
    stem = cls[2:] if cls.startswith('TG') else cls
    seen = {}
    for f in funcs:
        if not any(stem.lower() in x.lower() for x in f['files']) and not any(c == cls for c, _ in f['names']):
            continue
        for m in f['members']:
            seen.setdefault(m, []).append('0x%06X' % f['entry'])
    print('Hungarian members in %s\'s SWON functions:' % cls)
    for m in sorted(seen):
        print('  %-28s %s' % (m, ' '.join(seen[m][:6])))


def cmd_file(funcs, name):
    for f in funcs:
        if any(x.lower() == name.lower() for x in f['files']):
            print('0x%06X %5d  %s' % (f['entry'], f['size'], ' || '.join(f['strings'])[:220]))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('verb', choices=['classes', 'class', 'members', 'file'])
    ap.add_argument('arg', nargs='?')
    ap.add_argument('--tsv', help='the Ghidra export of Tesla_pt.exe (default: local path "%s")' % TSV_KEY)
    a = ap.parse_args(argv)
    if a.verb != 'classes' and not a.arg:
        ap.error('%s needs an argument' % a.verb)
    path = tsv_path(a.tsv)
    if not path or not os.path.isfile(path):
        print('no SWON export at %s: pass --tsv, or set "%s" in config/local_paths.json (or %s)'
              % (path or '(no path set)', TSV_KEY, localpaths.env_name(TSV_KEY)), file=sys.stderr)
        return 2
    funcs = load_swon(path)
    if a.verb == 'classes':
        cmd_classes(funcs, load_ours())
    elif a.verb == 'class':
        cmd_class(funcs, load_ours(), a.arg)
    elif a.verb == 'members':
        cmd_members(funcs, a.arg)
    else:
        cmd_file(funcs, a.arg)


if __name__ == '__main__':
    sys.exit(main())
