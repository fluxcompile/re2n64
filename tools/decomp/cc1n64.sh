#!/bin/bash
# Run SN64 GCC 2.8.1's cc1n64.exe (a Win32 console program) as a Linux cc1.
#
# The .exe is looked for at $SN64_EXE, default ~/toolchains/sn64-281/cc1n64.exe. It runs under $SN64_RUNNER:
# by default wibo (decompals/wibo, a small Win32 loader) from the PATH or ~/toolchains/wibo/wibo, else wine.
# Under wine, file arguments are passed as Windows paths (winepath -w); wibo takes Linux paths as they are.
# A first argument --sn272 runs SN64 GCC 2.7.2 (SN32.3.7.0001) instead: $SN64_272_EXE, default
# ~/toolchains/sn64-272-0001/cc1n64.exe (gcc2.7.2sn0001).
if [ "$1" = --sn272 ]; then
  shift
  exe="${SN64_272_EXE:-$HOME/toolchains/sn64-272-0001/cc1n64.exe}"
else
  exe="${SN64_EXE:-$HOME/toolchains/sn64-281/cc1n64.exe}"
fi
runner="${SN64_RUNNER:-$(command -v wibo || { [ -x "$HOME/toolchains/wibo/wibo" ] && echo "$HOME/toolchains/wibo/wibo"; } || command -v wine)}"
if [ -z "$runner" ]; then
  echo "cc1n64.sh: needs wibo or wine to run $exe (or set SN64_RUNNER)" >&2
  exit 1
fi

path_arg() {
  case "$(basename "$runner")" in
    wine*) winepath -w "$1" ;;
    *) echo "$1" ;;
  esac
}

args=()
out_next=0
for a in "$@"; do
  if [ $out_next = 1 ]; then
    args+=("$(path_arg "$(realpath -m "$a")")")
    out_next=0
  elif [ "$a" = -o ]; then
    args+=(-o)
    out_next=1
  elif [ "${a#-}" = "$a" ] && [ -f "$a" ]; then
    args+=("$(path_arg "$(realpath "$a")")")
  else
    args+=("$a")
  fi
done
exec "$runner" "$exe" "${args[@]}"
