"""What the tools have to know about this game. `make init` of the template finds it in the exe, except for the sources
among LIBRARIES. After a correction, run `make refresh`; after another COMPILER or library, `make vc8` first.
"""

# the short name of the project; also what `// TODO NAME 0x...` comments start with
NAME = "LIJ2"

# the game's full name
TITLE = "LEGO Indiana Jones 2: The Adventure Continues"

# the file name of the original in res/orig/
EXE = "LEGOIndy2.exe"

# owner/name on GitHub, or empty
REPOSITORY = "opensagadev/lij2"

# what built the original: a name in tools/decomp-tools/vc8/compilers.py
COMPILER = "vc8-sp1"

# what it was built with: names in tools/decomp-tools/vc8/toolchain.json. The ones we compile go into src/lib/
LIBRARIES = ["libogg-1.1.3", "libvorbis-1.2.0", "dxsdk-aug2007"]

# the address ranges of the game's own code. What lies outside is not counted
CODE = [(0x00406db1, 0x00aad226), (0x00adda84, 0x00c7355a)]

# the exe's incremental-link jmp thunks: the first address, and the one behind the last. Both 0: it has none
THUNKS = (0x00401005, 0x00406db1)

# where the data starts: past the end of .text
DATA = 0x00c74000

# the folder the original was built in, as its __FILE__ strings start
BUILT_AT = "c:\\"

# /MT or /MD: how the original was linked with the C runtime
CRT = "/MT"

# windows, or console for a program that starts at main
SUBSYSTEM = "windows"

# functions of the C runtime that the compiler calls on its own
HELPERS = {
    0x00aafd70: "__ftol2_sse",
    0x00aafda6: "__ftol2",
    0x00ab5858: "@__security_check_cookie@4",
    0x00ab0440: "_memset",
    0x00ab04c0: "__allshl",
    0x00ab5b30: "__allshr",
    0x00ab6610: "__aullshr",
    0x00ab0d10: "__allmul",
    0x00ab5090: "__alldiv",
    0x00ab66f0: "__allrem",
    0x00ab0c90: "__aullrem",
    0x00ad0b10: "__alldvrm",
    0x00ab1e70: "__aulldvrm",
    0x00ab09a0: "__chkstk",
}

# .def files for DLLs that the toolchain has no import library for
IMPORTS = ["tools/imports/binkw32.def", "tools/imports/x3daudio1_6.def"]
