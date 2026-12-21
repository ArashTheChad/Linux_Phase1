import subprocess
import sys

EXE = sys.argv[1]

def run(commands):
    return subprocess.run([EXE], input=commands, text=True, capture_output=True, check=True)

def check(name, commands, expected_out=(), expected_err=()):
    p = run(commands)
    for value in expected_out:
        assert value in p.stdout, f"{name}: missing stdout {value!r}\n{p.stdout}"
    for value in expected_err:
        assert value in p.stderr, f"{name}: missing stderr {value!r}\n{p.stderr}"

check("pwd", "pwd\nexit\n", ["/home/ali"])
check("cd absolute", "cd /etc\npwd\nexit\n", ["/etc"])
check("cd home shortcut", "cd ~\npwd\nexit\n", ["/home/ali"])
check("cd parent", "cd Documents\ncd ..\npwd\nexit\n", ["/home/ali"])
check("ls defaults", "ls\nexit\n", ["Desktop", "Documents", "Downloads", "Pictures", "lab"])
check("ls hidden", "ls -a\nexit\n", [".bashrc"])
check("ls long", "ls -l Documents\nexit\n", ["-     29 main.cpp", "-     21 notes.txt", "-     58 students.csv"])
check("file classification", "file Documents/main.cpp Documents/notes.txt\nexit\n", ["C++ source, ASCII text", "ASCII text"])
check("wildcard", "cd lab\nls *.txt\nexit\n", ["Zed.txt", "a.txt", "b.txt", "name01.txt", "notes.txt"])
check("wildcard no match", "ls *.xyz\nexit\n", [], ["cannot access '*.xyz'"])
check("nano create", "nano fresh.txt\nHello\n:wq\nfile fresh.txt\nexit\n", ["[nano] saved 'fresh.txt' (6 bytes)", "fresh.txt: ASCII text"])
check("mv rename", "mv Documents/notes.txt Documents/memo.txt\nls Documents\nexit\n", ["memo.txt"])
check("unknown command", "foooo\nexit\n", [], ["bash: foooo: command not found"])
check("pwd args error", "pwd extra\nexit\n", [], ["pwd: too many arguments"])
check("help creativity", "help\nexit\n", ["pwd - print working directory", "history - show commands"])
check("history creativity", "pwd\nls\nhistory\nexit\n", ["pwd", "ls", "history"])
print("16 tests passed")
