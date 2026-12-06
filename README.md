<div align="center">

# 🔢 PS4 CALCULATOR

**A clean, controller-first calculator for PlayStation 4 homebrew.**

Built for the couch. Designed around the D-pad. Powered by SDL2.

[![Build PS4 Calculator](https://github.com/bubbleyt702/PS4-Calculator/actions/workflows/build.yml/badge.svg)](https://github.com/bubbleyt702/PS4-Calculator/actions/workflows/build.yml)
[![Latest Release](https://img.shields.io/github/v/release/bubbleyt702/PS4-Calculator?label=latest%20release)](https://github.com/bubbleyt702/PS4-Calculator/releases)
[![License](https://img.shields.io/badge/platform-PS4-blue)](#)

</div>

---

## ✨ What's inside

A compact calculator interface made for the DualShock 4, with a dark theme, blue accents and large selectable controls.

- **Core arithmetic** — addition, subtraction, multiplication and division.
- **Expression input** — decimals, parentheses and operator precedence.
- **Quick controls** — percentage, sign toggle, clear and delete.
- **Memory keys** — MC, MR, M+ and M−.
- **Calculation history** — review recent calculations.
- **Controller navigation** — move around the keypad with the D-pad and select with Cross.
- **Visual feedback** — highlighted controls and animated selection movement.
- **Error handling** — invalid expressions and division by zero are handled in the calculator.

## 🎮 Controls

| DualShock 4 | Action |
|:--|:--|
| D-pad | Navigate the keypad |
| ✕ Cross | Select |
| ○ Circle | Delete |
| △ Triangle | Clear |
| OPTIONS | Exit |

Keyboard input is also available for desktop-side testing where supported.

## 📦 Get the PKG

Head to **[Releases](https://github.com/bubbleyt702/PS4-Calculator/releases)** and download the latest `.pkg` asset.

1. Download the package.
2. Transfer it to your PS4.
3. Install it using your usual homebrew PKG installation method.
4. Launch **PS4 Calculator** from the home screen.

Only use a release that has completed its GitHub Actions build successfully. A successful CI build is not a substitute for testing on real PS4 hardware.

## 🛠️ Build it

The project uses **OpenOrbis Toolchain** and **SDL2**.

1. Open the repository's **[Actions](https://github.com/bubbleyt702/PS4-Calculator/actions)** tab.
2. Select **Build PS4 Calculator**.
3. Run the workflow, or push a commit to `main`.
4. When the workflow succeeds, find the generated PKG in the workflow artifacts and/or the published GitHub Release.

The workflow handles toolchain setup, PKG creation, validation and release publishing.

## 🧭 Versioning

The automated release sequence uses this pattern:

- `v1.0` → `v1.12`
- `v2.0` → `v2.12`
- `v3.0` → onward

The version shown in Releases is the authoritative build version.

## ⚠️ Compatibility notes

- Intended for PS4 homebrew environments.
- Actual compatibility depends on the console firmware, homebrew environment and package build.
- Background suspension while another game is running is **not guaranteed** and is not advertised as a supported feature.

## 🧰 Troubleshooting

Known project issues and verified fixes are tracked during development. In particular, the EBOOT packaging process must preserve the final `create-fself` output; do not replace it with the old intermediate OELF copy step.

If you encounter a problem, include:
- Your PS4 firmware and homebrew environment.
- The release version you installed.
- The exact error code or a clear description of what happened.
- Whether the same issue occurs after a fresh launch.

## ❤️ Credits

- [OpenOrbis PS4 Toolchain](https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain)
- [SDL](https://www.libsdl.org/)

---

<div align="center">

**Small utility. Big-screen simplicity.**

Made for the PS4 homebrew scene.

</div>
