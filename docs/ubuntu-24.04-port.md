# Ubuntu 24.04 native port

For branch selection, installation, and updates, see [Building and installing](../README.md#building-and-installing).

Status: experimental. The `--ubuntu-24.04` installer option builds against
Ubuntu 24.04's Qt 5 / KDE Frameworks 5 packages; the default installer still
uses the Qt 6 / KDE Frameworks 6 build.

## Baseline

The current OkulAIr base requires Qt 6.8, KDE Frameworks and Extra CMake
Modules 6.13, and Poppler 25.03 for PDF support. Ubuntu 24.04's configured
repositories provide Qt 6.4, KDE Frameworks and Extra CMake Modules 5.115,
and Poppler 24.02. The Frameworks 6 development packages required by the
current build are unavailable in those repositories.

The goal is a native desktop build using Ubuntu 24.04's own development
packages, including PDF and AI support, while preserving the existing build
for newer systems. The configured repositories offer Qt 5.15.13 and the
Poppler 24.02 Qt 5 development binding. Confirm the full dependency set on a
fully provisioned 24.04 host before finalizing the build configuration.

## Work remaining

1. Finish the experimental `OKULAIR_QT_MAJOR=5` build configuration, including
   plugin installation paths and the installed CMake package. Use upstream
   Okular's Qt 5 implementation as a reference without replacing current code
   wholesale: the current base and OkulAIr contain subsequent changes.
2. Port the core, shell, PDF generator, and AI interface APIs incrementally.
   In particular, account for Qt 6-only APIs in AI authentication and request
   handling, and for Poppler API changes after 24.02.
3. Add a dedicated dependency list and build instructions for Ubuntu 24.04;
   retain the existing installer for the current supported stack.
4. Build and exercise both configurations. Check PDF opening, annotations,
   saving, AI provider connections, streaming, and session persistence;
   run relevant automated tests on both stacks.

The first compatibility changes on this branch adapt mouse coordinates,
request-queue filtering, and provider process arguments in the AI interface.
The session and provider modules compile with Ubuntu 24.04's Qt 5 and have a
small standalone regression test:

```sh
cmake -S autotests/qt5compat -B /tmp/okulair-qt5compat
cmake --build /tmp/okulair-qt5compat
ctest --test-dir /tmp/okulair-qt5compat --output-on-failure
```

The experimental Qt 5 configuration builds all generators enabled by the
installer. An isolated staged launch remained running until the offscreen
smoke-test timeout, and a separate check opened the 40-page
`simple-multipage.pdf` fixture, extracted first-page text, and saved and
reopened note, line and ink annotations. Further runtime validation remains
outstanding. The Qt 6
build has not been tested on this host since the build-system changes.

Poppler 24.02 has feature limitations: signature verification is synchronous;
PDF signing, PGP signatures, choice appearance-only
updates, reset/submit form links, and additional document lifecycle actions
are unavailable on the Qt 5 path. These need explicit product handling and
regression tests before treating the port as complete. Signature saving and
annotation types beyond the smoke test have not been validated; avoid using
this experimental build on valuable PDFs without a backup.

To include the PDF opening and text extraction smoke test, configure the test
build above with `-DOKULAIR_QT5_BUILD_DIR=/tmp/okulair-qt5-build` after building
the experimental core and Poppler generator in that directory.

The standalone build also compiles the authentication module and runs its
existing tests, including signed identity verification and malformed expiry
values, with Qt 5. The compatibility conversion retains Qt 6's integer-only
behavior and returns zero for invalid or out-of-range values. These isolated
checks do not establish that the full application or its AI features work
correctly under Qt 5; wider runtime testing remains unfinished.

The Qt 5 installer dependency list includes `breeze-icon-theme`. If the
desktop's icon theme lacks essential KDE icons, the application selects the
Breeze light or dark icon theme for its own process. The chat palette smoke
test verifies that an embedded conversation is recolored after a theme change.
