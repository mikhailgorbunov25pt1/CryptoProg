#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
make -C hash
make -C cipher
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
printf 'abc' > "$tmp/text.txt"
printf 'Crypto++ test\n\000\377\001\200' > "$tmp/binary.dat"
: > "$tmp/empty.dat"
cp -- example.txt "$tmp/пример.txt"
for name in text.txt binary.dat empty.dat пример.txt; do
    password=test-password
    if [[ "$name" == пример.txt ]]; then
        password=Проверка-123
    fi
    echo "=== $name ==="
    expected=$(sha256sum "$tmp/$name" | cut -d ' ' -f1)
    actual=$(./hash/hash "$tmp/$name")
    printf 'Crypto++:  %s\nsha256sum: %s\n' "$actual" "$expected"
    test "$expected" = "$actual"
    echo 'SHA-256: PASS'
    printf '%s\n' "$password" | ./cipher/cipher encrypt "$tmp/$name" "$tmp/$name.enc"
    printf '%s\n' "$password" | ./cipher/cipher decrypt "$tmp/$name.enc" "$tmp/$name.dec"
    cmp "$tmp/$name" "$tmp/$name.dec"
    echo 'AES-256-CBC: PASS'
done
printf '%s\n' 'test-password' | ./cipher/cipher encrypt "$tmp/text.txt" "$tmp/second.enc"
if cmp -s "$tmp/text.txt.enc" "$tmp/second.enc"; then
    echo 'Random salt/IV: FAIL' >&2
    exit 1
fi
echo 'Random salt/IV: PASS'
echo 'ALL TESTS PASSED'
