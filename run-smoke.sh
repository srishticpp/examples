#!/usr/bin/env bash
# Smoke-test the Srishti C++ SDK examples using the bundled `srishtic` compiler
# driver: compile every example with srishtic, then run the deterministic ones and
# fail if any exits non-zero.
#
# `srishtic` injects the installed SDK's include/lib flags, so no CMake or
# find_package is needed. This script compiles the example sources next to it,
# so it works whether run from a source checkout or the installed
# <version>/examples directory. One example, uimarkup's Tasks, compiles a file a
# CMake script writes (MobileResources.cmake run with -P); it is skipped where
# cmake is not on PATH, and a script that fails there is a build failure.
#
# Everything is contained in one build directory, organised into subdirectories:
#   <build>/bin/   compiled example executables
#   <build>/log/   per-example build logs (only those with output are kept)
#   <build>/run/   working directory for the run phase (files examples write)
# (srishtic compiles and links in one step, so there are no .o object files.)
# By default the build directory is a fresh temporary one, removed when the run finishes unless
# --keep is given, so the script never deletes anything that existed before it ran.
#
# The httpclient and wsclient examples are compiled but not run here: they need
# a reachable HTTP/WebSocket server, so their result is not deterministic in an
# offline smoke run. (httpserver binds an ephemeral port and stops, so it is
# run.) All other examples are self-contained: in-memory data, loopback sockets,
# seeded RNG.
#
# Usage:
#   examples/run-smoke.sh [--keep] [--sdk-linkage static|shared] [build-dir]
# build-dir defaults to a new temporary directory, removed when the run finishes;
# pass --keep to leave it in place. A build-dir you name is created if missing and
# never removed; the script refuses one that already holds files it did not create,
# and otherwise clears only its own bin/, log/ and run/ inside it.
# --sdk-linkage is handed to every srishtic call; left out, srishtic uses the
# SDK's default (static). Run it once per linkage the SDK ships: only a shared
# run exercises what the SDK's shared libraries actually export.
set -uo pipefail

usage="usage: run-smoke.sh [--keep] [--sdk-linkage static|shared] [build-dir]"
here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
out=""
keep=0
linkage=""
while [ $# -gt 0 ]; do
  case "$1" in
    --keep|-k) keep=1 ;;
    --sdk-linkage) shift; linkage="${1:-}" ;;
    --sdk-linkage=*) linkage="${1#*=}" ;;
    -*) echo "unknown option: $1 ($usage)" >&2; exit 2 ;;
    *)  out="$1"; keep=1 ;;         # explicit dir: leave it for inspection
  esac
  shift
done
case "$linkage" in
  ""|static|shared) ;;
  *) echo "--sdk-linkage must be static or shared, not '$linkage' ($usage)" >&2; exit 2 ;;
esac
linkage_flags=()
[ -n "$linkage" ] && linkage_flags=(--sdk-linkage "$linkage")
# The default is a directory of the script's own, never ./build: a user running this from a project
# root would otherwise have that project's build tree removed with the smoke outputs.
if [ -z "$out" ]; then
  out="$(mktemp -d "${TMPDIR:-/tmp}/srishti-smoke.XXXXXX")" || { echo "cannot create a build directory" >&2; exit 2; }
elif [ -d "$out" ] && [ -n "$(ls -A "$out" 2>/dev/null)" ] && [ ! -e "$out/.srishti-smoke" ]; then
  echo "refusing to use $out: it holds files run-smoke.sh did not create ($usage)" >&2
  exit 2
fi

# Locate srishtic: prefer PATH, then a standard SDK install.
srishtic_bin="$(command -v srishtic || true)"
if [ -z "$srishtic_bin" ]; then
  # The All Users install, then the per-user one, whose ~/.local/bin is not on
  # every default PATH: macOS "Install for me only" and the Linux "Just Me"
  # installer both put the SDK in ~/.srishti.
  for c in /opt/srishti/sdk/current/bin/srishtic /opt/srishti/sdk/versions/*/bin/srishtic \
           "$HOME/.srishti/sdk/current/bin/srishtic" "$HOME"/.srishti/sdk/versions/*/bin/srishtic; do
    [ -x "$c" ] && srishtic_bin="$c" && break
  done
fi
if [ -z "$srishtic_bin" ]; then
  echo "srishtic not found on PATH, under /opt/srishti or under ~/.srishti; install the SDK or add its bin/ to PATH" >&2
  exit 1
fi

# Where the SDK's headers live, so an example that needs an optional module can
# be skipped instead of failing to compile.
# `srishtic --prefix` prints the SDK version root, which holds include/.
sdk_include="$("$srishtic_bin" --prefix 2>/dev/null || true)"
[ -n "$sdk_include" ] && sdk_include="$sdk_include/include"
if [ -z "$sdk_include" ] || [ ! -d "$sdk_include" ]; then
  # The installer links the driver into /usr/local/bin; the SDK's include/
  # sits beside the driver's real location, so follow the link first (by
  # hand: macOS's readlink grew -f only recently). Without this every example
  # was "not installed" on a stock macOS install.
  _driver_path="$srishtic_bin"
  while [ -L "$_driver_path" ]; do
    _link="$(readlink "$_driver_path")"
    case "$_link" in
      /*) _driver_path="$_link" ;;
      *)  _driver_path="$(dirname "$_driver_path")/$_link" ;;
    esac
  done
  sdk_include="$(cd "$(dirname "$_driver_path")/.." && pwd)/include"
fi

# A shared build finds the SDK's libraries through the rpath srishtic embeds on
# Linux and macOS; Windows has no rpath and loads DLLs from PATH, and the SDK
# keeps its DLLs in bin/.
if [ "$linkage" = "shared" ]; then
  PATH="$(dirname "$sdk_include")/bin:$PATH"
  export PATH
fi

# The examples run from another directory, so every path below must be absolute.
mkdir -p "$out" && out="$(cd "$out" && pwd)" || { echo "cannot create $out" >&2; exit 2; }
bindir="$out/bin"
logdir="$out/log"
rundir="$out/run"

# The dynamic plugin the plugin/DynamicHostDemo example loads, built into the
# run directory (the demo's working directory) under the name the demo expects.
# Sets echo_plugin_built=1 on success; the demo is otherwise not run.
echo_plugin_built=0
build_echo_plugin() {
  local source="$1" cc_bin
  cc_bin="${CC:-$(command -v cc || command -v clang || command -v gcc || true)}"
  if [ -z "$cc_bin" ]; then
    printf '          (no C compiler found; the plugin library is not built, so the demo is compiled but not run)\n'
    return 0
  fi
  local suffix=".so"
  case "$(uname -s)" in Darwin) suffix=".dylib" ;; esac
  mkdir -p "$rundir"
  if "$cc_bin" -shared -fPIC -I"$sdk_include" "$source" \
       -o "$rundir/srishti-echo-plugin$suffix" 2>"$logdir/srishti-echo-plugin.log"; then
    echo_plugin_built=1
    [ -s "$logdir/srishti-echo-plugin.log" ] || rm -f "$logdir/srishti-echo-plugin.log"
  else
    printf '          PLUGIN BUILD FAIL (see %s)\n' "log/srishti-echo-plugin.log"
    sed 's/^/          /' "$logdir/srishti-echo-plugin.log" | head -8
    build_fail=$((build_fail + 1))
  fi
}
# The Tasks example (uimarkup/.../mobile/TasksMobile.cpp) compiles its views, style sheet and translations into the
# program: MobileResources.cmake writes MobileResourceData.cpp, which its CMake target adds. Run as a script it writes
# the same file, $1, for the example's other sources to be compiled with. The caller has checked that cmake is on PATH,
# so a failure here is a broken example, never a skip.
generate_mobile_resources() {
  local output="$1" script="$2" log="$logdir/uimarkup-mobile-resources.log"
  mkdir -p "${output%/*}"
  if cmake "-DOUTPUT=$output" -P "$script" >"$log" 2>&1 && [ -s "$output" ]; then
    rm -f "$log"
    return 0
  fi
  printf '          RESOURCE GENERATION FAIL (see %s)\n' "log/uimarkup-mobile-resources.log"
  sed 's/^/          /' "$log" | head -8
  build_fail=$((build_fail + 1))
  return 1
}
# Only this script's own subdirectories are cleared; the marker lets a later run reuse the directory.
rm -rf "$bindir" "$logdir" "$rundir" "$out/gen" && mkdir -p "$bindir" "$logdir" "$rundir" && : > "$out/.srishti-smoke"

# Headers an example needs that the installed SDK does not have, as a
# space-separated list of module names ("" when everything resolves).
#
# Decided from the headers the sources actually INCLUDE, because a module
# directory is NOT its header directory (httpserver -> com/srishticpp/http/server)
# and because a module can be absent while its whole example directory remains:
# the Windows MSI ships examples\ as a single feature, so deselecting PDF leaves
# examples/pdf behind with no pdf headers.
#
# Only com/srishticpp/... is read: the examples' own support tree is com/example/...,
# outside the framework's, and never the SDK.
missing_sdk_headers() {
  _missing=""
  # Callers set _local_include_roots for sources with their own header tree.
  for _src in "$@"; do
    [ -f "$_src" ] || continue
    # Both include forms: #include <com/srishticpp/...> is valid C++ and would
    # otherwise slip past this gate entirely.
    # Strip single-line block comments first: comments are legal BETWEEN
    # preprocessor tokens, so `#/**/include/**/<...>` is a real include.
    #
    # `[^*]*` would stop at the first asterisk and miss `/* x*y */`, so the
    # body is "any non-asterisk, or a RUN of asterisks not followed by / or
    # another asterisk" -- `\*[^/]` alone consumes the first two of `/***/`
    # and leaves the slash with no terminator. That needs
    # ERE (-E): BSD sed has no \| alternation in BRE. The s/// delimiter is a
    # comma because | is now the alternation operator.
    #
    # The full check is made before a release: it scans properly, honouring
    # string literals and multi-line comments. This covers the single-line
    # form a source would realistically use.
    # Splice backslash-newline first (translation phase 2), then strip block
    # comments: `#inc\<newline>lude` is one keyword to the compiler, and sed
    # sees physical lines, so without this the directive is invisible here
    # even though the full check catches it.
    for _h in $(sed -e ':a' -e '/\\$/{N;s/\\\n//;ba' -e '}' "$_src" \
                | sed -E -e 's,/\*([^*]|\*+[^/*])*\*+/, ,g' \
                | sed -n -e 's|^[[:space:]]*#[[:space:]]*include[[:space:]]*"\(com/srishticpp/[^"]*\)".*|\1|p' \
                         -e 's|^[[:space:]]*#[[:space:]]*include[[:space:]]*<\(com/srishticpp/[^>]*\)>.*|\1|p' \
                | sort -u); do
      # An app's OWN headers also live under com/srishticpp/ (in its include/
      # and src/include/), so resolve caller-supplied roots first -- otherwise
      # every app looks like it is missing its dependencies.
      _local=0
      for _root in ${_local_include_roots:-}; do
        [ -f "$_root/$_h" ] && { _local=1; break; }
      done
      [ "$_local" = 1 ] && continue
      if [ ! -f "$sdk_include/$_h" ]; then
        # Report the module, not fifteen header paths: "needs pdf" is the
        # actionable part. http/client and http/server are distinct features,
        # so keep two segments when the first names a shared vocabulary
        # directory AND the second is a subdirectory -- three path segments.
        # testing/Assertions.hpp has only two, and is just "testing".
        _wanted="${_h#com/srishticpp/}"
        case "$_wanted" in
          http/*/*|testing/*/*|sdbc/*/*|mcp/*/*)
            _wanted="${_wanted%%/*}/$(printf '%s' "${_wanted#*/}" | cut -d/ -f1)" ;;
          */*) _wanted="${_wanted%%/*}" ;;
        esac
        case " $_missing " in
          *" $_wanted "*) ;;
          *) _missing="$_missing $_wanted" ;;
        esac
      fi
    done
  done
  printf '%s' "$_missing"
}

# Every example is an entry point: a .cpp under a module that defines
# SRISHTI_MAIN or SRISHTI_UI_MAIN (or a plain main). Its sources are the entry
# point plus, transitively, the .cpp beside every com/example header it
# includes -- one class, one file, so that is exactly what its CMake target
# lists -- compiled with its package root (the directory above com/example/)
# as the include root. The testing family (SRISHTI_TEST runners) is built as a
# unit below; platform/ builds with Gradle and Xcode, never with srishtic.
srcs=()
while IFS= read -r f; do srcs+=("$f"); done < <(
  grep -rlE --include='*.cpp' 'SRISHTI_(UI_)?MAIN\(|^[[:space:]]*int[[:space:]]+main[[:space:]]*\(' "$here" \
    | grep -v "^$here/platform/" | grep -v "^$here/tools/" \
    | grep -vE '/test/|/test_[^/]*\.cpp$' \
    | grep -vE "^$here/testing(json|report|cli|http)?/" | sort)

testing_targets=()
for _m in testing testingjson testingreport testingcli testinghttp; do
  [ -d "$here/$_m" ] || continue
  testing_targets+=("$_m")
done

# package_root FILE: the directory above the file's com/example/ tree -- the
# module directory, or an application's own directory (apps/<app>,
# httpserver/minimal-server, ui's playgrounds).
package_root() {
  case "$1" in
    */com/example/*) printf '%s' "${1%%/com/example/*}" ;;
    *) dirname "$1" ;;
  esac
}

# example_name REL: the executable (and skip-list) name for an entry point given
# relative to $here. The package root's path, then the path inside the package
# with the module's own name dropped when the package repeats it:
#   json/com/example/json/mapper/MapperGuide.cpp -> json_mapper_MapperGuide
#   apps/bm25/com/example/ai/bm25/Bm25App.cpp    -> apps_bm25_ai_bm25_Bm25App
example_name() {
  _rel="$1"
  case "$_rel" in
    */com/example/*)
      _root="${_rel%%/com/example/*}"; _sub="${_rel#*/com/example/}"
      _mod="${_root%%/*}"
      case "$_sub" in "$_mod"/*) _sub="${_sub#"$_mod"/}" ;; esac ;;
    *) _root="${_rel%/*}"; _sub="${_rel##*/}" ;;
  esac
  printf '%s_%s' "$(printf '%s' "$_root" | tr '/' '_')" "$(printf '%s' "${_sub%.cpp}" | tr '/' '_')"
}

# example_sources ROOT ENTRY: the .cpp files ENTRY needs besides itself, one
# per line -- every com/example header it reaches, transitively, contributes
# the .cpp of the same name beside it when there is one.
example_sources() {
  _root="$1"; _queue="$2"; _seen=" "; _found=" "
  while [ -n "$_queue" ]; do
    _cur="${_queue%%"$nl"*}"
    case "$_queue" in *"$nl"*) _queue="${_queue#*"$nl"}" ;; *) _queue="" ;; esac
    case "$_seen" in *" $_cur "*) continue ;; esac
    _seen="$_seen$_cur "
    for _inc in $(sed -n 's|^[[:space:]]*#[[:space:]]*include[[:space:]]*"\(com/example/[^"]*\)".*|\1|p' "$_cur"); do
      _h="$_root/$_inc"
      [ -f "$_h" ] || continue
      _queue="$_queue${_queue:+$nl}$_h"
      _stem="${_h##*/}"; _stem="${_stem%%.*}"
      # A class's reflection is registered from its own Stem.reflect.cpp (nothing includes one), so it is
      # compiled beside Stem.cpp; left out, the example links without the registration and fails at run time
      # with "class is not registered for reflection", as 14 examples did.
      for _unit in "${_h%/*}/$_stem.cpp" "${_h%/*}/$_stem.reflect.cpp"; do
        if [ -f "$_unit" ] && [ "$_unit" != "$2" ]; then
          case "$_found" in *" $_unit "*) ;; *)
            _found="$_found$_unit "
            printf '%s\n' "$_unit"
            _queue="$_queue$nl$_unit" ;;
          esac
        fi
      done
    done
  done
  # The entry's own reflection, when it registers a class it declares itself.
  _unit="${2%.cpp}.reflect.cpp"
  if [ -f "$_unit" ]; then
    case "$_found" in *" $_unit "*) ;; *) printf '%s\n' "$_unit" ;; esac
  fi
}
nl='
'

total=${#srcs[@]}
if [ "$total" -eq 0 ]; then
  # Say so plainly. Falling through would expand "${srcs[@]}" on an empty
  # array, which under `set -u` in bash 3.2 (the macOS default) aborts with
  # "srcs[@]: unbound variable" -- a confusing way to report an empty tree.
  echo "No examples found under $here (looked for SRISHTI_MAIN entry points)." >&2
  echo "Run this script from the installed examples directory." >&2
  exit 1
fi

echo "==> Compiling $total examples with srishtic ($srishtic_bin) -> $bindir"
build_fail=0
i=0
for f in "${srcs[@]}"; do
  i=$((i + 1))
  rel="${f#"$here"/}"
  name="$(example_name "$rel")"
  root="$(package_root "$f")"
  extra_sources=()
  while IFS= read -r _s; do
    [ -n "$_s" ] && extra_sources+=("$_s")
  done < <(example_sources "$root" "$f")
  # Skip an example whose SDK headers are not installed (see
  # missing_sdk_headers), before anything is built or generated for it. Its own
  # translation units are checked too: an example may include almost nothing
  # itself, while the support files it compiles with pull in the module.
  missing="$(missing_sdk_headers "$f" ${extra_sources[@]+"${extra_sources[@]}"})"
  if [ -n "$missing" ]; then
    printf '  [%2d/%d] %s (needs%s, not installed -- skipped)\n' \
           "$i" "$total" "$rel" "$missing"
    continue
  fi
  printf '  [%2d/%d] %s\n' "$i" "$total" "$rel"
  # The dynamic-plugin host loads a plugin built as its own shared library.
  # Compiled on its own it looks for that library in its working directory
  # under the conventional name, so the plugin is built there with the C
  # compiler (it is plain C against the published ABI header, nothing srishtic
  # links); when no C compiler is at hand the demo is still compiled and only
  # its run is skipped, below.
  case "$rel" in
    plugin/*/PluginDynamicHostDemo.cpp) build_echo_plugin "$here/plugin/dynamic/EchoPlugin.c" ;;
    uimarkup/com/example/uimarkup/mobile/TasksMobile.cpp)
      if ! command -v cmake >/dev/null 2>&1; then
        printf '          (needs cmake to write its compiled-in resources -- skipped)\n'
        continue
      fi
      generated="$out/gen/uimarkup-mobile/MobileResourceData.cpp"
      generate_mobile_resources "$generated" "${f%/*}/MobileResources.cmake" || continue
      extra_sources+=("$generated") ;;
  esac
  # bash 3.2 (the macOS default) errors on "${arr[@]}" for an EMPTY array under
  # `set -u`, so guard the expansions with the ${arr[@]+...} idiom.
  if "$srishtic_bin" ${linkage_flags[@]+"${linkage_flags[@]}"} -I"$root" "$f" \
       ${extra_sources[@]+"${extra_sources[@]}"} \
       -o "$bindir/$name" 2>"$logdir/$name.log"; then
    [ -s "$logdir/$name.log" ] || rm -f "$logdir/$name.log"   # drop empty (clean) logs
  else
    build_fail=$((build_fail + 1))
    printf '          BUILD FAIL (see %s)\n' "log/$name.log"
    sed 's/^/          /' "$logdir/$name.log" | head -8
  fi
done

# The testing-family modules: one executable per module from its example class,
# its SRISHTI_TEST cases beside it in its package folder; the module directory
# is the include root.
for _m in ${testing_targets[@]+"${testing_targets[@]}"}; do
  name="${_m}_tests"
  srcs=()
  while IFS= read -r f; do srcs+=("$f"); done \
    < <(find "$here/$_m" -name "*.cpp" | sort)
  [ "${#srcs[@]}" -gt 0 ] || continue
  missing="$(missing_sdk_headers "${srcs[@]}")"
  if [ -n "$missing" ]; then
    printf '  [tests] %s (needs%s, not installed -- skipped)\n' "$_m" "$missing"
    continue
  fi
  printf '  [tests] %s -> %s\n' "$_m" "$name"
  if "$srishtic_bin" ${linkage_flags[@]+"${linkage_flags[@]}"} -I"$here/$_m" "${srcs[@]}" \
       -o "$bindir/$name" 2>"$logdir/$name.log"; then
    [ -s "$logdir/$name.log" ] || rm -f "$logdir/$name.log"
  else
    build_fail=$((build_fail + 1))
    printf '          BUILD FAIL (see %s)\n' "log/$name.log"
    sed 's/^/          /' "$logdir/$name.log" | head -8
  fi
done

# Build the runtime skip list from the manifests, which record for every
# example whether it needs a network, credentials, or a person at the machine
# (requiresUser: the biometric demo waits at the system's prompt for as long as
# nobody answers it, which once held a release check for hours). Falls back to the module
# names when python3 is unavailable.
skip_at_runtime=""
if command -v python3 >/dev/null 2>&1; then
  skip_at_runtime="$(cd "$here" && python3 - <<'PYEOF'
import glob, json
names = []
for path in sorted(glob.glob("*/module.json")):
    manifest = json.load(open(path))
    module = manifest["module"]
    for capability in manifest["capabilities"]:
        for example in capability["examples"]:
            if (example.get("requiresNetwork") or example.get("requiresCredentials")
                    or example.get("requiresUser")):
                rel = f"{module}/{example['file']}"
                if "/com/example/" in rel:
                    root, sub = rel.split("/com/example/", 1)
                    mod = root.split("/", 1)[0]
                    if sub.startswith(mod + "/"):
                        sub = sub[len(mod) + 1:]
                else:
                    root, _, sub = rel.rpartition("/")
                names.append(root.replace("/", "_") + "_" + sub[:-4].replace("/", "_"))
print(" ".join(names))
PYEOF
)"
fi
if [ -z "$skip_at_runtime" ]; then
  # No python3: fall back to reading the flags out of each module.json with
  # grep. Still PER EXAMPLE -- skipping whole modules would drop deterministic
  # programs like jwt/tokens/ClaimsDemo.cpp and auth's authorization demo.
  for _manifest in "$here"/*/module.json; do
    [ -f "$_manifest" ] || continue
    _mod="$(basename "$(dirname "$_manifest")")"
    _file=""
    while IFS= read -r _line; do
      case "$_line" in
        *'"file":'*)
          _file="${_line#*\"file\": \"}"; _file="${_file%%\"*}" ;;
        *'"requiresNetwork": true'*|*'"requiresCredentials": true'*|*'"requiresUser": true'*)
          if [ -n "$_file" ]; then
            skip_at_runtime="$skip_at_runtime $(example_name "$_mod/$_file")"
            _file=""
          fi ;;
      esac
    done < "$_manifest"
  done
fi

echo "==> Running deterministic examples (cwd: $rundir)"
pass=0
fail=0
failed_list=()
for b in "$bindir"/*; do
  [ -x "$b" ] && [ -f "$b" ] || continue
  bn="$(basename "$b")"
  case "$bn" in
    # httpgateway demos park in shutdown() until SIGINT/SIGTERM, so a smoke run
    # that launched them would never return; ui_ opens a window.
    httpgateway_*|ui_*) continue ;;
    # The dynamic-plugin host needs the plugin library built above; without a
    # C compiler it was compiled only.
    plugin_PluginDynamicHostDemo) [ "$echo_plugin_built" -eq 1 ] || continue ;;
  esac
  # Anything a manifest flags as needing a network, credentials or a person stays
  # COMPILED but is never RUN: with SRISHTI_POSTGRES_TEST_URL (or the SMTP,
  # SSH, SFTP or IMAP variables) already exported, running it would reach a
  # real service instead of staying deterministic.
  case " $skip_at_runtime " in
    *" $bn "*) continue ;;
  esac
  # The apps/<app> examples take a query/question argument; everything else runs
  # argless. Run inside the run/ dir so any files an example writes stay contained.
  case "$bn" in
    apps_*) run_out="$(cd "$rundir" && "$b" "How do I create an HttpClient?" 2>&1)" ;;
    # The markup validator reads the views beside it, which only its CMake target copies there: name them instead.
    uimarkup_validator_MeterValidator)
      run_out="$(cd "$rundir" && "$b" validate --root "$here/uimarkup/com/example/uimarkup/validator/views" \
                 meter.xml 2>&1)" ;;
    *)    run_out="$(cd "$rundir" && "$b" 2>&1)" ;;
  esac
  if [ $? -eq 0 ]; then
    pass=$((pass + 1))
    printf '  PASS  %s\n' "$bn"
  else
    fail=$((fail + 1))
    failed_list+=("$bn")
    printf '  FAIL  %s\n' "$bn"
    printf '%s\n' "$run_out" | sed 's/^/        /'
  fi
done

echo "==> $pass passed, $fail failed (build failures: $build_fail)"
[ "${#failed_list[@]}" -gt 0 ] && { printf 'Failed at runtime:\n'; printf '  %s\n' "${failed_list[@]}"; }

if [ "$keep" -eq 0 ]; then
  rm -rf "$out"
  echo "==> cleaned $out"
else
  echo "==> outputs kept in $out (bin/ log/ run/)"
fi

{ [ "$fail" -eq 0 ] && [ "$build_fail" -eq 0 ]; }
