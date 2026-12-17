#!/usr/bin/env bash
# Linux fasmg requires low virtual addresses. A fresh process can recover
# from a fragmented address space. Never retry an assembly diagnostic.
set -eu
exec 9>"${RUNNER_TEMP:?}/k64-fasmg.lock"
flock 9
log=$(mktemp "$RUNNER_TEMP/k64-fasmg.XXXXXXXX")
trap 'rm -f "$log"' EXIT
for attempt in 1 2 3; do
    if "$FASM2_DIR/fasmg.x64" "$@" 2>"$log"; then
        cat "$log" >&2
        exit 0
    else
        rc=$?
    fi
    cat "$log" >&2
    if [[ $rc != 3 || $attempt == 3 ]] || ! grep -Fq 'not enough memory to complete the assembly' "$log"; then
        exit "$rc"
    fi
    echo "Retrying fasmg after address allocation failure (attempt $attempt of 3)" >&2
done
