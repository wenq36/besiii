#!/usr/bin/env bash
# Run in the Linux ROOT environment: bash hadd_insmc.sh
# For less memory: BATCH_SIZE=20 MAX_OPEN_FILES=5 bash hadd_insmc.sh
# Successful batches are reused on rerun; keep source files unchanged while merging.
set -euo pipefail
export LC_ALL=C

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd -- "$script_dir"
batch_size=${BATCH_SIZE:-50}
max_open_files=${MAX_OPEN_FILES:-10}
work_dir="$script_dir/.hadd_insmc"

for value in "$batch_size" "$max_open_files"; do
    if [[ ! $value =~ ^[1-9][0-9]{0,5}$ ]] || (( value < 2 )); then
        printf 'BATCH_SIZE and MAX_OPEN_FILES must be integers from 2 to 999999.\n' >&2
        exit 1
    fi
done
for command in hadd stat cmp flock; do
    if ! command -v "$command" >/dev/null 2>&1; then
        printf 'Required command not found: %s (load the ROOT environment first).\n' "$command" >&2
        exit 1
    fi
done
mkdir -p -- "$work_dir"
# The lock is released even if the batch system kills this process.
exec 9>"$work_dir/lock"
if ! flock -n 9; then
    printf 'Another merge is using %s\n' "$work_dir" >&2
    exit 1
fi

# Preserve the original year/sample order. A missing group must not silently
# produce an incomplete inclusive-MC sample.
shopt -s nullglob
files=()
for year in 10-11 22 23 24; do
    for sample in D0D0 D+D- nonDD RR1S RR2S qq ditau; do
        group=("../../$sample/$year/root/"init_cut_*.root)
        if (( ${#group[@]} == 0 )); then
            printf 'No input files: ../../%s/%s/root/init_cut_*.root\n' "$sample" "$year" >&2
            exit 1
        fi
        files+=("${group[@]}")
    done
done
printf 'Inputs: %d; batch size: %d; maximum open files: %d\n' \
    "${#files[@]}" "$batch_size" "$max_open_files"
printf 'Logs and restart checkpoints: %s\n' "$work_dir"

merge_batch() {
    local target=$1 checkpoint=$2
    shift 2
    local pending="${checkpoint}.inputs.pending"
    local manifest="${checkpoint}.inputs"
    local temporary="${checkpoint}.tmp.root"
    local log="${checkpoint}.log"

    # GNU stat records path, size, modification time and change time. Reuse a
    # completed batch only when its ordered inputs and metadata still match.
    stat -c '%n|%s|%y|%z' -- "$@" > "$pending"
    if [[ -s $target && -f $manifest ]] && cmp -s -- "$pending" "$manifest"; then
        printf 'Reuse: %s\n' "$target"
        rm -f -- "$pending"
        return
    fi

    printf 'Merge %d files -> %s (log: %s)\n' "$#" "$target" "$log"
    # Invalidate the old checkpoint before touching its output, including when
    # a previous process was killed between writing the output and its manifest.
    rm -f -- "$manifest"
    # Run serially. Do not use -k: a failed/corrupt input must stop the merge.
    if hadd -f -n "$max_open_files" "$temporary" "$@" > "$log" 2>&1; then
        if [[ ! -s $temporary ]]; then
            printf 'hadd produced no nonempty output; inspect %s\n' "$log" >&2
            return 1
        fi
    else
        printf 'hadd failed; inspect %s. Completed batches are retained.\n' "$log" >&2
        tail -n 30 -- "$log" >&2
        return 1
    fi
    stat -c '%n|%s|%y|%z' -- "$@" > "${checkpoint}.inputs.after"
    if ! cmp -s -- "$pending" "${checkpoint}.inputs.after"; then
        printf 'Inputs changed during merging; stop input production and rerun.\n' >&2
        return 1
    fi
    mv -f -- "$temporary" "$target"
    mv -f -- "$pending" "$manifest"
    rm -f -- "${checkpoint}.inputs.after"
}

# Reduce repeatedly so even the final hadd never receives more than BATCH_SIZE
# inputs. Each invocation starts a fresh process and releases its memory on exit.
level=0
while (( ${#files[@]} > batch_size )); do
    next=()
    part=0
    for (( start=0; start<${#files[@]}; start+=batch_size )); do
        printf -v checkpoint '%s/level_%02d_part_%06d' "$work_dir" "$level" "$part"
        merge_batch "${checkpoint}.root" "$checkpoint" "${files[@]:start:batch_size}"
        next+=("${checkpoint}.root")
        part=$((part + 1))
    done
    files=("${next[@]}")
    level=$((level + 1))
done

# Publish only after a successful final merge, preserving any old output on error.
merge_batch "$script_dir/init_cut.root" "$work_dir/final" "${files[@]}"
printf 'Done: %s/init_cut.root\n' "$script_dir"
printf 'Checkpoints are retained for restart; remove .hadd_insmc after verifying the result.\n'
