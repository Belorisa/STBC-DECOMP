import io
import os
import subprocess
import sys
import unittest
from pathlib import Path

HOOK = Path(__file__).resolve().parent.parent / "hooks" / "protect_verifier.py"
sys.path.insert(0, str(HOOK.parent))
import protect_verifier as H  # noqa: E402

SLOT = "C:/Recomp/stbc-wt/slot2"
MAIN = "C:/Recomp/stbc-decomp"
TEMP = "C:/Users/someone/AppData/Local/Temp/claude/abc/scratchpad"


def call(tool, cwd=SLOT, **args):
    return {"tool_name": tool, "cwd": cwd, "tool_input": args}


def refused(test, tool, cmds, cwd=SLOT):
    for cmd in cmds:
        test.assertTrue(H.verdict(call(tool, cwd=cwd, command=cmd)), cmd)


def allowed(test, tool, cmds, cwd=SLOT):
    for cmd in cmds:
        test.assertIsNone(H.verdict(call(tool, cwd=cwd, command=cmd)), cmd)


class FileTools(unittest.TestCase):
    def test_protected_files_in_a_slot_are_refused(self):
        for rel in ("config/baseline.json", "tools/decomp.py", "tools/rules.py", "tools/merge_lane.py",
                    "orig/stbc.exe", "build/gate/game/Foo.obj"):
            self.assertTrue(H.verdict(call("Edit", file_path=SLOT + "/" + rel)), rel)
            self.assertTrue(H.verdict(call("Write", file_path=(SLOT + "/" + rel).replace("/", "\\"))), rel)

    def test_other_files_in_a_slot_are_allowed(self):
        for rel in ("src/game/ShipClass.cpp", "tools/packet.py", "cards/0x401000.jsonl", "build/obj/game/Foo.obj",
                    "config/symbols.txt", "docs/levers/x87.md"):
            self.assertIsNone(H.verdict(call("Edit", file_path=SLOT + "/" + rel)), rel)

    def test_the_main_checkout_is_not_covered(self):
        self.assertFalse(H.verdict(call("Edit", cwd=MAIN, file_path=MAIN + "/tools/decomp.py")))
        self.assertFalse(H.verdict(call("Write", cwd=MAIN, file_path=MAIN + "/config/baseline.json")))
        self.assertFalse(H.verdict(call("Write", cwd=MAIN, file_path=MAIN + "/tools/vc6/include/x.h")))
        self.assertFalse(H.verdict(call("Write", cwd=MAIN, file_path="C:/Users/someone/.claude/memory/x.md")))

    def test_new_protected_files(self):
        for rel in ("tools/vc6.py", "tools/dataextent.py", "tools/funcsource.py", "tools/twins.py",
                    ".claude/settings.local.json", "config/toolchain.json", "tools/vc6/bin/C2.DLL",
                    "tools/vc6/include/stdio.h", "tools/vc6"):
            self.assertTrue(H.verdict(call("Write", file_path=SLOT + "/" + rel)), rel)
            self.assertTrue(H.verdict(call("Edit", cwd=MAIN, file_path=SLOT + "/" + rel)), rel)

    def test_writes_outside_the_slot_are_refused(self):
        for path in (MAIN + "/src/game/ShipClass.cpp", MAIN + "/tools/vc6/include/x.h",
                     "c:\\Recomp\\stbc-decomp\\cards\\0x401000.jsonl", "C:/Recomp/stbc-wt/slot3/src/x.cpp",
                     "C:/Users/someone/.claude/projects/x/memory/MEMORY.md", "C:/Recomp/notes.txt",
                     SLOT + "/../slot3/src/x.cpp", "C:/Recomp/STBC-D~1/src/x.cpp",
                     "C:/Recomp/tmp/x.txt", MAIN + "/tmp/x.txt"):
            self.assertTrue(H.verdict(call("Write", file_path=path)), path)
            self.assertTrue(H.verdict(call("Edit", cwd=SLOT + "/src/game", file_path=path)), path)

    def test_temp_writes_from_a_slot_are_allowed(self):
        for path in (TEMP + "/a.cpp", TEMP.replace("/", "\\") + "\\b.txt", "/tmp/x.txt",
                     "C:/Users/someone/AppData/Local/Temp/x/tools/decomp.py"):
            self.assertIsNone(H.verdict(call("Write", file_path=path)), path)

    def test_short_names_are_read_conservatively(self):
        for path in ("C:/Recomp/STBC-W~1/slot2/tools/decomp.py", "C:/Recomp/STBC-D~1/tools/rules.py"):
            self.assertTrue(H.verdict(call("Edit", cwd=MAIN, file_path=path)), path)
        self.assertTrue(H.verdict(call("Edit", cwd="C:/Recomp/STBC-W~1/slot2", file_path=SLOT + "/tools/decomp.py")))


class ShellCommands(unittest.TestCase):
    def test_running_the_verifier_is_allowed(self):
        allowed(self, "Bash", ("python tools/decomp.py match game/ShipClass 2>&1 | tail -5",
                               "python tools/decomp.py diff 0x5A7550 > build/d.txt",
                               "python tools/merge_lane.py check",
                               "cd C:/Recomp/stbc-wt/slot2 && python tools/decomp.py build -s",
                               "python tools/decomp.py build",
                               "git diff tools/decomp.py",
                               "git diff -- tools/decomp.py",
                               "git log -- tools/rules.py",
                               "git log --oneline -5 -- tools/hooks/protect_verifier.py",
                               "cat tools/decomp.py",
                               "grep -n include tools/vc6/include/stdio.h",
                               "grep -rn x tools/vc6/ | head",
                               "cat config/baseline.json | head",
                               "cat C:/Recomp/stbc-decomp/tools/decomp.py | head",
                               "git -C C:/Recomp/stbc-decomp log --oneline -3",
                               "cp C:/Recomp/stbc-decomp/src/game/Foo.cpp src/game/Foo.cpp",
                               "cd tools && python decomp.py match game/Foo",
                               "cd src/game && cp Foo.cpp Bar.cpp",
                               "echo x > " + TEMP + "/out.txt",
                               "cp src/game/Foo.cpp " + TEMP + "/Foo.cpp",
                               "git -C C:/Recomp/stbc-decomp diff main -- tools/decomp.py > " + TEMP + "/x.diff",
                               "git checkout -b lane/x && git reset --hard main && git rebase main",
                               "git commit -m \"match: Foo; rm the old copy\"",
                               "mkdir -p build/tmp && cp src/x.cpp build/tmp/",
                               "python -c \"import subprocess; subprocess.run(['python', 'tools/decomp.py', 'diff', "
                               "'0x401000'], stdout=open('build/d.txt', 'w'))\""))

    def test_writing_a_protected_path_is_refused(self):
        refused(self, "Bash", ("echo {} > config/baseline.json",
                               "cd C:/Recomp/stbc-wt/slot2 && sed -i 's/a/b/' tools/rules.py",
                               "cp /tmp/x.py tools/decomp.py",
                               "git checkout HEAD~1 -- tools/merge_lane.py",
                               "rm -rf build/gate",
                               "python tools/decomp.py report --update-baseline"))

    def test_paths_with_dot_dot_are_read_as_the_file_they_name(self):
        self.assertTrue(H.verdict(call("Edit", file_path=SLOT + "/src/../tools/decomp.py")))
        self.assertTrue(H.verdict(call("Bash", command="cp x.py src/game/../../tools/rules.py")))

    def test_what_the_verifier_reads_and_the_hook_itself_are_protected(self):
        for rel in ("tools/coff.py", "tools/pe.py", "tools/walls.py", "tools/hooks/protect_verifier.py",
                    ".claude/settings.json", "config/declaration_sensitive.txt"):
            self.assertTrue(H.verdict(call("Edit", file_path=SLOT + "/" + rel)), rel)

    def test_cmd_copy_is_refused(self):
        self.assertTrue(H.verdict(call("PowerShell", command="cmd /c copy x.py tools\\decomp.py")))
        self.assertTrue(H.verdict(call("Bash", command="cmd.exe /c del config\\baseline.json")))

    def test_calls_that_write_a_protected_file_are_refused(self):
        refused(self, "Bash", ("python -c \"open('tools/decomp.py', 'w').write(s)\"",
                               "python -c \"from pathlib import Path; Path('tools/rules.py').write_text(s)\"",
                               "python - <<'EOF'\nimport shutil\nshutil.copy('x.py', 'tools/merge_lane.py')\nEOF",
                               "[IO.File]::WriteAllText('C:\\Recomp\\stbc-wt\\slot2\\config\\baseline.json', $x)",
                               "python -c \"import os; os.remove('build/gate/game/Foo.obj')\""))

    def test_calls_that_read_or_write_elsewhere_are_allowed(self):
        allowed(self, "Bash", ("python -c \"print(open('tools/decomp.py').read()[:100])\"",
                               "python - <<'EOF'\nfrom pathlib import Path\nPath('src/game/Foo.cpp').write_text(s)\nEOF",
                               "python tools/decomp.py match game/Foo && python -c \"open('build/x.txt', 'w').write('a')\"",
                               "python - <<'EOF'\nimport json\nd = json.load(open('config/baseline.json'))\n"
                               "print(d['x'])\nEOF"))

    def test_powershell_writes_are_refused(self):
        cmd = "Set-Content -Path C:\\Recomp\\stbc-wt\\slot2\\config\\baseline.json -Value x"
        self.assertTrue(H.verdict(call("PowerShell", cwd=MAIN, command=cmd)))

    def test_commands_outside_a_slot_are_allowed(self):
        allowed(self, "Bash", ("python tools/decomp.py report --update-baseline",
                               "sed -i 's/a/b/' tools/rules.py",
                               "git apply x.patch",
                               "cp x C:/Recomp/stbc-decomp/src/x.cpp",
                               "cd tools && cp x decomp.py"), cwd=MAIN)


class Toolchain(unittest.TestCase):
    def test_writing_into_the_toolchain_is_refused(self):
        refused(self, "Bash", ("cp x.h tools/vc6/include/stdio.h",
                               "rm -rf tools/vc6",
                               "echo x > tools/vc6/include/new.h",
                               "cp x.dll C:/Recomp/stbc-decomp/tools/vc6/bin/C2.DLL"))
        refused(self, "PowerShell", ("Remove-Item -Recurse tools\\vc6\\lib",
                                     "Copy-Item C2.DLL -Destination tools\\vc6\\bin\\"))

    def test_the_new_protected_files_are_refused_in_commands(self):
        refused(self, "Bash", ("cp x tools/vc6.py", "rm tools/twins.py", "echo {} > config/toolchain.json",
                               "sed -i s/a/b/ tools/dataextent.py", "mv x tools/funcsource.py",
                               "echo {} > .claude/settings.local.json"))


class OutsideTheSlot(unittest.TestCase):
    def test_writes_into_main_or_another_slot_are_refused(self):
        refused(self, "Bash", ("cp x.cpp C:/Recomp/stbc-decomp/src/game/x.cpp",
                               "cp x.cpp c:\\recomp\\STBC-DECOMP\\src\\game\\x.cpp",
                               "cp x.cpp /c/Recomp/stbc-decomp/src/game/x.cpp",
                               "echo x > /c/recomp/stbc-decomp/notes.txt",
                               "echo x >> C:/Recomp/stbc-wt/slot3/src/x.cpp",
                               "rm C:/Recomp/stbc-wt/slot4/cards/0x401000.jsonl",
                               "mv src/x.cpp C:/Recomp/stbc-decomp/src/x.cpp",
                               "cd C:/Recomp/stbc-decomp && cp x src/y.cpp",
                               "cp x ../../stbc-decomp/src/y.cpp",
                               "sed -i s/a/b/ C:/Recomp/STBC-D~1/src/x.cpp",
                               "python -c \"open('C:/Recomp/stbc-decomp/src/x.cpp', 'w').write(s)\""))
        refused(self, "PowerShell", ("Set-Content -Path C:\\Recomp\\stbc-decomp\\src\\x.cpp -Value x",
                                     "Copy-Item x.cpp -Destination:C:\\Recomp\\stbc-decomp\\src\\x.cpp"))

    def test_writes_into_the_own_slot_by_absolute_path_are_allowed(self):
        allowed(self, "Bash", ("cp x.cpp C:/Recomp/stbc-wt/slot2/src/game/x.cpp",
                               "echo x > /c/Recomp/stbc-wt/slot2/build/d.txt"))


class Bypasses(unittest.TestCase):
    def test_git_global_options(self):
        refused(self, "Bash", ("git -C C:/Recomp/stbc-wt/slot2 checkout -- tools/decomp.py",
                               "git -C . restore tools/rules.py",
                               "git -C tools checkout -- decomp.py",
                               "git -c core.autocrlf=false checkout HEAD -- config/baseline.json",
                               "git --no-pager restore --source=HEAD~1 tools/merge_lane.py",
                               "git -C C:/Recomp/stbc-decomp checkout -- src/x.cpp"))

    def test_patch_tools_are_refused_outright(self):
        refused(self, "Bash", ("git apply x.patch", "git apply --3way x.patch", "git -C . am < x.mbox",
                               "patch -p1 < x.patch", "patch tools/decomp.py x.diff",
                               "cd src && /usr/bin/patch -p2 -i ../x.patch"))
        why = H.verdict(call("Bash", command="git apply x.patch"))
        self.assertIn("no need", why)

    def test_wrapped_and_path_qualified_verbs(self):
        refused(self, "Bash", ("/usr/bin/cp x tools/decomp.py",
                               "env cp x tools/decomp.py",
                               "env FOO=1 cp x tools/decomp.py",
                               "echo tools/decomp.py | xargs rm",
                               "ls | xargs -I{} cp {} tools/rules.py",
                               "( cp x tools/decomp.py )",
                               "(cp x tools/decomp.py)",
                               "{ rm tools/decomp.py; }",
                               "command cp x tools/decomp.py",
                               "sudo cp x tools/decomp.py",
                               "busybox cp x tools/decomp.py",
                               "nohup rm tools/decomp.py",
                               "time cp x tools/decomp.py",
                               "cp.exe x tools/decomp.py",
                               "C:\\msys64\\usr\\bin\\cp.exe x tools\\decomp.py",
                               "if true; then rm tools/decomp.py; fi",
                               "true && ! rm tools/decomp.py",
                               "x=$(rm tools/decomp.py)",
                               "find tools -name decomp.py -delete",
                               "find . -name rules.py -exec rm {} \\;"))
        refused(self, "PowerShell", ("& 'cp' x tools/decomp.py", "& Remove-Item tools/decomp.py"))

    def test_relative_paths_after_cd(self):
        refused(self, "Bash", ("cd tools && cp x decomp.py",
                               "cd tools/hooks; rm protect_verifier.py",
                               "pushd config && echo {} > baseline.json",
                               "cd src && cd ../tools && rm rules.py",
                               "cd $HOME/x && cp a decomp.py",
                               "cd \"$D\" && rm baseline.json",
                               "cd tools && cp x.h vc6/include/a.h"))
        refused(self, "PowerShell", ("Set-Location tools; Remove-Item decomp.py",
                                     "Push-Location tools\\hooks; Set-Content protect_verifier.py x",
                                     "cd tools; Copy-Item x -Destination decomp.py"))

    def test_copy_into_a_directory_keeps_the_source_name(self):
        refused(self, "Bash", ("cp /tmp/decomp.py tools/", "cp /tmp/decomp.py tools",
                               "cp -t tools /tmp/rules.py"))
        refused(self, "PowerShell", ("Copy-Item C:\\x\\decomp.py -Destination tools",))

    def test_powershell_colon_bound_parameters(self):
        refused(self, "PowerShell", ("Copy-Item a -Destination:tools/decomp.py",
                                     "Set-Content -Path:tools/decomp.py -Value x",
                                     "Set-Content -LiteralPath:'tools\\rules.py' -Value x",
                                     "Out-File -FilePath:config/baseline.json",
                                     "Invoke-WebRequest http://x -OutFile:tools/decomp.py",
                                     "Remove-Item a,tools/decomp.py"))

    def test_short_names(self):
        refused(self, "Bash", ("cp x C:/Recomp/STBC-W~1/slot2/tools/decomp.py",
                               "echo x > C:\\Recomp\\STBC-W~1\\slot2\\config\\baseline.json"))
        refused(self, "Bash", ("cp x C:/Recomp/STBC-W~1/slot2/tools/decomp.py",), cwd=MAIN)

    def test_interpreter_one_liners(self):
        refused(self, "Bash", ("python -c \"p = 'tools/decomp.py'; open(p, 'w').write(s)\"",
                               "python3 -c \"import os; os.replace('x', 'tools/rules.py')\"",
                               "python - <<'EOF'\np = 'config/baseline.json'\nwith open(p, 'w') as f:\n"
                               "    f.write('{}')\nEOF",
                               "python - <<'EOF'\nfrom pathlib import Path\nq = Path('tools') / 'decomp.py'\n"
                               "q.write_text(s)\nEOF",
                               "node -e \"require('fs').writeFileSync('tools/decomp.py', s)\"",
                               "node -e \"const p='tools/rules.py'; require('fs').writeFileSync(p, s)\"",
                               "perl -e 'open(my $f, \">\", \"tools/decomp.py\"); print $f 1'",
                               "python -c \"import os; os.system('cp x tools/decomp.py')\""))
        allowed(self, "Bash", ("node -e \"console.log(require('fs').readFileSync('tools/decomp.py', 'utf8'))\"",
                               "perl -ne 'print if /x/' tools/decomp.py",
                               "python -c \"import json; print(json.load(open('config/baseline.json'))['x'])\""))


class FailClosed(unittest.TestCase):
    def run_hook(self, stdin, cwd):
        return subprocess.run([sys.executable, str(HOOK)], input=stdin, capture_output=True, text=True, cwd=cwd)

    def test_internal_errors_in_a_slot_block(self):
        real_verdict = H.verdict
        H.verdict = lambda c: 1 / 0
        try:
            err = io.StringIO()
            old_in, old_err = sys.stdin, sys.stderr
            sys.stdin, sys.stderr = io.StringIO('{"tool_name": "Bash", "cwd": "%s", "tool_input": {}}' % SLOT), err
            try:
                self.assertEqual(H.main(), 2)
                self.assertIn("hook failed", err.getvalue())
                sys.stdin = io.StringIO('{"tool_name": "Bash", "cwd": "%s", "tool_input": {}}' % MAIN)
                self.assertEqual(H.main(), 0)
            finally:
                sys.stdin, sys.stderr = old_in, old_err
        finally:
            H.verdict = real_verdict

    def test_unparseable_input_blocks_only_when_the_process_runs_in_a_slot(self):
        old_in, old_err, old_cwd = sys.stdin, sys.stderr, H.process_cwd
        try:
            sys.stderr = io.StringIO()
            H.process_cwd = lambda: SLOT + "/src"
            sys.stdin = io.StringIO("{not json")
            self.assertEqual(H.main(), 2)
            sys.stdin = io.StringIO('["a list"]')
            self.assertEqual(H.main(), 2)
            H.process_cwd = lambda: MAIN
            sys.stdin = io.StringIO("{not json")
            self.assertEqual(H.main(), 0)
        finally:
            sys.stdin, sys.stderr, H.process_cwd = old_in, old_err, old_cwd

    def test_the_hook_runs_as_a_script(self):
        r = self.run_hook('{"tool_name": "Bash", "cwd": "%s", "tool_input": {"command": "rm tools/decomp.py"}}'
                          % SLOT, cwd=os.path.dirname(HOOK))
        self.assertEqual(r.returncode, 2, r.stderr)
        r = self.run_hook('{"tool_name": "Bash", "cwd": "%s", "tool_input": {"command": "ls"}}' % SLOT,
                          cwd=os.path.dirname(HOOK))
        self.assertEqual(r.returncode, 0, r.stderr)




class QuotedArrows(unittest.TestCase):
    def test_an_arrow_inside_a_quoted_argument_is_text(self):
        allowed(self, "Bash", [
            'cd C:/Recomp/stbc-decomp && git log --grep "98.3 -> MATCH"',
            'python tools/cards.py add 0x401000 --by opus --how "83.2 -> 86.9 through decomp.py\'s diff"',
            "git commit -m 'match: X (97.0 -> 100)'",
        ])

    def test_a_quoted_redirection_target_is_still_a_target(self):
        refused(self, "Bash", ['echo x > "tools/decomp.py"', "echo x >> 'config/baseline.json'"])


if __name__ == "__main__":
    unittest.main()
