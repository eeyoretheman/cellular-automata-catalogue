import hashlib
from sys import stdin

hashes = []
while line := stdin.readline():
    hash = hashlib.sha256(line.encode()).hexdigest()

    if hash in hashes:
        break

    print(line, end="")
    hashes.append(hash)
