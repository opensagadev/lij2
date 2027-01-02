# LEGO Indiana Jones 2: The Adventure Continues

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 21.944%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 15.882%" width="194" height="28"> <img src="docs/badges/executable.svg" alt="whole exe match: 0.622%" width="218" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 6,079 / 39,515" width="285" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij2/build.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij2/actions/workflows/build.yml)

<details>
<summary>What the numbers mean</summary>

- **Fuzzy match**: the share of the original's code and data, by size, that lines up with ours. A function or variable that differs counts for the part that is the same, one that is not written for nothing.
- **Exact match**: 1,434,050 of 9,029,426 bytes of code and data are in functions and variables that are the original's byte for byte, addresses included. One differing byte and the whole function or variable does not count. Code alone: 10.98%, data alone: 30.40%.
- **Whole exe match**: 104,653 of 16,814,048 bytes of the linked program are the same as the original's at the same place in the file. Only the four fields that say when it was linked are left out: the two time stamps, the checksum and the identity of the PDB file. It stays low until the end: what is missing or has another size moves everything behind it to another place.
- **Functions**: 6,079 of 39,515 are exact, 1,825 are written but not exact, 31,611 are not written. 1,354 of them are from the libraries that the original is linked with, such as the C runtime; 1,331 of those are exact.
- Not counted are the bytes that only align the next function or variable, and the tables that the linker makes.

</details>
<!-- /progress -->

A matching decompilation of *LEGO Indiana Jones 2: The Adventure Continues*: C and C++ source that compiles with the original compiler (Visual C++ 2005 SP1) into
the exact bytes of the original `LEGOIndy2.exe`.

`src/` compiles function by function and is compared with the original. `make link` also makes a program of it, with a
stand-in for each function and variable that is still missing.

## Quick start

You need Linux (or WSL) and your own copy of the game.

```sh
git clone --recurse-submodules https://github.com/opensagadev/lij2
cd lij2
make setup                           # once per clone: compiler, SDK, wibo, Python packages, git hooks
. .venv/bin/activate                 # in every new shell
mkdir -p res/orig
cp /path/to/LEGOIndy2.exe res/orig/          # your copy (res/README.md)
make verify                          # checks it is the right build
make match                           # compare everything: should end with 0 differ
```

Then, for one function:

```sh
make next                            # the functions most ready to match, and why
make brief FUNC=0x...                # everything known about one
make new FUNC=0x... NAME=...         # start it in its file
tools/decomp-tools/decomp.py symbols --set 0x... NAME   # once it is written: this is its address
make match FUNC=0x...                # until it says matched
make proof                           # format, match, check, README numbers: one verdict
```

The details are in [setup](https://github.com/opensagadev/decomp-tools/blob/main/docs/setup.md) and [the workflow](https://github.com/opensagadev/decomp-tools/blob/main/docs/workflow.md).

## Contributing

Read the [rules for a contribution](https://github.com/opensagadev/decomp-tools/blob/main/docs/workflow.md#rules-for-a-contribution) and the
[source rules](https://github.com/opensagadev/decomp-tools/blob/main/docs/source-rules.md) before your first change. They also apply to AI agents.
All other pages are listed in [docs/README.md](docs/README.md).

A function that is close but not exact is welcome too: `make proof` records it as such in
`matching.json`, and someone can finish it.

## License

Source is distributed under [GNU GPL version 3](LICENSE). This independent project does not distribute the original
game or its assets, which remain the property of their respective owners, and is not affiliated with or endorsed by them.
[docs/credits.md](docs/credits.md) lists what it builds on.
