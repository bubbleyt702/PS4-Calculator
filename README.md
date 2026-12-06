# PS4 Calculator

A PS4 homebrew calculator with a PS4-inspired dark interface and blue accents.

## Features
- Addition, subtraction, multiplication and division
- Decimal input, percentage, clear and delete
- D-pad navigation and Cross to select
- Circle deletes; Triangle clears; Options exits

## Releases
Every successful build from `main` automatically creates a GitHub Release and attaches the installable PS4 `.pkg`.

Versioning follows this cycle:
- `v1.0` through `v1.12`
- `v2.0` through `v2.12`
- `v3.0` and onward using the same pattern

Download the latest package from the repository's **Releases** page.

## Build
Push to `main` or run **Build PS4 Calculator** manually from the Actions tab. GitHub Actions builds the PS4 package, uploads a workflow artifact, and publishes the versioned release.

Built with OpenOrbis and SDL2. Runtime compatibility must be tested on the target console.
