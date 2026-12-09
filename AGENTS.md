# NiTTY

Windows fork of PuTTY. User-facing description, attribution, and the password-obfuscation warning live in `README.md`.

Forgejo at `git.darkavianlabs.com/shark5060/NiTTY` is the repo. GitHub `iShark5060/NiTTY` is the push mirror. Pull requests are checked by `.forgejo/workflows/pr.yml` on the `windows-2025` runner, which runs `scripts/validate.ps1`. A release is the manual `.github/workflows/release.yml` on GitHub.

## Where new code goes

New behavior goes in a `nitty_*.c` file and its header. The PuTTY file that has to notice the event gets an include, a field, a call, or a one-line branch.

Put the file in the layer that owns the behavior.

- Windows-only UI and session files go in `windows/nitty_*.c`.
- SSH code, and anything both `ssh/` and `windows/` call, goes in `ssh/nitty_*.c` with the header at the repo root. `ssh/nitty_agentwait.c` and `nitty_agentwait.h` are that shape.
- Code linked on both Windows and Unix goes in `utils/nitty_*.c`.

Add the `.c` to the `CMakeLists.txt` that already builds that directory. If a search under `ssh/` finds no `nitty_` file for the behavior, add one. The call site being `ssh/userauth2-client.c` does not make that file the home of the feature.

`ssh/userauth2-client.c` only arms and disarms the agent-wait timer. `windows/window.c` asks `nitty_agentwait_note` whether the title should change, then paints the caption from the header. The half-second timer, the message text, and the show/hide decision stay in the nitty files. Match that split.

Pull request #5 put the timer and the message in `ssh/userauth2-client.c`, and made `windows/window.c` retitle the window by comparing seat output to a second copy of the same string. A comment saying the other file matches this string means the behavior is in the wrong files. One nitty header owns the bytes and the decision.

The transparency presets and the menu that applies them live in `windows/nitty_winfeat.c`, with the id table in `windows/nitty_transparency.h`. `windows/window.c` creates that menu, refreshes its checks, and hands the command over. A new feature adds a `nitty_` file and a call. It does not add a static function in `window.c`.

When the decision is a pure function, `test/test_nitty_*.c` should be able to call it without linking PuTTY. `test/test_nitty_agentwait.c` does this under `NITTY_AGENTWAIT_PURE`.

## Upstream

Upstream is `https://git.tartarus.org/simon/putty.git`. The remote is usually named `upstream` or `putty`. After a merge, put NiTTY behavior back into the nitty file and leave the shared file as upstream plus the call. When the same fix lands upstream, delete the nitty copy.

Log file names keep landing in the wrong file. Leave `logging.c` alone. Portable paths go through `nitty_portable_resolve_log_filename` in `windows/nitty_portable.c`, the default in `windows/utils/defaults.c`, and the load path in `windows/storage.c`.

The other portable branches in `windows/storage.c` stay there too. Each settings, host key, host CA, and jump list function chooses files or the registry and returns. That is the storage backend. The session file format already lives in `nitty_sessfile`. Moving those branches would rewrite that switch and put saved sessions, host keys, and host CAs at risk.

File pickers in `windows/controls.c` pass `preserve_cwd` as true to `request_file`. The dialog must not change the process working directory. Browsing to a `.ppk` used to leave the process in that key's folder, so the next relative path was saved from there.
