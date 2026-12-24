"""Read-only check for installed 3.1.94 tyre data. Pass the FR2 game folder."""
import hashlib
from pathlib import Path
import re
import sys

def digest(data):
    return hashlib.sha256(data).hexdigest().upper()

def check(root):
    rel = r'DATA\ASCII\CARS\TYREDATA.DAT'
    backup = root / 'FR2-Backup-Expansion'
    raw = (root / rel).read_bytes()
    lines = (backup / 'manifest.txt').read_text(encoding='utf-8-sig').splitlines()
    rows = [s.split('|') for s in lines if s.startswith(rel + '|')]
    if len(rows) != 1 or rows[0][1:] != [digest((backup / rel).read_bytes()), digest(raw)]:
        raise ValueError('Tyre data and backup do not match the installation manifest.')
    original = raw.decode('latin1')
    def setting(key, surface):
        pattern = r'(?ms)^:TYPE ' + key + r'\r\n(.*?)(?=^:TYPE |\Z)'
        block, = re.findall(pattern, original)
        value, = re.findall(r'(?m)^:' + surface + r'_MAGIC_GRIP_NUMBER ([0-9.]+)\r?$', block)
        return value

    for key, surface, old, target, ratio in [
        ('17', 'ROAD', '32.0', '36.39', 47.58 / 47.07),
        ('17', 'OFFROAD', '30.0', '33.5', 1),
        ('20', 'ROAD', '37.50', '42.12', 49.59 / 44.74),
    ]:
        front = setting('X' + key, surface)
        rear = setting('Y' + key, surface)
        if rear != target or abs(float(front) * ratio - float(rear)) > 0.005:
            raise ValueError('Incorrect rear grip for Y' + key)
        print('X' + key, surface, 'front', front, 'rear', rear)
        start = original.index(':TYPE Y' + key + '\r\n')
        end = original.index(':TYPE ', start + 1)
        prefix = ':' + surface + '_MAGIC_GRIP_NUMBER '
        block = original[start:end].replace(prefix + target + '\r\n', prefix + old + '\r\n')
        original = original[:start] + block + original[end:]
    if digest(original.encode('latin1')) != '8E03E8E56088ED9596429CAFB4E4DF6C4089F2A834B6921B8AC47257AE06318D':
        raise ValueError('Unexpected changes outside the three rear grip values.')
    print('OK 3.1.94 - original backup, manifest and all other tyre data verified.')

if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit(__doc__)
    check(Path(sys.argv[1]))
