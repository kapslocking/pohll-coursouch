import subprocess, threading, queue, sys, time
exe = sys.argv[1]
steps = [  # (prompt to wait for, input)
 ("> ", "1"),
 ("> ", "2"),
 ("> ", "3"), ("Object number: ", "4"), ("Field: ", "3"), ("New load capacity, t: ", "45"),
 ("> ", "3"), ("Object number: ", "1"), ("Field: ", "2"), ("New year: ", "-5"), ("New year: ", "1999"),
 ("> ", "3"), ("Object number: ", "7"), ("Field: ", "4"), ("New fuel type: ", "CNG"),
 ("> ", "1"),
 ("> ", "4"), ("Type: ", "6"), ("Brand: ", "Trolza"), ("Year: ", "2023"), ("Seats: ", "48"), ("Voltage, V: ", "600"),
 ("> ", "1"),
 ("> ", "5"),
 ("> ", "0"),
]
p = subprocess.Popen([exe], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
q = queue.Queue()
def rd():
    while True:
        b = p.stdout.read(1)
        if not b: q.put(None); break
        q.put(b)
threading.Thread(target=rd, daemon=True).start()
transcript = ""; buf = ""
def pump(wait):
    global transcript, buf
    while True:
        if wait is not None and buf.endswith(wait): return True
        try: b = q.get(timeout=10)
        except queue.Empty: raise SystemExit("timeout waiting for %r; buf=%r" % (wait, buf[-200:]))
        if b is None: return False
        c = b.decode("ascii"); transcript += c; buf += c
for prompt, inp in steps:
    assert pump(prompt), prompt
    buf = ""
    transcript += inp + "\n"
    p.stdin.write((inp + "\n").encode()); p.stdin.flush()
pump(None)
p.wait()
transcript = transcript.replace("\r\n", "\n")
open(sys.argv[2], "w", encoding="utf8", newline="\n").write(transcript)
print("rc", p.returncode, "lines", transcript.count("\n"))
