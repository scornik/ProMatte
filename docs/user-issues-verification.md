# User-issue verification — 2026-11-28

## Issue 1: Intel iMac Pro load failure

[Issue 1](https://github.com/scornik/ProMatte/issues/1) describes a suspected
macOS code-signing rejection. Its attached OBS log actually reports
`Symbol not found: _gs_image_file4_init`, with libobs inside OBS 33.0.1 named
as the expected provider. This independently confirms the OBS 33 image-API
incompatibility fixed in 1.0.3. The log does not establish a separate signing
failure. Removing quarantine or re-signing the 1.0.2 binary cannot supply that
missing symbol.

The macOS packages remain ad-hoc signed, not Developer ID signed or notarized.
A valid on-disk signature alone does not prove that every host security policy
will permit loading. A separate policy error would need its own current log.

## Issue 2: Intel Mac verification

[Issue 2](https://github.com/scornik/ProMatte/issues/2) reports a successful
source-built 1.0.3 on an Intel iMac, macOS 15.7.2, OBS 33.0.1, with CPU/CoreML
providers and a C920 camera at 30 FPS. This is a community hardware report,
not a locally reproduced camera benchmark. The correct build uses OBS 33
headers and libraries together; overriding the version macro while keeping
old headers is insufficient because the image structure layout also changed.

## PR 3: build idempotency and ONNX Runtime mismatch

[PR 3](https://github.com/scornik/ProMatte/pull/3), by Victor Rubens, fixes the
bundle finalizer rejecting an already-rewritten runtime install name. The
change retains the final reference check and is appropriate for that case.

The runtime guard correctly detects an unsupported API before creating an
`Ort::Env`, but the original proposal does not cover C++ API initialization
before `main()` in ONNX Runtime 1.23 or the backend's `RunOptions`/`MemoryInfo`
member constructors. The supplemental fix enables explicit API initialization,
checks the runtime inside the thread-safe environment initializer, and ensures
that initializer runs before any backend member calls the C++ API.

The contributor's commit is preserved with its original authorship.

## Package verification

The OBS 33 release workflow builds against official OBS 33.0.1 source headers
and shipped runtime libraries, with native Intel Mac, Apple Silicon, and
Ubuntu 26.04 jobs. Tests cover the unit suite, missing/unsupported ONNX Runtime
APIs, module loading and filter registration, already-rewritten install names,
and the final universal bundle's dependencies and signatures. The [completed all-platform build](https://github.com/scornik/ProMatte/actions/runs/46150723075)
at commit `389d7d5cdacbcc06a253cbbc8f954b1dfd6ffc32` passed every job:

| Platform | Verified |
| --- | --- |
| Ubuntu 26.04 x86_64 | Unit/CPU inference suite; both ORT mismatch regressions; `.deb` installation; all dynamic dependencies resolved; installed module opened, initialized, and registered its filter under Xvfb |
| macOS Apple Silicon | Unit/CPU inference suite; both ORT mismatch regressions; module opened, initialized, and registered its filter; valid bundle signature; already-rewritten install-name regression |
| macOS Intel | Same native checks as Apple Silicon, executed on an Intel runner |
| Universal Mac distribution | Combined both plugin slices; verified both architectures in the runtime; verified signatures and every load command in the built and unpacked distribution |

The failure regressions exercise both an API base returning no requested API
and a missing API base. They check provider discovery, environment creation,
and backend construction without calling through an invalid function table.
This verifies the contributor's proposed solution plus the supplemental early
initialization guards. The idempotency regression copies an already-rewritten
runtime into a separate input directory and reruns the finalizer successfully.

Linux packages match the official OBS 33.0.1 Ubuntu `.deb` installation prefix,
`/usr/local`, and require Ubuntu 26.04 or a compatible system. They do not
install into Flatpak or Snap. Mac packages target macOS 13+ and OBS 33.

The original Windows 1.0.3 installer and tag were not replaced. The later
cross-platform source commit is linked in the release notes.

A module-registration smoke test is not a live webcam or performance test.
