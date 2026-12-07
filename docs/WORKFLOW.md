# OMNIWEAVER workflow

The GitHub Actions workflow for OMNIWEAVER lives at
`.github/workflows/omniweaver.yml` in the
[Snjackson025/OmniWeaver](https://github.com/Snjackson025/OmniWeaver)
repo, on the `main` branch.

## What it does

On every push and pull request to `main` that touches `omniweaver.cpp`,
`scripts/omniweaver-check.sh`, or the workflow file itself — and once a
day on schedule at 06:00 UTC (01:00 EST) — it runs one job, **Build and
smoke test**, on `ubuntu-latest`:

1. **Compile** — `g++ -std=c++17 -Wall -Wextra -o omniweaver omniweaver.cpp`
   with all warnings enabled. The program currently compiles with no
   warnings, so keep it that way.
2. **Smoke test 1 — start up, status, and shut down** — runs the program
   with `status` then `quit` and checks the output contains `OMNIWEAVER`,
   `Version: 1.2.0`, `Core: ONLINE`, `Registered systems: 11`,
   `AssistantEngine`, `LidarEngine`, `CameraEngine`, and
   `OmniWeaver shutting down.`
3. **Smoke test 2 — MathEngine (5 multiply 10)** — runs the program with
   `calc multiply 5 10` and checks the output contains
   `Calculation: 5 multiply 10 = 50`.
4. **Smoke test 3 — MemoryEngine (remember and recall)** — runs the
   program with `remember test note` then `recall` and checks the output
   contains `MemoryEngine: Information stored successfully.` and
   `test note`.
5. **Smoke test 4 — AssistantEngine (ask)** — runs the program with
   `ask` questions and checks: the three-leg hub answer contains
   `71 of 71`; an unknown question gets
   `I do not know that yet. I will not guess.`; a weather question gets
   the honest `no network in this console build` answer; a fact stored
   with `remember` comes back from `ask what do you remember`; asking
   which project is the best names `FoxMail`; `ask what can you see`
   names lidar and the camera; `ask what are the dimensions` names
   Physical and Spiritual; `ask what have you learned` reports that it
   learns by remembering.
6. **Smoke test 5 — Senses** — runs the sense commands and checks:
   `lidar scan` twice reports the 360-degree scan, the object at
   NE 3.1 m, and `Map refined`; `lidar map` prints the `LIDAR MAP`;
   `radar sweep` reports the sweep, an approaching contact, and a
   `512 Hz` Doppler shift; `echo ping` reports the pulse, the unseen
   heard through the wall, and a `42.6 ms` return; `dimensions list`,
   `dimensions weave 1 6`, and `dimensions separate 6` report the
   levels, the weave, and the separation; `paradigm read` reports the
   Material and Spiritual paradigms; and `camera status`, `camera
   capture` (of a 1x1 PNG frame), and `camera see` report the camera
   online, the PNG format, a `1 x 1` frame, and the last frame seen.

The workflow file on GitHub (`.github/workflows/omniweaver.yml`) matches
this description — version `1.2.0`, `Registered systems: 11`, smoke tests
1 to 5, and the daily 06:00 UTC schedule.

## Running the same checks locally

```sh
sh scripts/omniweaver-check.sh
```

That script mirrors the workflow exactly: same compiler flags, same
five smoke tests, same expected output. Run it before pushing. The
program writes `omniweaver_log.txt`, `omniweaver_memory.txt`,
`omniweaver_archive.txt`, and `omniweaver_learned.txt` at runtime, so
the script runs the smoke tests in a temp directory to keep the repo
clean.

## Updating the workflow file

The workflow file cannot be pushed through the GitHub API — GitHub blocks
creating `.github/workflows/*` files that way (403 "Resource not
accessible by integration"). It is updated on the GitHub website instead,
by editing the file in place:

1. Open the file at
   https://github.com/Snjackson025/OmniWeaver/blob/main/.github/workflows/omniweaver.yml
2. Click the pencil (Edit this file), paste in the new contents, and
   commit directly to `main`.

Once that commit lands, the workflow runs on the next push to `main`
that touches the paths above.

## Adding a new check

1. Add the check to `scripts/omniweaver-check.sh` first, and run it
   locally until it passes.
2. Mirror the same step in `.github/workflows/omniweaver.yml`.
3. Push the script change, then update the workflow file on the
   GitHub website the same way as above.
