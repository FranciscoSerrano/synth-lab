# gen/: level 1 of the loop (sketch)

Max for Live devices (`.amxd`) and GenExpr files (`.genexpr`), one folder per tutorial:

```
gen/
  sala/
    Study Sala Sketch.amxd
    sala.genexpr
```

- Keep the master copy here, in git. Live's default save location is the User Library; use "Save As" into this folder instead. Drag the `.amxd` from Finder or Live's browser (add `~/synth-lab/gen` under Places) onto a track.
- gen~ patches start in stereo: `in 1`/`in 2` → `out 1`/`out 2`. Max 9's default inner patch sums to one channel (ticket 11).
- Put the DSP in a `codebox` or a `.genexpr` file, not in boxes and wires. Text diffs well and ports to C++ line by line.
- `exportcode` only works while the full Max trial runs (until about 2026-12-31). Exported C++ is a comparison, not the path: we hand-port to `plugins/<name>/source`.
