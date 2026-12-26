# Contributing

Thanks for helping. The [general guide](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md) has the rules for all our
repositories: no game or compiler files, no pasted machine code, and only claim what you have checked. This page has what is particular to
Battery Check. [docs/PLAN.md](docs/PLAN.md) lists what is left.

## Match a function

This needs the game, Wine and Visual C++ 5.0 with Service Pack 3 ([README, Setup](README.md#setup)). The functions that are left are near
misses: they compile, but some instructions differ. Pick an open one from `src/nearmiss.txt`, or on the
[progress page](https://nl-retro-decomps.github.io/batterycheck/progress/BATTERYPROGRESS.HTML), where you can also see the difference.
[docs/MATCHING.md](docs/MATCHING.md) explains the workflow.

```sh
tools/check.sh
```

This names every function that you gained or lost. Can't run it? Open the pull request anyway and say so; a maintainer runs it.

The game has a little hand-written assembly: the timer's 64-bit division, the fixed-point multiply and some pixel loops. Use `__asm` only
where the original clearly had it, and say in the function's comment how you know. Never use it to force a match.

## Research

`docs/research/` holds what we know about the game; start at its [index](docs/research/INDEX.md). Give each finding a label (CONFIRMED,
STRONGLY SUPPORTED, LIKELY or SPECULATIVE) and the address or experiment it rests on. What is known about Jazz Jackrabbit 2 is a good lead,
but this is another build of that engine, so check it against `Battery.exe`.

## A port

Nobody has started one. Open an issue first if you want to. [port/README.md](port/README.md) has conventions that worked in our other games.

## Pull requests

Fork the repository, make a branch from `main` and open a pull request. CI runs `tools/lint.sh`. By opening it you agree to publish your
contribution under the [MIT license](LICENSE).

We encourage using AI, and you stay responsible for the result: see
[Using AI](https://github.com/NL-Retro-Decomps/.github/blob/main/CONTRIBUTING.md#using-ai). [AGENTS.md](AGENTS.md) has the instructions for
your assistant.
